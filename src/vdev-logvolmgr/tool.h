#ifndef TOOL_H
#define TOOL_H

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

int tool_test_symlink(const char *target, const char *path) __asm__("FUN_0805e380");
int tool_test_stat(const char *path) __asm__("FUN_0805e400");
int tool_test_eject(const char *device, const char *path, const char *file, int cycles) __asm__("FUN_0805e4a0");

int tool_assisted_retry(int err, int flags) __asm__("FUN_0805e620");
int tool_assisted_stat_keyword(const char *path, struct stat *st, int retries, const char *keyword) __asm__("FUN_0805e680");
int tool_assisted_stat(const char *path, struct stat *st, int retries) __asm__("FUN_0805e7c0");
int tool_assisted_fread(int size, void *buf, FILE *fp) __asm__("FUN_0805e7e0");
int tool_assisted_read(int fd, int size, void *buf) __asm__("FUN_0805ea60");
char *tool_assisted_fgets(char *buf, int size, FILE *fp) __asm__("FUN_0805ed20");

#endif
