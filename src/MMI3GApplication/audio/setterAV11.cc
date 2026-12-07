/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct T0806d7e8 {
    int eq(const T0806d7e8 &v) __asm__("FUN_0806d7e8");
    int assign(const T0806d7e8 &v) __asm__("FUN_080641d0");
    char m_raw[16];
};

struct T08d67700 {
    int eq(const T08d67700 &v) __asm__("FUN_08d67700");
    int assign(const T08d67700 &v) __asm__("FUN_081152c8");
    char m_raw[16];
};

struct T090617e0 {
    int eq(const T090617e0 &v) __asm__("FUN_090617e0");
    int assign(const T090617e0 &v) __asm__("FUN_090617c8");
    char m_raw[16];
};

struct T0906184c {
    int eq(const T0906184c &v) __asm__("FUN_0906184c");
    int assign(const T0906184c &v) __asm__("FUN_09061834");
    char m_raw[16];
};

struct T090618a8 {
    int eq(const T090618a8 &v) __asm__("FUN_090618a8");
    int assign(const T090618a8 &v) __asm__("FUN_09061ae4");
    char m_raw[16];
};

struct T09061dbc {
    int eq(const T09061dbc &v) __asm__("FUN_09061dbc");
    int assign(const T09061dbc &v) __asm__("FUN_081153c4");
    char m_raw[16];
};

struct T09063090 {
    int eq(const T09063090 &v) __asm__("FUN_09063090");
    int assign(const T09063090 &v) __asm__("FUN_09062fd8");
    char m_raw[16];
};

struct T09063134 {
    int eq(const T09063134 &v) __asm__("FUN_09063134");
    int assign(const T09063134 &v) __asm__("FUN_090583bc");
    char m_raw[16];
};

struct T090631d8 {
    int eq(const T090631d8 &v) __asm__("FUN_090631d8");
    int assign(const T090631d8 &v) __asm__("FUN_09063490");
    char m_raw[16];
};

struct T0906e840 {
    int eq(const T0906e840 &v) __asm__("FUN_0906e840");
    int assign(const T0906e840 &v) __asm__("FUN_0906b168");
    char m_raw[16];
};

class CS {
public:
    void s09060180(int v) __asm__("FUN_09060180");
    void s090601bc(unsigned short v) __asm__("FUN_090601bc");
    void s090601f8(unsigned short v) __asm__("FUN_090601f8");
    void s09060234(unsigned short v) __asm__("FUN_09060234");
    void s09060270(unsigned short v) __asm__("FUN_09060270");
    void s090602ac(unsigned short v) __asm__("FUN_090602ac");
    void s09063ea4(int v) __asm__("FUN_09063ea4");
    void s09063ee0(const T090618a8 & v) __asm__("FUN_09063ee0");
    void s09063f40(const int & v) __asm__("FUN_09063f40");
    void s09063fb0(const int & v) __asm__("FUN_09063fb0");
    void s09063ff0(const int & v) __asm__("FUN_09063ff0");
    void s090640b0(const int & v) __asm__("FUN_090640b0");
    void s090640f0(int v) __asm__("FUN_090640f0");
    void s0906412c(int v) __asm__("FUN_0906412c");
    void s09064168(const T09063134 & v) __asm__("FUN_09064168");
    void s090641c8(int v) __asm__("FUN_090641c8");
    void s09064204(const T090617e0 & v) __asm__("FUN_09064204");
    void s09064264(const int & v) __asm__("FUN_09064264");
    void s090642a4(const T0906184c & v) __asm__("FUN_090642a4");
    void s09064340(int v) __asm__("FUN_09064340");
    void s0906437c(const T08d67700 & v) __asm__("FUN_0906437c");
    void s0906442c(const T09061dbc & v) __asm__("FUN_0906442c");
    void s0906448c(const T09061dbc & v) __asm__("FUN_0906448c");
    void s090644ec(const T09063090 & v) __asm__("FUN_090644ec");
    void s090645a8(int v) __asm__("FUN_090645a8");
    void s090645e4(const int & v) __asm__("FUN_090645e4");
    void s09064624(unsigned char v) __asm__("FUN_09064624");
    void s09064664(int v) __asm__("FUN_09064664");
    void s090646a0(const T090631d8 & v) __asm__("FUN_090646a0");
    void s09068f80(const int & v) __asm__("FUN_09068f80");
    void s0906a9e0(const T0806d7e8 & v) __asm__("FUN_0906a9e0");
    void s0906aaf4(int v) __asm__("FUN_0906aaf4");
    void s0906ab30(int v) __asm__("FUN_0906ab30");
    void s0906ab6c(int v) __asm__("FUN_0906ab6c");
    void s0906e9ec(const T0906e840 & v) __asm__("FUN_0906e9ec");
    void n0905ff9c(unsigned id) __asm__("FUN_0905ff9c");
    void n090634d0(unsigned id) __asm__("FUN_090634d0");
    void n09068f0c(unsigned id) __asm__("FUN_09068f0c");
    void n0906a740(unsigned id) __asm__("FUN_0906a740");
    void n0906e90c(unsigned id) __asm__("FUN_0906e90c");
private:
    template <class T> T &at(int off) { return *(T *)((char *)this + off); }
    template <class T, int B, int D> struct F { char m_pad[D]; T m_v; };
    template <class T, int B, int D> F<T, B, D> &sub() { return *(F<T, B, D> *)((char *)this + B); }
    T0806d7e8 &obj0806d7e8(int off) { return *(T0806d7e8 *)((char *)this + off); }
    T08d67700 &obj08d67700(int off) { return *(T08d67700 *)((char *)this + off); }
    T090617e0 &obj090617e0(int off) { return *(T090617e0 *)((char *)this + off); }
    T0906184c &obj0906184c(int off) { return *(T0906184c *)((char *)this + off); }
    T090618a8 &obj090618a8(int off) { return *(T090618a8 *)((char *)this + off); }
    T09061dbc &obj09061dbc(int off) { return *(T09061dbc *)((char *)this + off); }
    T09063090 &obj09063090(int off) { return *(T09063090 *)((char *)this + off); }
    T09063134 &obj09063134(int off) { return *(T09063134 *)((char *)this + off); }
    T090631d8 &obj090631d8(int off) { return *(T090631d8 *)((char *)this + off); }
    T0906e840 &obj0906e840(int off) { return *(T0906e840 *)((char *)this + off); }
};

