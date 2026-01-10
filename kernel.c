#include <stdint.h>
#include <stddef.h>
#include "drivers/serial.h"
#include "drivers/telegram.h"
#include "lib/c_interface.h"
#include "config/telegram_config.h"

// Terminal colors
#define VGA_COLOR_BLACK 0
#define VGA_COLOR_BLUE 1
#define VGA_COLOR_GREEN 2
#define VGA_COLOR_CYAN 3
#define VGA_COLOR_RED 4
#define VGA_COLOR_MAGENTA 5
#define VGA_COLOR_BROWN 6
#define VGA_COLOR_LIGHT_GREY 7

volatile uint16_t* vga_buffer = (uint16_t*)0xB8000;
const int VGA_WIDTH = 80;
const int VGA_HEIGHT = 25;

void terminal_clear() {
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        vga_buffer[i] = (uint16_t)(' ' | (VGA_COLOR_LIGHT_GREY << 8));
    }
}

void terminal_putchar(char c, int x, int y) {
    vga_buffer[y * VGA_WIDTH + x] = (uint16_t)(c | (VGA_COLOR_LIGHT_GREY << 8));
}

void terminal_print(const char* str) {
    static int x = 0, y = 0;
    
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n') {
            x = 0;
            y++;
        } else {
            terminal_putchar(str[i], x, y);
            x++;
            if (x >= VGA_WIDTH) {
                x = 0;
                y++;
            }
        }
        
        if (y >= VGA_HEIGHT) {
            y = 0;
        }
    }
}

void kmain() {
    terminal_clear();
    terminal_print("Telegram Kernel v1.0\n");
    terminal_print("Initializing...\n");
    
    // Initialize hardware
    serial_init();
    terminal_print("Serial port initialized\n");
    
    // Initialize network protocols
    init_network_stack();
    terminal_print("Network stack loaded\n");
    
    // Initialize Telegram bot
    telegram_bot_init(TELEGRAM_BOT_TOKEN, TELEGRAM_CHAT_ID);
    terminal_print("Telegram bot configured\n");
    
    // Send startup message
    telegram_send_message("Kernel booted successfully!");
    
    // Call C interface initialization
    init_c_interface();
    
    terminal_print("\nKernel ready! Type 'help' for commands\n");
    
    // Main loop
    while (1) {
        // Process Telegram messages
        process_telegram_updates();
        
        // Handle serial input
        handle_serial_input();
    }
}