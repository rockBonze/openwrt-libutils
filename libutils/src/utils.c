#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

void utils_free(void **p)
{
    if (!p || !*p) {
        return;
    }

    free(*p);
    *p = NULL;
}

char *utils_strdup(const char *buf)
{
    if (!buf) {
        return NULL;
    }
    
	return strdup(buf);
}

int utils_exec_syscmd(const char *fmt, ...)
{
    char cmd[1024];
    va_list ap;
    int ret;
    int len;

    if (!fmt || !*fmt) {
        return RET_ERR;
    }

    memset(cmd, 0, sizeof(cmd));
    va_start(ap, fmt);
    len = vsnprintf(cmd, sizeof(cmd), fmt, ap);
    va_end(ap);
    if (len < 0 || (size_t)len >= sizeof(cmd)) {
        return RET_ERR;
    }

    ret = system(cmd);
    if (ret != 0) {
        return RET_ERR;
    }

    return RET_OK;
}
