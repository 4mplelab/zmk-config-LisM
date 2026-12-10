// SPDX-License-Identifier: MIT
//
// ZeroShift Studio RPC on the central. The descriptor comes from
// config/zeroshift.json. The central may be either half (lism-central snippet),
// so compare the requested side with the half this firmware is built for.

#include <zephyr/sys/util.h>
#include <zeroshift/studio.h>
#include "modules_profile.h"

const char zeroshift_studio_descriptor[] =
#include "descriptor.inc"
    ;

int zeroshift_studio_profile(bool right, const uint8_t *requested, struct zeroshift_state *state) {
    const bool local = right == IS_ENABLED(CONFIG_SHIELD_LISM_R);
    return local ? zeroshift_profile(requested, state) : lism_remote_profile(requested, state);
}
