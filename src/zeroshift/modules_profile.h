// SPDX-License-Identifier: MIT
#pragma once
#include <zeroshift/profile.h>

/* Central only: read or write the other half's profile over the split relay. */
int lism_remote_profile(const uint8_t *requested, struct zeroshift_state *state);
