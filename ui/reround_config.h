/* SPDX-License-Identifier: GPL-3.0-or-later */
/* Safe defaults. The ignored reround_config.local.h overrides these on a private build. */
#ifndef REROUND_CONFIG_H
#define REROUND_CONFIG_H
#if defined(__has_include)
# if __has_include("reround_config.local.h")
#  include "reround_config.local.h"
# endif
#endif
#ifndef REROUND_LOCK_ENABLED
#define REROUND_LOCK_ENABLED 0
#endif
#ifndef REROUND_PIN_LENGTH
#define REROUND_PIN_LENGTH 0
#endif
#ifndef REROUND_PIN_SALT_HEX
#define REROUND_PIN_SALT_HEX ""
#endif
#ifndef REROUND_PIN_HASH_HEX
#define REROUND_PIN_HASH_HEX ""
#endif
#ifndef REROUND_PIN_ITERATIONS
#define REROUND_PIN_ITERATIONS 120000
#endif
#ifndef REROUND_LOCK_TIMEOUT_DEFAULT
#define REROUND_LOCK_TIMEOUT_DEFAULT 5
#endif
#ifndef REROUND_OWNER_NAME
#define REROUND_OWNER_NAME ""
#endif
#ifndef REROUND_OWNER_PHONE
#define REROUND_OWNER_PHONE ""
#endif
#ifndef REROUND_OWNER_EMAIL
#define REROUND_OWNER_EMAIL ""
#endif
#ifndef REROUND_OWNER_EXTRA_LABEL
#define REROUND_OWNER_EXTRA_LABEL ""
#endif
#ifndef REROUND_OWNER_EXTRA_VALUE
#define REROUND_OWNER_EXTRA_VALUE ""
#endif
#ifndef REROUND_OWNER_MESSAGE
#define REROUND_OWNER_MESSAGE ""
#endif
#endif
