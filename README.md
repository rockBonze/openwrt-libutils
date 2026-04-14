**简体中文 | [English](README_EN.md)**

<div align="center">

# openwrt-libutils

**OpenWrt C 软件包通用工具库**

[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![OpenWrt](https://img.shields.io/badge/OpenWrt-%E2%89%A521.02-brightgreen.svg)](https://openwrt.org)

</div>

---

## 简介

为 OpenWrt C 软件包提供常用辅助函数，涵盖内存管理、日志、时间处理和 UCI 配置访问四个模块。以共享库形式安装，多个软件包可共用同一份实现。

---

## 模块说明

### `utils.h` — 核心工具

```c
void  utils_free(void **p);                        // 释放内存并将指针置 NULL
char *utils_strdup(const char *buf);               // 带空指针保护的 strdup
int   utils_exec_syscmd(const char *fmt, ...);     // 格式化 shell 命令执行
```

### `utils_log.h` — syslog 宏

对 `syslog(3)` 的轻量封装。默认阈值为 `LOG_INFO`，DEBUG 消息编译进去但运行时过滤。

```c
OPEN_LOG("myapp");        // openlog 封装
CLOSE_LOG();              // closelog 封装

ERROR_LOG(fmt, ...);      // LOG_ERR
WARN_LOG(fmt, ...);       // LOG_WARNING
INFO_LOG(fmt, ...);       // LOG_INFO
DEBUG_LOG(fmt, ...);      // LOG_DEBUG — 自动附带 __func__ 前缀
```

### `utils_time.h` — 时间工具

```c
long long utils_time_now_ms(void);                                    // 当前时间（毫秒）
time_t    utils_time_now_sec(void);                                   // 当前时间（秒）
int       utils_time_local_r(time_t ts, struct tm *out);              // 线程安全的 localtime
int       utils_time_mktime_local(struct tm *in, time_t *out);        // 本地 struct tm → time_t
int       utils_time_format_local(time_t ts, char *buf, size_t len,
                                  const char *fmt);                   // strftime 封装
int       utils_time_get_stamp(long *stamp);                          // 获取当前 Unix 时间戳
int       utils_time_get_string_by_format(const char *fmt,
                                          char *buf, size_t len);     // 格式化当前时间字符串
```

### `utils_uci.h` — UCI 封装

每次调用独立分配 `uci_context`，操作完成后立即释放。返回字符串由调用方负责 `free()`。

```c
/* 读取 */
char *uci_config_get(const char *key);                        // 读取 string 类型配置项（调用方释放）
char *uci_config_get_list(const char *key, const char *sep);  // 读取 list 并用 sep 拼接（调用方释放）

/* 写入（暂存到 UCI delta，需 commit 才持久化）*/
int uci_config_set(const char *key, const char *value);
int uci_config_add_list(const char *key, const char *value);
int uci_config_del(const char *key);
int uci_config_commit(const char *package_name);

/* 写入并立即提交 */
int uci_config_set_commit(const char *key, const char *value);
int uci_config_add_list_commit(const char *key, const char *value);
int uci_config_del_commit(const char *key);
```

key 格式：`"package.section.option"`，例如 `"network.wan.device"`。

---

## 安装

在 OpenWrt 构建树的 `feeds.conf`（或 `feeds.conf.default`）中添加：

```
src-git libutils https://github.com/rockBonze/openwrt-libutils.git
```

```bash
./scripts/feeds update libutils
./scripts/feeds install libutils
```

本地开发时使用 `src-link`：

```
src-link libutils /path/to/openwrt-libutils
```

---

## 在软件包中使用

**`Makefile`** — 声明依赖：

```makefile
define Package/mypackage
  ...
  DEPENDS:=+libutils
endef
```

**`src/Makefile`** — 链接库：

```makefile
CFLAGS  += -I$(STAGING_DIR)/usr/include/libutils
LDFLAGS += -lutils
```

**源文件** — 按需引入头文件：

```c
#include <utils.h>
#include <utils_log.h>
#include <utils_time.h>
#include <utils_uci.h>
```

---

## 项目结构

```
openwrt-libutils/
└── libutils/
    ├── Makefile                        # OpenWrt 软件包定义（共享库，ABI version 1）
    └── src/
        ├── utils.c / utils.h           # 核心工具函数
        ├── utils_log.h                 # syslog 宏（仅头文件）
        ├── utils_time.c / utils_time.h # 时间工具
        └── utils_uci.c / utils_uci.h   # UCI 封装
```

---

## 使用此库的项目

- [openwrt-netflow](https://github.com/rockBonze/openwrt-netflow) — 基于接口的流量监控

---

## 许可证

[Apache License 2.0](LICENSE)
