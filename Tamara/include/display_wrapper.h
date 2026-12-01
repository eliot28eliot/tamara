
#ifndef DISPLAY_WRAPPER_H
#define DISPLAY_WRAPPER_H

#include <Arduino.h>
#include "config.h"

#if defined(USE_U8G2)

    #include <U8g2lib.h>
    #include <Wire.h>

    // ESP8266 NodeMCU:
    // D1 = SCL
    // D2 = SDA

    U8G2_SSD1306_128X64_NONAME_F_HW_I2C display(
        U8G2_R0,
        U8X8_PIN_NONE,
        D1,
        D2
    );

    const int G_COLOR_WHITE = 1;
    const int G_COLOR_BLACK = 0;

#else
    #error "No display library defined!"
#endif


// Initialize display
inline void g_init_display() {
    display.begin();
}


// Clear display buffer
inline void g_clear_display() {
    display.clearBuffer();
}


// Send buffer to display
inline void g_update_display() {
    display.sendBuffer();
}


// Draw filled rounded rectangle
inline void g_draw_filled_round_rect(
    int x, int y,
    int w, int h,
    int r, int color
) {
    display.setDrawColor(color);
    display.drawRBox(x, y, w, h, r);
}


// Draw filled triangle
inline void g_draw_filled_triangle(
    int x0, int y0,
    int x1, int y1,
    int x2, int y2,
    int color
) {
    display.setDrawColor(color);
    display.drawTriangle(
        x0, y0,
        x1, y1,
        x2, y2
    );
}

#endif