void CS::s09060180(int v)
{
    if (sub<int, 124, 20>().m_v != 2 || sub<int, 64, 56>().m_v != v) {
        sub<int, 64, 56>().m_v = v;
        n0905ff9c(0xc0000005);
    }
}

void CS::s090601bc(unsigned short v)
{
    if (sub<int, 124, 16>().m_v != 2 || at<unsigned short>(116) != v) {
        at<unsigned short>(116) = v;
        n0905ff9c(0xc0000004);
    }
}

void CS::s090601f8(unsigned short v)
{
    if (sub<int, 124, 12>().m_v != 2 || at<unsigned short>(114) != v) {
        at<unsigned short>(114) = v;
        n0905ff9c(0xc0000003);
    }
}

void CS::s09060234(unsigned short v)
{
    if (sub<int, 124, 8>().m_v != 2 || at<unsigned short>(112) != v) {
        at<unsigned short>(112) = v;
        n0905ff9c(0xc0000002);
    }
}

void CS::s09060270(unsigned short v)
{
    if (sub<int, 124, 4>().m_v != 2 || at<unsigned short>(110) != v) {
        at<unsigned short>(110) = v;
        n0905ff9c(0xc0000001);
    }
}

void CS::s090602ac(unsigned short v)
{
    if (sub<int, 64, 60>().m_v != 2 || at<unsigned short>(108) != v) {
        at<unsigned short>(108) = v;
        n0905ff9c(0xc0000000);
    }
}

void CS::s09063ea4(int v)
{
    if (at<int>(624) != 2 || at<int>(460) != v) {
        at<int>(460) = v;
        n090634d0(0xc000001b);
    }
}

void CS::s09063ee0(const T090618a8 & v)
{
    if (at<int>(620) != 2 || !obj090618a8(324).eq(v)) {
        obj090618a8(324).assign(v);
        n090634d0(0xc000001a);
    }
}

void CS::s09063f40(const int & v)
{
    if (at<int>(616) != 2 || at<int>(320) != v) {
        at<int>(320) = v;
        n090634d0(0xc0000019);
    }
}

void CS::s09063fb0(const int & v)
{
    if (at<int>(608) != 2 || at<int>(308) != v) {
        at<int>(308) = v;
        n090634d0(0xc0000013);
    }
}

void CS::s09063ff0(const int & v)
{
    if (at<int>(604) != 2 || at<int>(304) != v) {
        at<int>(304) = v;
        n090634d0(0xc0000011);
    }
}

void CS::s090640b0(const int & v)
{
    if (at<int>(592) != 2 || at<int>(280) != v) {
        at<int>(280) = v;
        n090634d0(0xc0000016);
    }
}

void CS::s090640f0(int v)
{
    if (at<int>(588) != 2 || at<int>(276) != v) {
        at<int>(276) = v;
        n090634d0(0xc000000f);
    }
}

void CS::s0906412c(int v)
{
    if (at<int>(584) != 2 || at<int>(272) != v) {
        at<int>(272) = v;
        n090634d0(0xc000000e);
    }
}

