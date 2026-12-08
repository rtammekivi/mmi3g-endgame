/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

typedef unsigned char uchar;
typedef unsigned short ushort;

struct CTunerSub {
    int m_pad[9];
    int m_a;
    int m_b;
};

struct TA { bool eq(const TA &) __asm__("FUN_0806d7e8"); int assign(const TA &) __asm__("FUN_080641d0"); char m_raw[0x80]; };
struct TB { bool eq(const TB &) __asm__("FUN_0844606c"); int assign(const TB &) __asm__("FUN_08446024"); char m_raw[0x14]; };
struct TC { bool eq(const TC &) __asm__("FUN_08445eac"); int assign(const TC &) __asm__("FUN_08445dd0"); char m_raw[0x50]; };
struct TD { bool eq(const TD &) __asm__("FUN_08f6ce8c"); int assign(const TD &) __asm__("FUN_08f6cbc8"); char m_raw[8]; };
struct TE { bool eq(const TE &) __asm__("FUN_08f6ccd0"); int assign(const TE &) __asm__("FUN_08f6cf30"); char m_raw[0x30]; };

class CGAMFMTunerStub {
public:
    void set4(int v) __asm__("FUN_084475e8");
    void set1(const int &v) __asm__("FUN_08447694");
    void set2(const int &v) __asm__("FUN_08447654");
    void set5(uchar v) __asm__("FUN_08447570");
    void set14(uchar v) __asm__("FUN_084475ac");
    void set9(const int &v) __asm__("FUN_08447410");
    void set20(ushort v) __asm__("FUN_084473d4");
    void set12(const int &v) __asm__("FUN_08447334");
    void set16(ushort v) __asm__("FUN_08447234");
    void set17(const int &v) __asm__("FUN_084471f4");
    void set18(const int &v) __asm__("FUN_08447154");
    void set6(const TA &v) __asm__("FUN_08447510");
    void set8(const TB &v) __asm__("FUN_08447450");
    void set10(const TC &v) __asm__("FUN_08447374");
    void set13(const TD &v) __asm__("FUN_084472d4");
    void set11(const TE &v) __asm__("FUN_08447194");
    void notify(unsigned code) __asm__("FUN_08446a6c");

private:
    char m_p0[0x7c];
    CTunerSub m_sub;
    char m_pad1[0xe4 - 0xa8];
    int m_e4;
    uchar m_e8;
    uchar m_e9;
    char m_pad2[2];
    TA m_ec;
    TB m_16c;
    int m_180;
    ushort m_184;
    char m_pad4[2];
    TC m_188;
    int m_1d8;
    TD m_1dc;
    char m_pad5[8];
    ushort m_1ec;
    char m_pad6[2];
    int m_1f0;
    TE m_1f4;
    int m_224;
    int m_st[32];
};

void CGAMFMTunerStub::set4(int v)
{
    if (m_st[4] != 2 || m_e4 != v) {
        m_e4 = v;
        notify(0xc0000000 + 4);
    }
}

void CGAMFMTunerStub::set1(const int &v)
{
    if (m_st[1] != 2 || m_sub.m_a != v) {
        m_sub.m_a = v;
        notify(0xc0000000 + 1);
    }
}

void CGAMFMTunerStub::set2(const int &v)
{
    if (m_st[2] != 2 || m_sub.m_b != v) {
        m_sub.m_b = v;
        notify(0xc0000000 + 2);
    }
}

void CGAMFMTunerStub::set5(uchar v)
{
    if (m_st[6] != 2 || m_e9 != v) {
        m_e9 = v;
        notify(0xc0000000 + 5);
    }
}

void CGAMFMTunerStub::set14(uchar v)
{
    if (m_st[5] != 2 || m_e8 != v) {
        m_e8 = v;
        notify(0xc0000000 + 14);
    }
}

void CGAMFMTunerStub::set9(const int &v)
{
    if (m_st[11] != 2 || m_180 != v) {
        m_180 = v;
        notify(0xc0000000 + 9);
    }
}

void CGAMFMTunerStub::set20(ushort v)
{
    if (m_st[12] != 2 || m_184 != v) {
        m_184 = v;
        notify(0xc0000000 + 20);
    }
}

void CGAMFMTunerStub::set12(const int &v)
{
    if (m_st[14] != 2 || m_1d8 != v) {
        m_1d8 = v;
        notify(0xc0000000 + 12);
    }
}

void CGAMFMTunerStub::set16(ushort v)
{
    if (m_st[17] != 2 || m_1ec != v) {
        m_1ec = v;
        notify(0xc0000000 + 16);
    }
}

void CGAMFMTunerStub::set17(const int &v)
{
    if (m_st[18] != 2 || m_1f0 != v) {
        m_1f0 = v;
        notify(0xc0000000 + 17);
    }
}

void CGAMFMTunerStub::set18(const int &v)
{
    if (m_st[20] != 2 || m_224 != v) {
        m_224 = v;
        notify(0xc0000000 + 18);
    }
}

void CGAMFMTunerStub::set6(const TA &v)
{
    if (m_st[7] != 2 || !m_ec.eq(v)) {
        m_ec.assign(v);
        notify(0xc0000000 + 6);
    }
}

void CGAMFMTunerStub::set8(const TB &v)
{
    if (m_st[10] != 2 || !m_16c.eq(v)) {
        m_16c.assign(v);
        notify(0xc0000000 + 8);
    }
}

void CGAMFMTunerStub::set10(const TC &v)
{
    if (m_st[13] != 2 || !m_188.eq(v)) {
        m_188.assign(v);
        notify(0xc0000000 + 10);
    }
}

void CGAMFMTunerStub::set13(const TD &v)
{
    if (m_st[15] != 2 || !m_1dc.eq(v)) {
        m_1dc.assign(v);
        notify(0xc0000000 + 13);
    }
}

void CGAMFMTunerStub::set11(const TE &v)
{
    if (m_st[19] != 2 || !m_1f4.eq(v)) {
        m_1f4.assign(v);
        notify(0xc0000000 + 11);
    }
}
