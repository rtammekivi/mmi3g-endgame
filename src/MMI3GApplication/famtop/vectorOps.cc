/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
float sqrtf093c75c0(float v) __asm__("FUN_08049788");
struct V2 {
    float x;
    float y;
    V2() {}
    V2(float a, float b) : x(a), y(b) {}
    V2(const V2 &o) : x(o.x), y(o.y) {}
    V2 operator-() const __asm__("FUN_09275e10");
    V2 &operator+=(const V2 &o) __asm__("FUN_09275ed0");
};

struct V3 {
    float x;
    float y;
    float z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
    V3(const V3 &o) : x(o.x), y(o.y), z(o.z) {}
    V3 operator-() const __asm__("FUN_093c7584");
    V3 operator*(float s) const __asm__("FUN_093c7548");
    float length() const __asm__("FUN_093c75c0");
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

V3 V3::operator*(float s) const
{
    return V3(x * s, y * s, z * s);
}

float V3::length() const
{
    return sqrtf093c75c0(x * x + y * y + z * z);
}

V3 V3::operator-() const
{
    return V3(-x, -y, -z);
}
