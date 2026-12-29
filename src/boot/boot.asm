ORG 0
BITS 16

start:
    cli
    mov ax, 0x7c0
    mov ds, ax 
    mov es, ax 
    xor ax, ax
    mov ss, ax
    mov sp, 0x7c00
    sti

    mov [boot_drive], dl

    mov si, msg1
    call print

load_sec_2:
    mov ah, 0x02
    mov al, 1
    mov ch, 0
    mov cl, 2
    mov dh, 0
    mov dl, [boot_drive]
    mov bx, sec2_start
    int 0x13
    jc disk_err
    jmp sec2_start


disk_err:
    mov si, msg_err
    call print
    jmp $

print:
    mov bx, 0
.loop:
    mov al, [si]
    cmp al, 0
    jz .done
    call print_char
    inc si
    jmp .loop
.done:
    ret

print_char:
    mov ah, 0x0e
    int 0x10
    ret

msg1:           db "Sector 1 ok. ", 13, 10, 0
msg_err:        db "Read failed", 13, 10, 0
msg_s2:         db "Sector 2 loaded successfully!", 13, 10, 0
msg_kld_err:    db "Kernal load error", 13, 10, 0
msg_kld_success:db "Kernal loaded successfully", 0
msg_p_confim:    db "Moved to 32-bit protected mode", 0
boot_drive:     db 0

times 510 - ($ - $$) db 0
dw 0xAA55

sec2_start:
    mov si, msg_s2
    call print

load_kernal:
    ; Query BIOS drive geometry (sectors per track and heads)
    push es
    mov ah, 0x08
    mov dl, [boot_drive]
    xor di, di
    mov es, di
    int 0x13
    pop es
    jc .use_default_geom
    and cl, 0x3F
    jz .use_default_geom
    xor ch, ch
    mov [spt], cx
    movzx dx, dh
    inc dx
    mov [heads], dx
.use_default_geom:

    push es
    mov ax, 0x1000
    mov es, ax
    mov si, 2          ; starting LBA (sector 3)
    mov bp, 63         ; read 63 kernel sectors (one sector per BIOS call)
.read_loop:
    mov ax, si
    xor dx, dx
    div word [spt]     ; AX = LBA / spt, DX = LBA % spt
    mov cl, dl
    inc cl             ; sector (1-based)
    xor dx, dx
    div word [heads]   ; AX = cylinder, DX = head
    mov ch, al         ; cylinder low 8 bits
    shl ah, 6
    or cl, ah          ; cylinder high 2 bits
    mov dh, dl         ; head
    mov dl, [boot_drive]
    xor bx, bx
    mov ax, 0x0201     ; AH=0x02 (read), AL=1 sector
    int 0x13
    jc .kld_err

    mov ax, es
    add ax, 0x20       ; advance destination by 512 bytes (0x20 paragraphs)
    mov es, ax
    inc si
    dec bp
    jnz .read_loop

    pop es
    jmp switch_pm
.kld_err:
    pop es
    mov si, msg_kld_err
    call print
    jmp $

switch_pm:
    cli 
    in al, 0x92
    or al, 2
    out 0x92, al
    lgdt [gdt_descriptor]
    mov eax, cr0
    or eax, 1
    mov cr0, eax
    jmp dword 0x08:(pm_start + 0x7c00)

BITS 32
pm_start:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax
    mov esp, 0x7c00

    call clear_screen

    ; some bs messeges
    mov ebx, 0
    mov esi, msg_kld_success + 0x7c00
    call print_p
    mov ebx, 1
    mov esi, msg_p_confim + 0x7C00
    call print_p

    ;jump to kernal
    mov esp, 0x90000
    mov ebp, esp
    jmp [kernal_entry + 0x7c00]

    hlt


clear_screen:
    mov edi, [vga_base + 0x7C00]
    mov ecx, 80 * 25
    mov ax, 0x0720
    cld
    rep stosw
    ret

print_p:
    imul ebx, ebx, 160
    mov edi, [vga_base + 0x7C00]
    add edi, ebx
    mov eax, 0
    mov ebx, 0x03
.loop:
    cmp byte [esi], 0
    jz .done
    mov dl, [esi]
    mov byte [edi + eax], dl
    mov byte [edi + eax + 1], bl
    
    inc esi
    add eax, 2
    jmp .loop

.done:
    ret
    



gdt_start:
    dq 0x0000000000000000
    dq 0x00CF9A000000FFFF
    dq 0x00CF92000000FFFF
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start + 0x7C00

vga_base: dd 0xB8000
kernal_entry: dd 0x10000
spt: dw 18
heads: dw 2

times 1024 - ($ - $$) db 0

