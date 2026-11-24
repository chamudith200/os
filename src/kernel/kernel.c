void printk(const char *str, int row, short attr);

void kmain(void) {
    printk("Kernel booted at 0x10000", 3, 0x0A);
}

void printk(const char *str, int row, short attr) {
    volatile char *vga = (volatile char *)0xB8000;

    for (int i = 0; str[i] != '\0'; i++) {
        vga[row * 160 + i * 2] = str[i];
        vga[row * 160 + i * 2 + 1] = attr;
    }
}