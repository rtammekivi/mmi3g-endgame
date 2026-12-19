/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:         _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const int parent083168bc[] __asm__("d_09487944");

struct C083168bc {
    bool isInState(int state) const __asm__("FUN_083168bc");
    char m_0[56];
    int m_state;
};

bool C083168bc::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 11; s = parent083168bc[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent0834ca40[] __asm__("d_09490c1c");

struct C0834ca40 {
    bool isInState(int state) const __asm__("FUN_0834ca40");
    char m_0[44];
    int m_state;
};

bool C0834ca40::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 5; s = parent0834ca40[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent083bd8d0[] __asm__("d_094f1668");

struct C083bd8d0 {
    bool isInState(int state) const __asm__("FUN_083bd8d0");
    char m_0[32];
    int m_state;
};

bool C083bd8d0::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 5; s = parent083bd8d0[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent083cb64c[] __asm__("d_094f662c");

struct C083cb64c {
    bool isInState(int state) const __asm__("FUN_083cb64c");
    char m_0[52];
    int m_state;
};

bool C083cb64c::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 10; s = parent083cb64c[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent085a33cc[] __asm__("d_09578dd4");

struct C085a33cc {
    bool isInState(int state) const __asm__("FUN_085a33cc");
    char m_0[40];
    int m_state;
};

bool C085a33cc::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 7; s = parent085a33cc[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent085a8a84[] __asm__("d_09579f38");

struct C085a8a84 {
    bool isInState(int state) const __asm__("FUN_085a8a84");
    char m_0[44];
    int m_state;
};

bool C085a8a84::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 8; s = parent085a8a84[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent085a9788[] __asm__("d_0957a2bc");

struct C085a9788 {
    bool isInState(int state) const __asm__("FUN_085a9788");
    char m_0[40];
    int m_state;
};

bool C085a9788::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 7; s = parent085a9788[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent085aa554[] __asm__("d_0957a7d8");

struct C085aa554 {
    bool isInState(int state) const __asm__("FUN_085aa554");
    char m_0[56];
    int m_state;
};

bool C085aa554::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 11; s = parent085aa554[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent085a4078[] __asm__("d_09579ac8");

struct C085a4078 {
    bool isInState(int state) const __asm__("FUN_085a4078");
    char m_0[228];
    int m_state;
};

bool C085a4078::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 54; s = parent085a4078[s]) {
        if (state == s)
            r = true;
    }
    return r;
}