void CS::s09064168(const T09063134 & v)
{
    if (at<int>(580) != 2 || !obj09063134(252).eq(v)) {
        obj09063134(252).assign(v);
        n090634d0(0xc000000d);
    }
}

void CS::s090641c8(int v)
{
    if (at<int>(576) != 2 || at<int>(248) != v) {
        at<int>(248) = v;
        n090634d0(0xc000000c);
    }
}

void CS::s09064204(const T090617e0 & v)
{
    if (at<int>(572) != 2 || !obj090617e0(240).eq(v)) {
        obj090617e0(240).assign(v);
        n090634d0(0xc000000b);
    }
}

void CS::s09064264(const int & v)
{
    if (at<int>(568) != 2 || at<int>(236) != v) {
        at<int>(236) = v;
        n090634d0(0xc0000003);
    }
}

void CS::s090642a4(const T0906184c & v)
{
    if (at<int>(564) != 2 || !obj0906184c(228).eq(v)) {
        obj0906184c(228).assign(v);
        n090634d0(0xc0000004);
    }
}

void CS::s09064340(int v)
{
    if (at<int>(556) != 2 || at<int>(220) != v) {
        at<int>(220) = v;
        n090634d0(0xc000000a);
    }
}

void CS::s0906437c(const T08d67700 & v)
{
    if (at<int>(552) != 2 || !obj08d67700(204).eq(v)) {
        obj08d67700(204).assign(v);
        n090634d0(0xc0000009);
    }
}

void CS::s0906442c(const T09061dbc & v)
{
    if (at<int>(544) != 2 || !obj09061dbc(184).eq(v)) {
        obj09061dbc(184).assign(v);
        n090634d0(0xc0000005);
    }
}

void CS::s0906448c(const T09061dbc & v)
{
    if (at<int>(540) != 2 || !obj09061dbc(168).eq(v)) {
        obj09061dbc(168).assign(v);
        n090634d0(0xc0000007);
    }
}

void CS::s090644ec(const T09063090 & v)
{
    if (at<int>(536) != 2 || !obj09063090(140).eq(v)) {
        obj09063090(140).assign(v);
        n090634d0(0xc0000008);
    }
}

void CS::s090645a8(int v)
{
    if (at<int>(528) != 2 || sub<int, 64, 56>().m_v != v) {
        sub<int, 64, 56>().m_v = v;
        n090634d0(0xc0000014);
    }
}

void CS::s090645e4(const int & v)
{
    if (at<int>(524) != 2 || sub<int, 64, 52>().m_v != v) {
        sub<int, 64, 52>().m_v = v;
        n090634d0(0xc0000012);
    }
}

void CS::s09064624(unsigned char v)
{
    if (at<int>(520) != 2 || at<unsigned char>(112) != v) {
        at<unsigned char>(112) = v;
        n090634d0(0xc0000006);
    }
}

void CS::s09064664(int v)
{
    if (at<int>(516) != 2 || sub<int, 64, 44>().m_v != v) {
        sub<int, 64, 44>().m_v = v;
        n090634d0(0xc0000002);
    }
}

void CS::s090646a0(const T090631d8 & v)
{
    if (at<int>(628) != 2 || !obj090631d8(464).eq(v)) {
        obj090631d8(464).assign(v);
        n090634d0(0xc000001c);
    }
}

void CS::s09068f80(const int & v)
{
    if (sub<int, 64, 48>().m_v != 2 || sub<int, 64, 44>().m_v != v) {
        sub<int, 64, 44>().m_v = v;
        n09068f0c(0xc0000000);
    }
}

void CS::s0906a9e0(const T0806d7e8 & v)
{
    if (sub<int, 124, 40>().m_v != 2 || !obj0806d7e8(132).eq(v)) {
        obj0806d7e8(132).assign(v);
        n0906a740(0xc0000006);
    }
}

void CS::s0906aaf4(int v)
{
    if (sub<int, 124, 24>().m_v != 2 || sub<int, 64, 52>().m_v != v) {
        sub<int, 64, 52>().m_v = v;
        n0906a740(0xc0000002);
    }
}

void CS::s0906ab30(int v)
{
    if (sub<int, 124, 20>().m_v != 2 || sub<int, 64, 48>().m_v != v) {
        sub<int, 64, 48>().m_v = v;
        n0906a740(0xc0000001);
    }
}

void CS::s0906ab6c(int v)
{
    if (sub<int, 124, 16>().m_v != 2 || sub<int, 64, 44>().m_v != v) {
        sub<int, 64, 44>().m_v = v;
        n0906a740(0xc0000000);
    }
}

void CS::s0906e9ec(const T0906e840 & v)
{
    if (at<int>(504) != 2 || !obj0906e840(304).eq(v)) {
        obj0906e840(304).assign(v);
        n0906e90c(0xc0000001);
    }
}

