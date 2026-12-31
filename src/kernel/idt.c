#include "types.h"
#include "kprintf.h"


#define IDT_MAX_DESCRIPTORS 256


typedef struct {
    uint16_t    isr_low;
    uint16_t    kernal_cs;
    uint8_t     reserved;
    uint8_t     attributes;
    uint16_t    isr_high;
} __attribute__((packed)) idt_entry_t;

typedef struct {
    uint16_t    limit;
    uint32_t    base;
} __attribute__((packed)) idtr_t;

__attribute__((aligned(0x10)))
static idt_entry_t idt[IDT_MAX_DESCRIPTORS];

static idtr_t idtr;

typedef struct {
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t vector, error;
    uint32_t eip, cs, eflags;
} regs_t;


const char *get_int_description (uint32_t vector);
const char *get_int_description (uint32_t vector) {
    switch (vector) {
        case 0:  return "Divide Error (#DE)";
        case 1:  return "Debug (#DB)";
        case 2:  return "Non-Maskable Interrupt";
        case 3:  return "Breakpoint (#BP)";
        case 4:  return "Overflow (#OF)";
        case 5:  return "BOUND Range Exceeded (#BR)";
        case 6:  return "Invalid Opcode (#UD)";
        case 7:  return "Device Not Available (#NM)";
        case 8:  return "Double Fault (#DF)";
        case 9:  return "Coprocessor Segment Overrun";
        case 10: return "Invalid TSS (#TS)";
        case 11: return "Segment Not Present (#NP)";
        case 12: return "Stack-Segment Fault (#SS)";
        case 13: return "General Protection Fault (#GP)";
        case 14: return "Page Fault (#PF)";
        case 16: return "x87 FPU Error (#MF)";
        case 17: return "Alignment Check (#AC)";
        case 18: return "Machine Check (#MC)";
        case 19: return "SIMD Floating-Point Exception (#XM)";
        case 20: return "Virtualization Exception (#VE)";
        case 21: return "Control Protection Exception (#CP)";
        case 28: return "Hypervisor Injection Exception (#HV)";
        case 29: return "VMM Communication Exception (#VC)";
        case 30: return "Security Exception (#SX)";
        case 15:
        case 22: case 23: case 24: case 25:
        case 26: case 27: case 31:
                 return "Reserved";
        default: return "Unknown Interrupt";
    }
}


//__attribute__((noreturn))
void exception_handler (regs_t *r);
void exception_handler (regs_t *r) {
    kprintf("Interrupt [%d] : %s\n", r->vector, get_int_description(r->vector));
    
    // temp int hadling
    // should call a new function that hndle all the errors
    if (r->vector == 3) 
        return;   

    if (r->vector == 0) {
        r->eip += 2;
        return;
    }

    for (;;) __asm__ volatile ("cli");
}


void idt_set_descriptor (uint8_t vector, void *isr, uint8_t flags);
void idt_set_descriptor (uint8_t vector, void *isr, uint8_t flags) {
    idt_entry_t *descriptor = &idt[vector];

    descriptor->isr_low     = (uint32_t) isr & 0xFFFF;
    descriptor->kernal_cs   = 0x08;
    descriptor->attributes  = flags;
    descriptor->isr_high    = (uint32_t) isr >> 16;
    descriptor->reserved    = 0;
}


extern void* isr_stub_table[];

void idt_init(void);
void idt_init() {
    idtr.base = (uintptr_t)&idt[0];
    idtr.limit = (uint16_t)sizeof(idt_entry_t) * IDT_MAX_DESCRIPTORS - 1;

    for (uint8_t vector = 0; vector < 32; vector++) {
        idt_set_descriptor(vector, isr_stub_table[vector], 0x8E);
    }

    __asm__ volatile ("lidt %0" : : "m"(idtr));
}

