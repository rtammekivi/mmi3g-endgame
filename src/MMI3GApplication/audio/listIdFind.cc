/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9L08438610C1ERKS_=0x08063318 _ZN9L08438610D1Ev=0x0806318c */

struct E08438610 {
    unsigned short m_0;
    unsigned short m_2;
    short m_4;
};
struct L08438610 {
    int m_count;
    int m_pad[7];
    L08438610(const L08438610 &o);
    ~L08438610();
    E08438610 *at(int i) __asm__("FUN_08085cd4");
};
int f08438610(char *self, unsigned id) __asm__("FUN_08438610");
int f08438610(char *self, unsigned id)
{
    int found = 0;
    char *p = *(char **)(self + 344);
    int state = *(int *)(p + 444);
    L08438610 list(*(L08438610 *)(p + 100));
    if (state == 2) {
        for (int i = 0; i < list.m_count && !(list.at(i)->m_2 > id); i++) {
            if (id == list.at(i)->m_2 && list.at(i)->m_4 == 0)
                found = 1;
        }
    }
    return found;
}
