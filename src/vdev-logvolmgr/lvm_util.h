#ifndef LVM_UTIL_H
#define LVM_UTIL_H

int lvm_delay(int msec) __asm__("FUN_080635c0");
void lvm_strip(char *s) __asm__("FUN_08063680");
void lvm_strip_quotes(char *s) __asm__("FUN_08063720");
int lvm_make_id(const char *text, unsigned long id, char *out, int size) __asm__("FUN_08063760");
int lvm_has_parent_ref(const char *path) __asm__("FUN_08063860");
void lvm_strip_newlines(char *s) __asm__("FUN_080638a0");
void lvm_strip_path_newlines(char *s) __asm__("FUN_08063900");
char *lvm_join_path(const char *dir, const char *name) __asm__("FUN_08063960");
int lvm_has_suffix(const char *s, const char *suffix) __asm__("FUN_08063a60");
int lvm_time_ms(void) __asm__("FUN_08064000");

#endif
