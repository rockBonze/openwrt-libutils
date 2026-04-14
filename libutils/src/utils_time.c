#include <stdio.h>
#include <string.h>

#include "utils.h"
#include "utils_time.h"

long long utils_time_now_ms(void)
{
	struct timespec ts;

	if (clock_gettime(CLOCK_REALTIME, &ts) != 0)
		return 0;

	return ((long long)ts.tv_sec * 1000LL) + (ts.tv_nsec / 1000000LL);
}

time_t utils_time_now_sec(void)
{
	return time(NULL);
}

int utils_time_local_r(time_t ts, struct tm *out)
{
	if (!out)
		return RET_ERR;

	return (localtime_r(&ts, out) != NULL) ? RET_OK : RET_ERR;
}

int utils_time_mktime_local(struct tm *in, time_t *out)
{
	time_t ts;

	if (!in || !out) {
		return RET_ERR;
	}

	ts = mktime(in);
	if (ts < 0) {
		return RET_ERR;
	}

	*out = ts;
	return RET_OK;
}

int utils_time_format_local(time_t ts, char *buf, size_t len, const char *fmt)
{
    struct tm tm_buf;

	if (!buf || len == 0)
		return RET_ERR;

	if (utils_time_local_r(ts, &tm_buf) != RET_OK)
		return RET_ERR;

	if (strftime(buf, len, fmt ? fmt : "%Y-%m-%d %H:%M:%S", &tm_buf) == 0) {
		buf[0] = '\0';
		return RET_ERR;
	}

    return RET_OK;
}

int utils_time_get_stamp(long *stamp)
{
    time_t now;

    if (!stamp) {
        return RET_ERR;
    }

    now = time(NULL);
    if (now < 0) {
        return RET_ERR;
    }

    *stamp = (long)now;
    return RET_OK;
}

int utils_time_get_string_by_format(const char *fmt, char *buf, size_t len)
{
    time_t now;

    if (!buf || len == 0) {
        return RET_ERR;
    }

    now = time(NULL);
    if (now < 0) {
        buf[0] = '\0';
        return RET_ERR;
    }

    return utils_time_format_local(now, buf, len, fmt ? fmt : "%Y-%m-%d %H:%M:%S");
}
