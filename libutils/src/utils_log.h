#ifndef __UTILS_LOG_H__
#define __UTILS_LOG_H__

#include <syslog.h>

#include "utils.h"

/*
 * Syslog uses lower numeric values for higher severity. Setting the threshold
 * to LOG_INFO keeps info/warn/error and filters debug noise by default.
 */

#define OPEN_LOG(ident) openlog((ident), LOG_PID, LOG_USER)
#define CLOSE_LOG() closelog()

#define LOG_THRESHOLD LOG_INFO
#define LOG_ENABLED(level) ((level) <= LOG_THRESHOLD)

#define LOG(level, fmt, ...)                                                 \
	do {                                                                 \
		if (LOG_ENABLED(level)) {                            \
			if ((level) == LOG_DEBUG)                            \
				syslog((level), "<%s>: " fmt, __func__, ##__VA_ARGS__); \
			else                                                 \
				syslog((level), fmt, ##__VA_ARGS__);         \
		}                                                            \
	} while (0)

#define ERROR_LOG(fmt, ...) LOG(LOG_ERR, fmt, ##__VA_ARGS__)
#define WARN_LOG(fmt, ...) LOG(LOG_WARNING, fmt, ##__VA_ARGS__)
#define INFO_LOG(fmt, ...) LOG(LOG_INFO, fmt, ##__VA_ARGS__)
#define DEBUG_LOG(fmt, ...) LOG(LOG_DEBUG, fmt, ##__VA_ARGS__)

#endif
