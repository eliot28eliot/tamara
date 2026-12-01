//GND	GND
//VCC	3V3
//SCK	D1
//SDA	D2

//Terezatest

#include <Arduino.h>
#include "display_wrapper.h"

// =====================================================
// CONSTANTS
// =====================================================

const long BAUD_RATE = 115200;

enum Animation {
    WAKEUP,
    RESET,
    MOVE_RIGHT_BIG,
    MOVE_LEFT_BIG,
    BLINK_LONG,
    BLINK_SHORT,
    HAPPY,
    SLEEP,
    SACCADE_RANDOM,
    MAX_ANIMATIONS
};

int demo_mode = 1;
int current_animation_index = 0;

// GOMBIK
const int buttonPin = D5;
volatile bool displejZapnuty = true; 
volatile unsigned long posledniKlik = 0;

void IRAM_ATTR stiskGombiku() {
  unsigned long ted = millis();
  if (ted - posledniKlik > 250) {
    displejZapnuty = !displejZapnuty;
    posledniKlik = ted;
  }
}
// GOMBIK


// =====================================================
// EYE STRUCTURE
// =====================================================

struct EyeState {
    int height;
    int width;
    int x;
    int y;
};

const int REF_EYE_HEIGHT = 40;
const int REF_EYE_WIDTH = 40;
const int REF_SPACE_BETWEEN_EYE = 10;
const int REF_CORNER_RADIUS = 10;

EyeState left_eye, right_eye;

int corner_radius = REF_CORNER_RADIUS;


// =====================================================
// HELPER FUNCTIONS
// =====================================================

int calculate_safe_radius(int r, int w, int h) {

    if (w < 2 * (r + 1)) {
        r = (w / 2) - 1;
    }

    if (h < 2 * (r + 1)) {
        r = (h / 2) - 1;
    }

    return (r < 0) ? 0 : r;
}


// =====================================================
// DRAW EYES
// =====================================================

void draw_eyes() {

    int r_left = calculate_safe_radius(
        corner_radius,
        left_eye.width,
        left_eye.height
    );

    int x_left = left_eye.x - left_eye.width / 2;
    int y_left = left_eye.y - left_eye.height / 2;

    g_draw_filled_round_rect(
        x_left,
        y_left,
        left_eye.width,
        left_eye.height,
        r_left,
        G_COLOR_WHITE
    );


    int r_right = calculate_safe_radius(
        corner_radius,
        right_eye.width,
        right_eye.height
    );

    int x_right = right_eye.x - right_eye.width / 2;
    int y_right = right_eye.y - right_eye.height / 2;

    g_draw_filled_round_rect(
        x_right,
        y_right,
        right_eye.width,
        right_eye.height,
        r_right,
        G_COLOR_WHITE
    );
}


void draw_frame() {

    g_clear_display();
    draw_eyes();
    g_update_display();
}


// =====================================================
// RESET EYES
// =====================================================

void reset_eyes(bool update = true) {

    left_eye.height = REF_EYE_HEIGHT;
    left_eye.width = REF_EYE_WIDTH;

    right_eye.height = REF_EYE_HEIGHT;
    right_eye.width = REF_EYE_WIDTH;

    left_eye.x =
        SCREEN_WIDTH / 2 -
        REF_EYE_WIDTH / 2 -
        REF_SPACE_BETWEEN_EYE / 2;

    left_eye.y = SCREEN_HEIGHT / 2;

    right_eye.x =
        SCREEN_WIDTH / 2 +
        REF_EYE_WIDTH / 2 +
        REF_SPACE_BETWEEN_EYE / 2;

    right_eye.y = SCREEN_HEIGHT / 2;

    corner_radius = REF_CORNER_RADIUS;

    if (update) {
        draw_frame();
    }
}


// =====================================================
// BLINK
// =====================================================

