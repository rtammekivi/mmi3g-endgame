/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Mx {
    void apply() __asm__("FUN_08356988");
};

class CAMDevCtrlFlags {
public:
    void f(const unsigned char &fl) __asm__("FUN_083643bc");

private:
    char m_0[0x27c];
    char *m_mixer;
};

void CAMDevCtrlFlags::f(const unsigned char &fl)
{
    if (fl & 1)
        ((Mx *)(m_mixer + 0x78c))->apply();
    if ((fl >> 1) & 1)
        ((Mx *)(m_mixer + 0x764))->apply();
}
