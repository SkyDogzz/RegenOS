#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

/* Check if the compiler thinks you are targeting the wrong operating system. */
#if defined(__linux__)
#error "You are not using a cross-compiler, you will most certainly run into trouble"
#endif

/* This tutorial will only work for the 32-bit ix86 targets. */
#if !defined(__i386__)
#error "This tutorial needs to be compiled with a ix86-elf compiler"
#endif

/* Hardware text mode color constants. */
enum vga_color {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_BLUE = 1,
    VGA_COLOR_GREEN = 2,
    VGA_COLOR_CYAN = 3,
    VGA_COLOR_RED = 4,
    VGA_COLOR_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_LIGHT_BLUE = 9,
    VGA_COLOR_LIGHT_GREEN = 10,
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,
    VGA_COLOR_LIGHT_MAGENTA = 13,
    VGA_COLOR_LIGHT_BROWN = 14,
    VGA_COLOR_WHITE = 15,
};

static inline uint8_t vga_entry_color(enum vga_color fg, enum vga_color bg) {
    return fg | bg << 4;
}

static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | (uint16_t)color << 8;
}

size_t strlen(const char* str) {
    size_t len = 0;
    while (str[len]) len++;
    return len;
}

#define VGA_WIDTH 80
#define VGA_HEIGHT 25
#define VGA_MEMORY 0xB8000

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

void terminal_initialize(void) {
    terminal_row = 0;
    terminal_column = 0;
    terminal_color = vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK);

    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            terminal_buffer[index] = vga_entry(' ', terminal_color);
        }
    }
}

void terminal_setcolor(uint8_t color) {
    terminal_color = color;
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
    const size_t index = y * VGA_WIDTH + x;
    terminal_buffer[index] = vga_entry(c, color);
}

void terminal_scroll(void) {
    /* Move every visible row up by one. */
    for (size_t y = 1; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            terminal_buffer[(y - 1) * VGA_WIDTH + x] = terminal_buffer[y * VGA_WIDTH + x];
        }
    }

    /* The newly exposed bottom row must be empty. */
    for (size_t x = 0; x < VGA_WIDTH; x++) {
        terminal_putentryat(' ', terminal_color, x, VGA_HEIGHT - 1);
    }
}

void terminal_putchar(char c) {
    if (c == '\n') {
        terminal_column = 0;
        terminal_row++;
    } else {
        terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
        terminal_column++;

        if (terminal_column == VGA_WIDTH) {
            terminal_column = 0;
            terminal_row++;
        }
    }

    if (terminal_row == VGA_HEIGHT) {
        terminal_scroll();
        terminal_row = VGA_HEIGHT - 1;
    }
}

void terminal_write(const char* data, size_t size) {
    for (size_t i = 0; i < size; i++) terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) {
    terminal_write(data, strlen(data));
}

void reverse_str(char* buf) {
    size_t len = strlen(buf);
    char c;
    for (size_t i = 0; i < len / 2; i++) {
        c = buf[i];
        buf[i] = buf[len - i - 1];
        buf[len - i - 1] = c;
    }
}

void itoa(int32_t num, char* buf, uint8_t base) {
    static const char digits[] = "0123456789ABCDEF";
    uint32_t magnitude;
    size_t length = 0;
    bool negative;

    if (buf == NULL) return;

    if (base < 2 || base > 16) {
        buf[0] = '\0';
        return;
    }

    negative = num < 0;
    if (negative) {
        /* Unsigned subtraction also works for INT32_MIN, whose positive
           magnitude cannot be represented by int32_t. */
        magnitude = 0u - (uint32_t)num;
    } else {
        magnitude = (uint32_t)num;
    }

    do {
        buf[length++] = digits[magnitude % base];
        magnitude /= base;
    } while (magnitude != 0);

    if (negative) buf[length++] = '-';
    buf[length] = '\0';
    reverse_str(buf);
}

void fake_sleep(uint32_t loop) {
    while (loop--);
}

void kernel_main(void) {
    static int counter = -1000;
    char buf[64];

    /* Initialize terminal interface */
    terminal_initialize();

    /* Newline support is left as an exercise. */
    while (1) {
        itoa(counter++, buf, 10);
        terminal_writestring(buf);
        terminal_writestring(" Hello, kernel World!\n");
        // fake_sleep(100000000);
        fake_sleep(10000000);
    }
}
