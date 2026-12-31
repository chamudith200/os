#ifndef IDT_H
#define IDT_H


void idt_init ();
void idt_set_descriptor (uint8_t vector, void *isr, uint8_t flags);


#endif
