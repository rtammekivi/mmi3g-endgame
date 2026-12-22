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

int tool_xor(unsigned char *data, const unsigned char *mask, int size) __asm__("FUN_08061540");
int tool_calc_md5(int fd, off64_t offset, unsigned char *digest, off64_t size) __asm__("FUN_08061580");

int tool_copy(const char *from, const char *to, int f2, int f3, int f4) __asm__("FUN_080627e0");
int tool_copy_file_silent(const char *from, const char *to, int f2, int f3, int f4) __asm__("FUN_08060320");
int tool_copy_file(const char *from, const char *to, int f2, int f3, int f4) __asm__("FUN_080603a0");
int tool_forced_delete_directory(const char *path) __asm__("FUN_08060420");

int tool_fsys_check(const char *path) __asm__("FUN_080605a0");
int tool_fsys_remount(const char *device, const char *path, int mode, int flags) __asm__("FUN_080605e0");
int tool_fsys_mount(const char *device, const char *path, int mode, int flags) __asm__("FUN_08060980");
int tool_fsys_dismount(const char *device, const char *path, int mode, int flags) __asm__("FUN_08060e40");
int tool_fsys_make_perm_symlink(const char *target, const char *path) __asm__("FUN_08060f40");
int tool_fsys_destroy_perm_symlink(const char *path) __asm__("FUN_08061040");
int tool_fsys_make_symlink(const char *target, const char *path) __asm__("FUN_08061200");
int tool_fsys_is_mounted(const char *path, char *target, int size) __asm__("FUN_080612e0");
int tool_fsys_destroy_symlink(const char *path) __asm__("FUN_080614a0");

#endif
