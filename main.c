#include <stdio.h>
#include <string.h>
#include "pico/stdlib.h"
#include "tusb.h"
#include "usb_descriptors.h"

#define BUTTON_PIN 2
#define LED_PIN 25

static const char message[] = "root@4585\r";

/* ---------- ASCII → HID (MINIMAL FIX) ---------- */

static uint8_t ascii_to_hid(char c) {
    if (c >= 'a' && c <= 'z') return HID_KEY_A + (c - 'a');
    if (c >= 'A' && c <= 'Z') return HID_KEY_A + (c - 'A');

    if (c >= '1' && c <= '9') return HID_KEY_1 + (c - '1');
    if (c == '0') return HID_KEY_0;

    if (c == ' ') return HID_KEY_SPACE;
    if (c == '\r' || c == '\n') return HID_KEY_ENTER;

    /* ONLY ADD WHAT IS REQUIRED */
    if (c == '@') return HID_KEY_2;
    if (c == '#') return HID_KEY_3;
    if (c == '_') return HID_KEY_MINUS;

    return HID_KEY_NONE;
}

static bool needs_shift(char c) {
    if (c >= 'A' && c <= 'Z') return true;

    /* ONLY ADD WHAT IS REQUIRED */
    if (c == '@') return true;
    else if (c == '#') return true;
    else if (c == '_') return true;

    return false;
}

/* ---------- TinyUSB callbacks (UNCHANGED) ---------- */

uint16_t tud_hid_get_report_cb(
    uint8_t instance,
    uint8_t report_id,
    hid_report_type_t report_type,
    uint8_t* buffer,
    uint16_t reqlen
) {
    return 0;
}

void tud_hid_set_report_cb(
    uint8_t instance,
    uint8_t report_id,
    hid_report_type_t report_type,
    uint8_t const* buffer,
    uint16_t bufsize
) {
}

/* ---------- HID helpers (MINIMAL TIMING FIX) ---------- */

void send_key(uint8_t modifier, uint8_t keycode) {
    uint8_t keycodes[6] = {0};

    // Key press
    keycodes[0] = keycode;
    tud_hid_keyboard_report(0, modifier, keycodes);
    tud_task();
    sleep_ms(10);

    // Key release — FIRST empty report
    memset(keycodes, 0, sizeof(keycodes));
    tud_hid_keyboard_report(0, 0, keycodes);
    tud_task();
    sleep_ms(10);

    // Key release — SECOND empty report (CRITICAL)
    tud_hid_keyboard_report(0, 0, keycodes);
    tud_task();
    sleep_ms(10);
}

void send_char(char c) {
    uint8_t keycode = ascii_to_hid(c);
    if (keycode == HID_KEY_NONE) return;

    uint8_t modifier = needs_shift(c) ? KEYBOARD_MODIFIER_LEFTSHIFT : 0;
    send_key(modifier, keycode);
}

/* ---------- Message typing (LOGIC UNCHANGED) ---------- */

void type_message(void) {
    gpio_put(LED_PIN, 1);

    for (size_t i = 0; i < strlen(message); i++) {
        while (!tud_hid_ready()) {
            tud_task();
            sleep_ms(1);
        }
        send_char(message[i]);
    }

    // ENTER
    send_key(0, HID_KEY_ENTER);
    sleep_ms(50);

    // ESC (KEPT, NOT REMOVED)
    send_key(0, HID_KEY_ESCAPE);

    gpio_put(LED_PIN, 0);
}

/* ---------- main (UNCHANGED LOGIC) ---------- */

int main() {
    gpio_init(LED_PIN);
    gpio_set_dir(LED_PIN, GPIO_OUT);

    gpio_init(BUTTON_PIN);
    gpio_set_dir(BUTTON_PIN, GPIO_IN);
    gpio_pull_up(BUTTON_PIN);

    tusb_init();
    sleep_ms(1500);

    bool last_button_state = true;

    while (1) {
        tud_task();

        bool current_button_state = gpio_get(BUTTON_PIN);

        if (last_button_state && !current_button_state) {
            sleep_ms(40);
            if (!gpio_get(BUTTON_PIN)) {
                type_message();

                while (!gpio_get(BUTTON_PIN)) {
                    tud_task();
                    sleep_ms(10);
                }
            }
        }

        last_button_state = current_button_state;
        sleep_ms(1);
    }
}
