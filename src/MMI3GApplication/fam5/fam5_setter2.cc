/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CS {
public:
    void s0872b244(int v) __asm__("FUN_0872b244");
    void s0872b2bc(int v) __asm__("FUN_0872b2bc");
    void s0872b2f8(int v) __asm__("FUN_0872b2f8");
    void s0872b334(int v) __asm__("FUN_0872b334");
    void n0872ac94(unsigned id) __asm__("FUN_0872ac94");
private:
    template <class T> T &at(int off) { return *(T *)((char *)this + off); }
    template <class T, int B, int D> struct F { char m_pad[D]; T m_v; };
    template <class T, int B, int D> F<T, B, D> &sub() { return *(F<T, B, D> *)((char *)this + B); }
};

void CS::s0872b244(int v)
{
    if (at<int>(296) != 2 || sub<int, 124, 56>().m_v != v) {
        sub<int, 124, 56>().m_v = v;
        n0872ac94(0xc0000008);
    }
}

void CS::s0872b2bc(int v)
{
    if (at<int>(288) != 2 || sub<int, 124, 48>().m_v != v) {
        sub<int, 124, 48>().m_v = v;
        n0872ac94(0xc0000006);
    }
}

void CS::s0872b2f8(int v)
{
    if (at<int>(284) != 2 || sub<int, 124, 44>().m_v != v) {
        sub<int, 124, 44>().m_v = v;
        n0872ac94(0xc0000004);
    }
}

void CS::s0872b334(int v)
{
    if (at<int>(280) != 2 || sub<int, 124, 40>().m_v != v) {
        sub<int, 124, 40>().m_v = v;
        n0872ac94(0xc0000003);
    }
}

