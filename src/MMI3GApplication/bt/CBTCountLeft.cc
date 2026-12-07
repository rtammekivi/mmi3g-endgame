/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CountElem {
    int m_state;
    int m_4;
};
struct CountList {
    int m_count;
};
CountElem *countAt(CountList *l, int i) __asm__("FUN_084ab284");
CountElem *countAt2(CountList *l, int i) __asm__("FUN_084ab2ec");

int count0897e5f4(char *self) __asm__("FUN_0897e5f4");
int count0897e5f4(char *self)
{
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state != 2)
        return 0;
    int n = 0;
    int i = 0;
    while (i < ((CountList *)(base + 16))->m_count) {
        CountElem *e = countAt((CountList *)(base + 16), i++);
        n += e->m_state == 4;
    }
    return n;
}

int count0897e77c(char *self) __asm__("FUN_0897e77c");
int count0897e77c(char *self)
{
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state != 2)
        return 0;
    int n = 0;
    int i = 0;
    while (i < ((CountList *)(base + 16))->m_count) {
        CountElem *e = countAt((CountList *)(base + 16), i++);
        n += e->m_state == 1;
    }
    return n;
}

int count0897e7dc(char *self) __asm__("FUN_0897e7dc");
int count0897e7dc(char *self)
{
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state != 2)
        return 0;
    int n = 0;
    int i = 0;
    while (i < ((CountList *)(base + 16))->m_count) {
        CountElem *e = countAt((CountList *)(base + 16), i++);
        n += e->m_state == 5;
    }
    return n;
}

int count0897efe4(char *self) __asm__("FUN_0897efe4");
int count0897efe4(char *self)
{
    char *o = *(char **)(*(char **)(self + 0x4e4) + 20);
    int state = *(int *)(o + 0x194);
    char *base = o + 0x9c;
    if (state != 2)
        return 0;
    int n = 0;
    int i = 0;
    while (i < ((CountList *)(base + 16))->m_count) {
        CountElem *e = countAt2((CountList *)(base + 112), i++);
        n += e->m_state == 1;
    }
    return n;
}
