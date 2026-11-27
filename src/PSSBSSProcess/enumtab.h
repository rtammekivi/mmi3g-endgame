#ifndef ENUMTAB_H
#define ENUMTAB_H

struct enumtab {
    int val;
    const char *name;
};

int enumtab_fromStr(const char *s, int *out, const struct enumtab *t) __asm__("FUN_081fb798");
int enumtab_toStr(int v, const char **out, const struct enumtab *t) __asm__("FUN_081fb7f8");

#endif
