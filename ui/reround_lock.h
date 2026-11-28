/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef REROUND_LOCK_H
#define REROUND_LOCK_H
#include <stdint.h>
void reround_lock_init(void);
void reround_lock_tick(uint32_t last_activity);
int reround_lock_is_locked(void);
int reround_lock_enabled(void);
void reround_lock_now(void);
void reround_lock_set_timeout(int index);
#endif
