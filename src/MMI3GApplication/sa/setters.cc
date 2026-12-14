/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

void *cpy091a30b4(void *, const void *, unsigned) __asm__("FUN_08049910");
struct T091a30b4 {
    bool eq(const T091a30b4 &v) __asm__("FUN_0907ae06");
    char m_raw[8];
};
struct S091a30b4 {
    void set(const T091a30b4 &v) __asm__("FUN_091a30b4");
    void notify(unsigned id) __asm__("FUN_091a2f48");
    int &word(int base, int off) { return *(int *)((char *)this + base + off); }
    T091a30b4 &obj(int off) { return *(T091a30b4 *)((char *)this + off); }
};
void S091a30b4::set(const T091a30b4 &v)
{
    if (word(124, 32) != 2 || !obj(116).eq(v)) {
        cpy091a30b4(&obj(116), &v, 8);
        notify(0xc0000002);
    }
}

struct T091b87ac {
    bool eq(const T091b87ac &v) __asm__("FUN_0907c51e");
    int a, b;
};
struct S091b87ac {
    void set(const T091b87ac &v) __asm__("FUN_091b87ac");
    void notify(unsigned id) __asm__("FUN_091b858c");
    int &word(int off) { return *(int *)((char *)this + off); }
    T091b87ac &obj2(int b, int off) { return *(T091b87ac *)((char *)this + b + off); }
    T091b87ac &obj(int off) { return *(T091b87ac *)((char *)this + off); }
};
void S091b87ac::set(const T091b87ac &v)
{
    if (word(200) != 2 || !obj(172).eq(v)) {
        obj2(124, 48) = v;
        notify(0xc0000005);
    }
}