void blink(int speed = 12) {

    reset_eyes(false);

    for (int i = 0; i < 3; i++) {

        left_eye.height -= speed;
        right_eye.height -= speed;

        int current_h = left_eye.height;

        int mapped_radius = map(
            current_h,
            4,
            REF_EYE_HEIGHT,
            1,
            REF_CORNER_RADIUS
        );

        corner_radius = min(mapped_radius, current_h / 2);

        left_eye.width += 3;
        right_eye.width += 3;

        draw_frame();

        delay(1);
    }


    for (int i = 0; i < 3; i++) {

        left_eye.height += speed;
        right_eye.height += speed;

        int current_h = left_eye.height;

        int mapped_radius = map(
            current_h,
            4,
            REF_EYE_HEIGHT,
            1,
            REF_CORNER_RADIUS
        );

        corner_radius = min(mapped_radius, current_h / 2);

        left_eye.width -= 3;
        right_eye.width -= 3;

        draw_frame();

        delay(1);
    }

    reset_eyes();
}




// =====================================================
// SLEEP
// =====================================================

void sleep() {

    reset_eyes(false);

    left_eye.height = 2;
    left_eye.width = REF_EYE_WIDTH;

    right_eye.height = 2;
    right_eye.width = REF_EYE_WIDTH;

    corner_radius = 0;

    draw_frame();
}


// =====================================================
// WAKEUP
// =====================================================

void wakeup() {

    reset_eyes(false);

    for (int h = 2; h <= REF_EYE_HEIGHT; h += 2) {

        left_eye.height = h;
        right_eye.height = h;

        int mapped_radius = map(
            h,
            2,
            REF_EYE_HEIGHT,
            1,
            REF_CORNER_RADIUS
        );

        corner_radius = min(mapped_radius, h / 2);

        draw_frame();
    }
}


// =====================================================
// HAPPY EYES
// =====================================================

void happy_eye() {

    reset_eyes(true);

    int offset = REF_EYE_HEIGHT / 2;

    for (int i = 0; i < 10; i++) {

        // Draw the eye shapes first
        draw_frame();

        // TODO: Add filled happy eyelids for U8g2

        offset -= 2;

        delay(1);
    }

    delay(1000);

    reset_eyes();
}


// =====================================================
// SACCADE
// =====================================================

void saccade(int direction_x, int direction_y) {

    const int MOVEMENT_AMPLITUDE_X = 8;
    const int MOVEMENT_AMPLITUDE_Y = 6;
    const int BLINK_AMPLITUDE = 8;

    for (int i = 1; i <= 2; i++) {

        left_eye.x += MOVEMENT_AMPLITUDE_X * direction_x;
        right_eye.x += MOVEMENT_AMPLITUDE_X * direction_x;

        left_eye.y += MOVEMENT_AMPLITUDE_Y * direction_y;
        right_eye.y += MOVEMENT_AMPLITUDE_Y * direction_y;

        int height_change =
            (i == 1) ? -BLINK_AMPLITUDE : BLINK_AMPLITUDE;

        right_eye.height += height_change;
        left_eye.height += height_change;

        draw_frame();

        delay(1);
    }
}


// =====================================================
// MOVE BIG EYE
// =====================================================

