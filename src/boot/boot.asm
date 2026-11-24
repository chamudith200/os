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

    jmp 0x7c0:sec2_start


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

msg1:       db "Sector 1 ok. ", 13, 10, 0
msg_err:    db "Read failed", 12, 10, 0
boot_drive: db 0

times 510 - ($ - $$) db 0
dw 0xAA55

sec2_start:
    mov si, msg_s2
    call print
    jmp $

msg_s2:     db "Sector 2 loaded successfully!", 13, 10, 0

times 1024 - ($ - $$) db 0
