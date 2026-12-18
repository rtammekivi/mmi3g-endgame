/* cflags: -gcc=3.4 -Os -fno-omit-frame-pointer -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct P08436fb0 {
    short a;
    short b;
    void init(const short &x, const short &y) __asm__("FUN_08436fb0");
};
void P08436fb0::init(const short &x, const short &y)
{
    a = x;
    b = y;
}
