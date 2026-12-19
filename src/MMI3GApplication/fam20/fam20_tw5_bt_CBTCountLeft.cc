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

int count08990a18(char *self) __asm__("FUN_08990a18");
int count08990a18(char *self)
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
        n += e->m_state == 2;
    }
    return n;
}
