**[简体中文](README.md) | English**

<div align="center">

# openwrt-libutils

**Common utility library for OpenWrt C packages**

[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![OpenWrt](https://img.shields.io/badge/OpenWrt-%E2%89%A521.02-brightgreen.svg)](https://openwrt.org)

</div>

---

## Overview

A lightweight shared utility library for OpenWrt C packages. Provides common helpers across four modules: memory management, logging, time handling, and UCI configuration access. Installed as a shared library so multiple packages share a single implementation.

---

## Modules

### `utils.h` — Core helpers

```c
void  utils_free(void **p);                        // free and NULL the pointer
char *utils_strdup(const char *buf);               // strdup with NULL safety
int   utils_exec_syscmd(const char *fmt, ...);     // formatted shell command execution
```

### `utils_log.h` — Syslog macros

Thin wrappers around `syslog(3)`. Default threshold is `LOG_INFO`; debug messages are compiled in but filtered at runtime.

```c
OPEN_LOG("myapp");        // openlog wrapper
CLOSE_LOG();              // closelog wrapper

ERROR_LOG(fmt, ...);      // LOG_ERR
WARN_LOG(fmt, ...);       // LOG_WARNING
INFO_LOG(fmt, ...);       // LOG_INFO
DEBUG_LOG(fmt, ...);      // LOG_DEBUG — includes __func__ prefix
```

### `utils_time.h` — Time utilities

```c
long long utils_time_now_ms(void);                                    // current time in milliseconds
time_t    utils_time_now_sec(void);                                   // current time in seconds
int       utils_time_local_r(time_t ts, struct tm *out);              // thread-safe localtime
int       utils_time_mktime_local(struct tm *in, time_t *out);        // local struct tm → time_t
int       utils_time_format_local(time_t ts, char *buf, size_t len,
                                  const char *fmt);                   // strftime wrapper
int       utils_time_get_stamp(long *stamp);                          // current Unix timestamp
int       utils_time_get_string_by_format(const char *fmt,
                                          char *buf, size_t len);     // formatted current time string
```

### `utils_uci.h` — UCI wrappers

Each call allocates a fresh `uci_context`, performs the operation, and frees it. Returned strings must be freed by the caller.

```c
/* Read */
char *uci_config_get(const char *key);                        // get string option (caller frees)
char *uci_config_get_list(const char *key, const char *sep);  // get list joined by sep (caller frees)

/* Write (saved to UCI delta; call uci_config_commit to persist) */
int uci_config_set(const char *key, const char *value);
int uci_config_add_list(const char *key, const char *value);
int uci_config_del(const char *key);
int uci_config_commit(const char *package_name);

/* Write + commit in one call */
int uci_config_set_commit(const char *key, const char *value);
int uci_config_add_list_commit(const char *key, const char *value);
int uci_config_del_commit(const char *key);
```

Key format: `"package.section.option"` — e.g. `"network.wan.device"`.

---

## Installation

Add to `feeds.conf` (or `feeds.conf.default`) in your OpenWrt build tree:

```
src-git libutils https://github.com/rockBonze/openwrt-libutils.git
```

```bash
./scripts/feeds update libutils
./scripts/feeds install libutils
```

For local development use `src-link`:

```
src-link libutils /path/to/openwrt-libutils
```

---

## Using in Your Package

**`Makefile`** — declare the dependency:

```makefile
define Package/mypackage
  ...
  DEPENDS:=+libutils
endef
```

**`src/Makefile`** — link the library:

```makefile
CFLAGS  += -I$(STAGING_DIR)/usr/include/libutils
LDFLAGS += -lutils
```

**Source files** — include as needed:

```c
#include <utils.h>
#include <utils_log.h>
#include <utils_time.h>
#include <utils_uci.h>
```

---

## Project Structure

```
openwrt-libutils/
└── libutils/
    ├── Makefile                        # OpenWrt package definition (shared library, ABI version 1)
    └── src/
        ├── utils.c / utils.h           # Core helpers
        ├── utils_log.h                 # Syslog macros (header-only)
        ├── utils_time.c / utils_time.h # Time utilities
        └── utils_uci.c / utils_uci.h   # UCI wrappers
```

---

## Known Consumers

- [openwrt-netflow](https://github.com/rockBonze/openwrt-netflow) — per-interface traffic monitor

---

## License

[Apache License 2.0](LICENSE)
