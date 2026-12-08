// headers
#include "common.h"
#include "custom_key.hpp"
#include "pico/critical_section.h"

// hw lib init

// middleware lib init
ledControl LedCtrl = ledControl();
temperature Temperature = temperature();

void core1_entry();

time_ms_t led_timer;
time_ms_t temperature_timer;

typedef struct _btn_map_t {
  int btn;
  uint32_t key;
} btn_map_t;

btn_map_t btn_keyboard[3] = { // map button code to keyboard key
  {PIN_BTN_01, HID_KEY_H},
  {PIN_BTN_02, HID_KEY_S},
  {PIN_BTN_03, HID_KEY_W}
};

// Exchange input snapshots and computed reports without sharing USB driver state.
static critical_section_t io_state_lock;
static uint32_t button_state = 0;
struct keyboard_state_t {
  bool keys_pressed;
  uint8_t key_codes[6];
};
static keyboard_state_t keyboard_state = {};

//////// function ////////

int main() { // uses core 0 to sub core
  // log init
  // uartLog_init(HW_LOG_CH, PIN_LOG_TX, PIN_LOG_RX, HW_LOG_BAUD);
  // uartLog_print("\n\ncustom key booting...\n\n");

  sleep_ms(100);

  LedCtrl.init();
  led_config_t led_config = {.mode = LED_BLINK_REPEAT, .brightness = 255, .update_interval_ms = 500};
  LedCtrl.set_config(LED_CTRL_BUILT_IN, led_config);
  LedCtrl.update();

  // initalizing hardwares
  //LOGI("LED ok\n");
  Temperature.init();
  //LOGI("TEMP ok\n");
  //board_init();
  critical_section_init(&io_state_lock);
  for (const auto &mapping : btn_keyboard) {
    gpio_init(mapping.btn);
    gpio_set_dir(mapping.btn, GPIO_IN);
    gpio_pull_up(mapping.btn);
  }
  usbDevice_init();
  // LOGI("USB ok\n");
  // LOGI("all HWs ok!\n");
  // LOGI("core freq = %ld hz\n", SYS_CLK_KHZ * 1000);
  // hardware initalized

  //LOGI("go to main loop\n");
  multicore_launch_core1(core1_entry);
  // multicore_fifo_push_blocking(1);
  // boot sequence end

  while (true) {
    // Core 0 only samples the active-low inputs; core 1 maps them to keys.
    uint32_t sampled_buttons = 0;
    for (size_t i = 0; i < 3; ++i) {
      if (!gpio_get(btn_keyboard[i].btn)) {
        sampled_buttons |= 1u << i;
      }
    }
    critical_section_enter_blocking(&io_state_lock);
    button_state = sampled_buttons;
    const keyboard_state_t report = keyboard_state;
    critical_section_exit(&io_state_lock);

    // All USB driver access stays on core 0, outside the shared-state lock.
    usbDevice_update_keyboard(report.keys_pressed, report.key_codes);
    usbDevice_update();

    time_ms_t now_time = get_system_time_ms();

    if(system_time_elapsed_ms(now_time, temperature_timer) > 1000) {
      temperature_timer = now_time;
      Temperature.update();
    }
  }

  return 0;
}

void core1_entry() { // uses core 1 to main core
  while (true) {
    critical_section_enter_blocking(&io_state_lock);
    const uint32_t pressed_buttons = button_state;
    critical_section_exit(&io_state_lock);

    keyboard_state_t report = {};
    size_t key_count = 0;
    for (size_t i = 0; i < 3; ++i) {
      if (pressed_buttons & (1u << i)) {
        report.key_codes[key_count++] = btn_keyboard[i].key;
      }
    }
    // An empty report releases all keys; multiple LOW inputs press together.
    report.keys_pressed = key_count != 0;
    critical_section_enter_blocking(&io_state_lock);
    keyboard_state = report;
    critical_section_exit(&io_state_lock);
    sleep_ms(1);
  }
}
