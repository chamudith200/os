#include "../../lib/vga.h"

void kmain(void) {
    vgat_cls();

    vgat_set_attr(0x0A);
    vgat_puts("CAR\n");
    vgat_puts("BAT\n");
}
