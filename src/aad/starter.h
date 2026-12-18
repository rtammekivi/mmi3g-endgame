#ifndef AAD_STARTER_H
#define AAD_STARTER_H

#define STARTER_NONE (-2L)
#define STARTER_LIMIT (-1L)

long starter_await(const char *package, unsigned limit_ms);

#endif
