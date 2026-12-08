/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CS {
public:
    void s089c2aa8(int v) __asm__("FUN_089c2aa8");
    void n089c28f4(unsigned id) __asm__("FUN_089c28f4");
private:
    template <class T> T &at(int off) { return *(T *)((char *)this + off); }
    template <class T, int B, int D> struct F { char m_pad[D]; T m_v; };
    template <class T, int B, int D> F<T, B, D> &sub() { return *(F<T, B, D> *)((char *)this + B); }
};

void CS::s089c2aa8(int v)
{
    if (at<int>(212) != 2 || sub<int, 124, 4>().m_v != v) {
        sub<int, 124, 4>().m_v = v;
        n089c28f4(0xc0000001);
    }
}

