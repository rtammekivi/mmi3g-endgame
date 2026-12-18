/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _Znaj=0x080550c8 _ZdaPv=0x08055104 */
extern char sentinel0804e2dc[] __asm__("d_0807f4f4");

struct Entry0804e350 {
    int m_0;
    int m_4;
    int m_8;
    short m_12;
};

struct Array0804e2dc {
    int m_count;
    Entry0804e350 *m_data;
};

extern Array0804e2dc table0804e310 __asm__("d_08080604");

void destroy0804e2dc(Array0804e2dc *a) __asm__("FUN_0804e2dc");
void destroy0804e2dc(Array0804e2dc *a)
{
    Entry0804e350 *p = a->m_data;
    if (p != (Entry0804e350 *)sentinel0804e2dc) {
        if (p)
            delete[] p;
    }
    a->m_data = 0;
}

void clear0804e310() __asm__("FUN_0804e310");
void clear0804e310()
{
    Entry0804e350 *p = table0804e310.m_data;
    if (p != (Entry0804e350 *)sentinel0804e2dc) {
        if (p)
            delete[] p;
    }
    table0804e310.m_data = (Entry0804e350 *)sentinel0804e2dc;
    table0804e310.m_count = 0;
}

void init0804e350(int n) __asm__("FUN_0804e350");
void init0804e350(int n)
{
    register Array0804e2dc *t __asm__("r8") = &table0804e310;
    if (n) {
        t->m_count = n;
        Entry0804e350 *p = (Entry0804e350 *)operator new[](n * sizeof(Entry0804e350));
        t->m_data = p;
        if (!p) {
            t->m_count = 0;
            t->m_data = (Entry0804e350 *)sentinel0804e2dc;
        } else {
            Entry0804e350 *end = p + t->m_count;
            for (; p != end; p++) {
                p->m_8 = 0;
                p->m_4 = 0;
                p->m_0 = 0;
                p->m_12 = 0x7fff;
            }
        }
    }
    __asm__ volatile ("" : : "r"(t));
}
