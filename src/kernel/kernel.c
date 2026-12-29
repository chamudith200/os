#include "vga.h"
#include "kprintf.h"

void kmain(void) { 
    vgat_enable_cursor();
    vgat_cls(VGAT_COL_BLUE);
    vgat_set_attr(VGAT_COL_WHITE, VGAT_COL_BLUE);
    vgat_puts("Hello, World!\n");
    vgat_puts("This is VGA TEXT MODE\n");

    const char msg[] = "This is using vgat_write\n";
    size_t msg_len = 25;
    vgat_write(msg, msg_len);

    int number = 123123;

    kprintf("This is printf\n");   
    kprintf("This is with char agrs : %c\n", 'X');
    kprintf("This is with str agrs : %s\n", "String argument");
    kprintf("This is with int args: %d\n", -12345);
    kprintf("%x - %X\n", 255, 255);

    kprintf("ptr: %p\n", &number);
}
