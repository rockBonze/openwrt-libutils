#ifndef __UTILS_TIME_H__
#define __UTILS_TIME_H__

#include <stddef.h>
#include <time.h>

long long utils_time_now_ms(void);
time_t utils_time_now_sec(void);
int utils_time_local_r(time_t ts, struct tm *out);
int utils_time_mktime_local(struct tm *in, time_t *out);
int utils_time_format_local(time_t ts, char *buf, size_t len, const char *fmt);
int utils_time_get_stamp(long *stamp);
int utils_time_get_string_by_format(const char *fmt, char *buf, size_t len);

#endif
