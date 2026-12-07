/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct Msg087925b0 {
    char m_pad[28];
    unsigned m_id;
};

class Cls087925b0 {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int active();

    void f(Msg087925b0 *m) __asm__("FUN_087925b0");
    void h0() __asm__("FUN_08791c18");
    void h1() __asm__("FUN_08790c54");
    void h2() __asm__("FUN_08791580");
    void h4() __asm__("FUN_08792430");
    void h5() __asm__("FUN_08791e28");
    void h6() __asm__("FUN_08790a58");
    void h7() __asm__("FUN_087910e0");
    void h8() __asm__("FUN_08790adc");
    void h10() __asm__("FUN_08790d50");
    void h11() __asm__("FUN_087909d4");
    void h13() __asm__("FUN_08790b70");
};

void Cls087925b0::f(Msg087925b0 *m)
{
    if (!active())
        return;
    switch (m->m_id) {
    case 0xc000000b:
        h11();
        break;
    case 0xc000000a:
        h10();
        break;
    case 0xc0000005:
        h5();
        break;
    case 0xc0000000:
        h0();
        break;
    case 0xc0000004:
        h4();
        break;
    case 0xc0000002:
        h2();
        break;
    case 0xc0000007:
        h7();
        break;
    case 0xc0000006:
        h6();
        break;
    case 0xc0000008:
        h8();
        break;
    case 0xc000000d:
        h13();
        break;
    case 0x80000001:
        h1();
        break;
    }
}