void move_big_eye(int direction) {

    reset_eyes(false);

    const int OVERSIZE_AMOUNT = 1;
    const int MOVEMENT_AMPLITUDE = 2;
    const int BLINK_AMPLITUDE = 5;

    // Move eyes out

    for (int i = 0; i < 3; i++) {

        left_eye.x += MOVEMENT_AMPLITUDE * direction;
        right_eye.x += MOVEMENT_AMPLITUDE * direction;

        right_eye.height -= BLINK_AMPLITUDE;
        left_eye.height -= BLINK_AMPLITUDE;

        EyeState* target_eye =
            (direction > 0) ? &right_eye : &left_eye;

        target_eye->height += OVERSIZE_AMOUNT;
        target_eye->width += OVERSIZE_AMOUNT;

        draw_frame();

        delay(1);
    }


    for (int i = 0; i < 3; i++) {

        left_eye.x += MOVEMENT_AMPLITUDE * direction;
        right_eye.x += MOVEMENT_AMPLITUDE * direction;

        right_eye.height += BLINK_AMPLITUDE;
        left_eye.height += BLINK_AMPLITUDE;

        EyeState* target_eye =
            (direction > 0) ? &right_eye : &left_eye;

        target_eye->height += OVERSIZE_AMOUNT;
        target_eye->width += OVERSIZE_AMOUNT;

        draw_frame();

        delay(1);
    }

    delay(1000);


    // Move eyes back

    for (int i = 0; i < 3; i++) {

        left_eye.x -= MOVEMENT_AMPLITUDE * direction;
        right_eye.x -= MOVEMENT_AMPLITUDE * direction;

        right_eye.height -= BLINK_AMPLITUDE;
        left_eye.height -= BLINK_AMPLITUDE;

        EyeState* target_eye =
            (direction > 0) ? &right_eye : &left_eye;

        target_eye->height -= OVERSIZE_AMOUNT;
        target_eye->width -= OVERSIZE_AMOUNT;

        draw_frame();

        delay(1);
    }


    for (int i = 0; i < 3; i++) {

        left_eye.x -= MOVEMENT_AMPLITUDE * direction;
        right_eye.x -= MOVEMENT_AMPLITUDE * direction;

        right_eye.height += BLINK_AMPLITUDE;
        left_eye.height += BLINK_AMPLITUDE;

        EyeState* target_eye =
            (direction > 0) ? &right_eye : &left_eye;

        target_eye->height -= OVERSIZE_AMOUNT;
        target_eye->width -= OVERSIZE_AMOUNT;

        draw_frame();

        delay(1);
    }

    reset_eyes();
}


void move_right_big_eye() {
    move_big_eye(1);
}


void move_left_big_eye() {
    move_big_eye(-1);
}


// =====================================================
// ANIMATION CONTROLLER
// =====================================================

void launch_animation_with_index(int animation_index) {

    switch (animation_index) {

        case WAKEUP:
            wakeup();
            break;

        case RESET:
            reset_eyes(true);
            break;

        case MOVE_RIGHT_BIG:
            move_right_big_eye();
            break;

        case MOVE_LEFT_BIG:
            move_left_big_eye();
            break;

        case BLINK_LONG:
            blink(12);
            delay(1000);
            break;

        case BLINK_SHORT:
            blink(12);
            break;

        case HAPPY:
            happy_eye();
            break;

        case SLEEP:
            sleep();
            break;

        case SACCADE_RANDOM:

            reset_eyes(true);

            for (int i = 0; i < 20; i++) {

                int dir_x = random(-1, 2);
                int dir_y = random(-1, 2);

                saccade(dir_x, dir_y);

                delay(1);

                saccade(-dir_x, -dir_y);

                delay(1);
            }

            break;

        default:
            break;
    }
}


// =====================================================
// SETUP
// =====================================================

void setup() {

    Serial.begin(BAUD_RATE);

    g_init_display();

    randomSeed(micros());

    sleep();

    g_update_display();

    Serial.println("READY");

    delay(3000);


    //GOMBIK
    pinMode(buttonPin, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(buttonPin), stiskGombiku, FALLING);

    //GOMBIK
}


// =====================================================
// LOOP
// =====================================================

void loop() {

     // GOMBIK
    if (!displejZapnuty) {
    sleep();
    return;
  }


  // GOMBIK


    if (demo_mode == 1) {

        launch_animation_with_index(current_animation_index++);

        if (current_animation_index >= MAX_ANIMATIONS) {
            current_animation_index = 0;
        }
    }


    // Serial commands: A0, A1, A2 ... A8

    if (Serial.available() > 0) {

        char firstChar = Serial.peek();

        if (firstChar == 'A' || firstChar == 'a') {

            demo_mode = 0;

            Serial.read();

            int anim_index = Serial.parseInt();

            if (anim_index >= 0 && anim_index < MAX_ANIMATIONS) {

                launch_animation_with_index(anim_index);

                Serial.print("Executed animation: ");
                Serial.println(anim_index);
            }

        } else {

            Serial.read();
        }
    }
}





