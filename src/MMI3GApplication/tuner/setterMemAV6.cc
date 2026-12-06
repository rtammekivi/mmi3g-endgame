/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memcpy=0x08049910 */

extern "C" void *memcpy(void *dst, const void *src, unsigned n);

struct T091a241c {
    bool eq(const T091a241c &v) __asm__("FUN_0907ace0");
    char m_raw[32];
};

struct S091a241c {
    void set(const T091a241c &v) __asm__("FUN_091a241c");
    void notify(unsigned id) __asm__("FUN_091a1ee0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091a241c &obj(int off) { return *(T091a241c *)((char *)this + off); }
};

void S091a241c::set(const T091a241c &v)
{
    if (word(344) != 2 || !obj(168).eq(v)) {
        memcpy(&obj(168), &v, 32);
        notify(0xc000000a);
    }
}

struct T091a2480 {
    bool eq(const T091a2480 &v) __asm__("FUN_0907ac68");
    char m_raw[28];
};

struct S091a2480 {
    void set(const T091a2480 &v) __asm__("FUN_091a2480");
    void notify(unsigned id) __asm__("FUN_091a1ee0");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091a2480 &obj(int off) { return *(T091a2480 *)((char *)this + off); }
};

void S091a2480::set(const T091a2480 &v)
{
    if (word(340) != 2 || !obj(140).eq(v)) {
        memcpy(&obj(140), &v, 28);
        notify(0xc0000009);
    }
}
