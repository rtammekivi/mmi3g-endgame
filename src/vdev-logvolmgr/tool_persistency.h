#ifndef TOOL_PERSISTENCY_H
#define TOOL_PERSISTENCY_H

int tool_persistency_exists(const char *prefix, const char *name) __asm__("FUN_08061780");
int tool_persistency_kill_all(const char *prefix) __asm__("FUN_08061860");
int tool_persistency_kill_file_bag(const char *prefix, const char *text, unsigned long id) __asm__("FUN_080618e0");
int tool_persistency_get_file_bag(const char *prefix, const char *text, unsigned long id, char *bag, int size)
    __asm__("FUN_08061a00");
int tool_persistency_put_file_bag(const char *prefix, const char *text, unsigned long id, char *bag, int size)
    __asm__("FUN_08061cc0");

#endif
