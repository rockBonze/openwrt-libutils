#ifndef __UTILS_H__
#define __UTILS_H__

#include <stddef.h>
#include <stdarg.h>

#define RET_OK 0
#define RET_ERR (-1)

void utils_free(void **p);

char *utils_strdup(const char *buf);

int utils_exec_syscmd(const char *fmt, ...);


#endif
