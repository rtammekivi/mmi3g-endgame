/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

extern const int parent08354dd4[] __asm__("d_09491ff4");

struct C08354dd4 {
    bool isInState(int state) const __asm__("FUN_08354dd4");
    char m_0[24];
    int m_state;
};

bool C08354dd4::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 3; s = parent08354dd4[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent08356380[] __asm__("d_094922d0");

struct C08356380 {
    bool isInState(int state) const __asm__("FUN_08356380");
    char m_0[32];
    int m_state;
};

bool C08356380::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 5; s = parent08356380[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent08357098[] __asm__("d_09492594");

struct C08357098 {
    bool isInState(int state) const __asm__("FUN_08357098");
    char m_0[24];
    int m_state;
};

bool C08357098::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 3; s = parent08357098[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent0835801c[] __asm__("d_0949293c");

struct C0835801c {
    bool isInState(int state) const __asm__("FUN_0835801c");
    char m_0[48];
    int m_state;
};

bool C0835801c::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 9; s = parent0835801c[s]) {
        if (state == s)
            r = true;
    }
    return r;
}
