/*
 * ----------------------------------------------------------------------------
 * "THE BEER-WARE LICENSE" (Revision 42):
 * <joerg@FreeBSD.ORG> wrote this file.  As long as you retain this notice you
 * can do whatever you want with this stuff. If we meet some day, and you think
 * this stuff is worth it, you can buy me a beer in return.        Joerg Wunsch
 * ----------------------------------------------------------------------------
 *
 * Stdio demo
 *
 * $Id: stdiodemo.c 1008 2005-12-28 21:38:59Z joerg_wunsch $
 */
#include "defines.h"

#include <ctype.h>
#include <stdint.h>
#include <stdio.h>

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <util/delay.h>

#include "lcd.h"
#include "uart.h"

// Peripheral initialization
static void ioinit(void) {
    uart_init();
    
}

// Setup streams for UART and LCD
FILE uart_str = FDEV_SETUP_STREAM(uart_putchar, uart_getchar, _FDEV_SETUP_RW);
FILE lcd_str = FDEV_SETUP_STREAM(lcd_putchar, NULL, _FDEV_SETUP_WRITE);

// Delay of 1 second
static void delay_1s(void) {
    for (uint8_t i = 0; i < 100; i++) {
        _delay_ms(10);
    }
}

// Main function
int main(void) {
    char buf[20], s[20];
    ioinit();

    // Set up the standard streams for UART and LCD
    stdout = &uart_str;
    stdin = &uart_str;
    stderr = &lcd_str;

    // Display a welcome message
    fprintf(stderr, "Hello world!\n");

    // Main loop
    while (1) {
        printf(PSTR("Enter command: "));

        // Check for input and process commands
        if (fgets(buf, sizeof(buf), stdin) == NULL) {
            break;
        }

        if (tolower(buf[0]) == 'q') {
            break;
        }

        // Command processing
        switch (tolower(buf[0])) {
            default:
                printf("Unknown command: %s\n", buf);
                break;

            case 'l':
                if (sscanf(buf, "%*s %19s", s) == 1) {
                    fprintf(&lcd_str, "Got %s\n", s);
                    printf("OK\n");
                } else {
                    printf("sscanf() failed\n");
                }
                break;

            case 'u':
                if (sscanf(buf, "%*s %19s", s) == 1) {
                    fprintf(&uart_str, "Got %s\n", s);
                    printf("OK\n");
                } else {
                    printf("sscanf() failed\n");
                }
                break;
        }
    }

    // Farewell message
    fprintf(stderr, "Bye-bye");
    delay_1s();
    for (uint8_t i = 0; i < 3; i++) {
        putc('.', stderr);
        delay_1s();
    }
    fprintf(stderr, "\n");

    return 0;
}