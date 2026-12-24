/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
struct V2 {
    float x;
    float y;
    V2() {}
    V2(float a, float b) : x(a), y(b) {}
    V2(const V2 &o) : x(o.x), y(o.y) {}
    V2 operator-() const __asm__("FUN_09275e10");
    V2 &operator+=(const V2 &o) __asm__("FUN_09275ed0");
};

V2 V2::operator-() const
{
    return V2(-x, -y);
}

V2 &V2::operator+=(const V2 &o)
{
    x += o.x;
    y += o.y;
    return *this;
}
