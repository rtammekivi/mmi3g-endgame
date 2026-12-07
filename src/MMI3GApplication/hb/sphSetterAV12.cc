/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct S09064304 {
    void set(short v) __asm__("FUN_09064304");
    void notify(unsigned id) __asm__("FUN_090634d0");
    int &word(int off) { return *(int *)((char *)this + off); }
    short &val(int off) { return *(short *)((char *)this + off); }
};

void S09064304::set(short v)
{
    if (word(560) != 2 || val(224) != v) {
        val(224) = v;
        notify(0xc0000001);
    }
}
