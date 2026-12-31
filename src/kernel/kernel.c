#include "vga.h"
#include "kprintf.h"
#include "serial.h"
#include "idt.h"


void kmain(void) { 
    vgat_cls(VGAT_COL_BLUE);
    vgat_enable_cursor();
    
    serial_init();
    idt_init();

    int x = 6 / 0;

}
