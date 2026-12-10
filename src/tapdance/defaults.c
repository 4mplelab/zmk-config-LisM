/*
 * Default tap dances (lism,runtime-tapdance-default): created in the runtime tap dance module after
 * settings are loaded, when no tap dance of that name exists yet. Saved like any tap dance, so they
 * keep their id and can be edited (or deleted) in 4mple Keeb Studio / DYA Studio.
 * SPDX-License-Identifier: MIT
 */
#define DT_DRV_COMPAT lism_runtime_tapdance_default

#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/logging/log.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <zmk/keymap.h>
#include <zmk/workqueue.h>
#include <cormoran/zmk/custom_settings.h>
#include <cormoran/runtime_tapdance/runtime_tapdance.h>

LOG_MODULE_DECLARE(zmk, CONFIG_ZMK_LOG_LEVEL);

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)

struct tapdance_default {
    const char *name;
    const struct zmk_behavior_binding *bindings;
    size_t count;
};

#define TD_BINDINGS(n) {LISTIFY(DT_PROP_LEN(n, bindings), ZMK_KEYMAP_EXTRACT_BINDING, (, ), n)}
#define TD_INST(n)                                                                                 \
    BUILD_ASSERT(DT_PROP_LEN(n, bindings) <= 3, "a tap dance has at most 3 bindings");             \
    static const struct zmk_behavior_binding td_bindings_##n[] = TD_BINDINGS(n);                   \
    static const struct tapdance_default td_default_##n = {                                        \
        .name = DT_PROP(n, tapdance_name), .bindings = td_bindings_##n,                            \
        .count = DT_PROP_LEN(n, bindings)};
DT_FOREACH_STATUS_OKAY(lism_runtime_tapdance_default, TD_INST)
#define TD_PTR(n) &td_default_##n,
static const struct tapdance_default *const defaults[] = {
    DT_FOREACH_STATUS_OKAY(lism_runtime_tapdance_default, TD_PTR)};

struct find {
    const char *name;
    bool found;
};
static int find_cb(uint32_t index, const char *name, bool unsaved, void *context) {
    struct find *f = context;
    if (strcmp(name, f->name) == 0) {
        f->found = true;
    }
    return 0;
}

static void seed(struct k_work *work) {
    for (size_t i = 0; i < ARRAY_SIZE(defaults); i++) {
        const struct tapdance_default *d = defaults[i];
        struct find f = {.name = d->name};
        zmk_runtime_tapdance_for_each(find_cb, &f);
        if (f.found) {
            continue;
        }
        uint32_t index;
        int rc = zmk_runtime_tapdance_create(d->name, true, &index);
        if (rc) {
            LOG_ERR("default tap dance %s: create failed (%d)", d->name, rc);
            continue;
        }
        for (size_t t = 0; t < d->count; t++) {
            const struct zmk_custom_setting_behavior_value value = {
                .behavior_id = zmk_behavior_get_local_id(d->bindings[t].behavior_dev),
                .param1 = d->bindings[t].param1,
                .param2 = d->bindings[t].param2,
            };
            rc = zmk_runtime_tapdance_set_binding(index, t + 1, &value, true);
            if (rc) {
                LOG_ERR("default tap dance %s: tap %d failed (%d)", d->name, (int)t + 1, rc);
            }
        }
        LOG_INF("default tap dance %s created as &rtd %u", d->name, index);
    }
}
static K_WORK_DEFINE(seed_work, seed);

/*
 * Runs once settings_load() has loaded every source. The writes go to ZMK's low-priority work queue
 * (made for saving settings): on the system work queue, waiting for the flash would hold up Bluetooth.
 */
static int seed_after_load(void) {
    k_work_submit_to_queue(zmk_workqueue_lowprio_work_q(), &seed_work);
    return 0;
}
SETTINGS_STATIC_HANDLER_DEFINE(lism_tapdance_defaults, "lism_tapdance_defaults", NULL, NULL,
                               seed_after_load, NULL);

#endif
