#include "../../lib/vga.h"

void kmain(void) { 
    vgat_enable_cursor();
    vgat_cls(VGAT_COL_BLUE);
    vgat_set_attr(VGAT_COL_WHITE, VGAT_COL_BLUE);
    vgat_puts("Hello, World!\n");
    vgat_puts("This is VGA TEXT MODE\n");
}
