#ifndef CHBTRACEMACROS_H
#define CHBTRACEMACROS_H

#include "CHBTrace.h"

#define TRACE_INFO(trace, ...) do { (trace).info(__VA_ARGS__); } while (0)
#define TRACE_WARNING(trace, ...) do { (trace).warning(__VA_ARGS__); } while (0)
#define TRACE_ERROR(trace, ...) do { (trace).error(__VA_ARGS__); } while (0)

#endif
