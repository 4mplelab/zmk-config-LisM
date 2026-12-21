// SPDX-License-Identifier: MIT
//
// LisM expansion socket for ZeroShift.
// Every module driver is built in with zephyr,deferred-init; only the module
// saved in ZeroShift is started at boot. Module keys and the encoder push use
// matrix row 4 of the keymap transform (position 33 / 42-44 on the left,
// 38 / 45-47 on the right).
//
// FPC wiring (pcb/modules): 2 = P0.10, 3 = D6, 4 = D4, 5 = D5 on the XIAO.
// Based on te9no/zmk-config-LisM (MIT).

#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/kscan.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/pm/device.h>
#include <zephyr/pm/device_runtime.h>
#include <zmk/events/position_state_changed.h>
#include <zmk/events/sensor_event.h>
#include <zmk/matrix_transform.h>
#include "modules_profile.h"

#define DEV(label) DEVICE_DT_GET(DT_NODELABEL(label))

/*
 * Socket pins are never driven HIGH unless the module that needs it answers, so a
 * different module fitted than the one saved cannot short an output to GND
 * (the stick and the encoder tie their lines to GND):
 * - the key switch / encoder push reads FPC4 against FPC5 held LOW;
 * - the trackball's CS / SCLK / SDIO are let go if the sensor does not answer.
 */
static const struct gpio_dt_spec push_drive = GPIO_DT_SPEC_GET(DT_NODELABEL(module_push_drive), gpios);
static const struct gpio_dt_spec trackball_cs = GPIO_DT_SPEC_GET_BY_IDX(DT_NODELABEL(spi0), cs_gpios, 0);

/* Saved IDs. Keep the numbers when renaming; they are stored in flash. */
enum lism_module {
    LISM_MODULE_NONE = 0,
    LISM_MODULE_KEY_SWITCH = 1,
    LISM_MODULE_ENCODER_V = 2,
    LISM_MODULE_ENCODER_H = 3,
    LISM_MODULE_STICK = 4,
    LISM_MODULE_TRACKBALL = 5,
};

BUILD_ASSERT(ZEROSHIFT_SLOT_COUNT == 1);
ZMK_MATRIX_TRANSFORM_EXTERN(DT_NODELABEL(transform_keymap));

static void key_changed(const struct device *dev, uint32_t row, uint32_t col, bool pressed) {
    int32_t position = zmk_matrix_transform_row_column_to_position(
        ZMK_MATRIX_TRANSFORM_T_FOR_NODE(DT_NODELABEL(transform_keymap)), 4 + row, col);
    if (position >= 0) {
        raise_zmk_position_state_changed((struct zmk_position_state_changed){
            .source = ZMK_POSITION_STATE_CHANGE_SOURCE_LOCAL,
            .position = position,
            .state = pressed,
            .timestamp = k_uptime_get()});
    }
}

static int start_keys(const struct device *dev) {
    int err = device_init(dev);
    if (err) {
        return err;
    }
    err = kscan_config(dev, key_changed);
    if (err) {
        return err;
    }
#if IS_ENABLED(CONFIG_PM_DEVICE_RUNTIME)
    if (pm_device_runtime_is_enabled(dev)) {
        return pm_device_runtime_get(dev);
    }
#endif
#if IS_ENABLED(CONFIG_PM_DEVICE)
    return pm_device_action_run(dev, PM_DEVICE_ACTION_RESUME);
#else
    return kscan_enable_callback(dev);
#endif
}

static int start_push(void) {
    int err = gpio_pin_configure_dt(&push_drive, GPIO_OUTPUT_INACTIVE);
    return err ? err : start_keys(DEV(module_push));
}

/* The sensor did not answer (another module fitted?): SPI pins to their sleep state
 * (disconnected) and CS to an input, so nothing stays driven onto the socket. */
static void release_trackball_pins(void) {
#if IS_ENABLED(CONFIG_PM_DEVICE)
    (void)pm_device_action_run(DEV(spi0), PM_DEVICE_ACTION_SUSPEND);
#endif
    (void)gpio_pin_configure_dt(&trackball_cs, GPIO_DISCONNECTED);
}

static void rotated(const struct device *dev, const struct sensor_trigger *trigger) {
    struct sensor_value value;
    if (sensor_sample_fetch(dev) || sensor_channel_get(dev, trigger->chan, &value)) {
        return;
    }
    /* The index of this hand (lism.dtsi `sensors`): the left hand 0, the right hand 1, whichever is central. */
    raise_zmk_sensor_event((struct zmk_sensor_event){
        .sensor_index = IS_ENABLED(CONFIG_SHIELD_LISM_R) ? 1 : 0,
        .channel_data_size = 1,
        .channel_data = {{.value = value, .channel = trigger->chan}},
        .timestamp = k_uptime_get()});
}

static int start_encoder(void) {
    static const struct sensor_trigger trigger = {.type = SENSOR_TRIG_DATA_READY,
                                                  .chan = SENSOR_CHAN_ROTATION};
    int err = device_init(DEV(module_encoder));
    if (err) {
        return err;
    }
    err = start_push();
    return err ? err : sensor_trigger_set(DEV(module_encoder), &trigger, rotated);
}

bool zeroshift_mode_supported(size_t slot, uint8_t mode) {
    return slot == 0 && mode <= LISM_MODULE_TRACKBALL;
}

int zeroshift_start_mode(size_t slot, uint8_t mode) {
    int err;
    switch (mode) {
    case LISM_MODULE_KEY_SWITCH:
        return start_push();
    case LISM_MODULE_ENCODER_V:
    case LISM_MODULE_ENCODER_H:
        /* Same wiring; vertical / horizontal only changes how apps draw it. */
        return start_encoder();
    case LISM_MODULE_STICK:
        return start_keys(DEV(module_stick));
    case LISM_MODULE_TRACKBALL:
        err = device_init(DEV(spi0));
        if (!err) {
            err = device_init(DEV(module_trackball));
        }
        if (err) {
            /* ZeroShift then reports the slot as not active; 4mple Keeb Studio warns. */
            release_trackball_pins();
        }
        return err;
    default:
        return -EINVAL;
    }
}
