/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
struct Lists087ae6ac {
    char m_pad0[0xc0];
    long long m_msid;
    char m_padc8[0x138 - 0xc8];
    int m_state;
};

struct Cls087ae6ac {
    long long msid() __asm__("FUN_087ae6ac");

    char m_pad0[52];
    Lists087ae6ac *m_lists;
};

long long Cls087ae6ac::msid()
{
    Lists087ae6ac *p = m_lists;
    const long long &r = p->m_msid;
    if (p->m_state == 2)
        return r;
    return 0;
}

int isValid087d190e(const long long &v) __asm__("FUN_087d190e");

int isValid087d190e(const long long &v)
{
    return v != -1LL;
}
