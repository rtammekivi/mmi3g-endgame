/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const int parent080e58e0[] __asm__("d_093e5a40");

struct C080e58e0 {
    bool isInState(int state) const __asm__("FUN_080e58e0");
    char m_0[72];
    int m_state;
};

bool C080e58e0::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 12; s = parent080e58e0[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent0834da80[] __asm__("d_094914cc");

struct C0834da80 {
    bool isInState(int state) const __asm__("FUN_0834da80");
    char m_0[72];
    int m_state;
};

bool C0834da80::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 8; s = parent0834da80[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent083d49ec[] __asm__("d_094f92a8");

struct C083d49ec {
    bool isInState(int state) const __asm__("FUN_083d49ec");
    char m_0[64];
    int m_state;
};

bool C083d49ec::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 10; s = parent083d49ec[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent085a1dd0[] __asm__("d_09578948");

struct C085a1dd0 {
    bool isInState(int state) const __asm__("FUN_085a1dd0");
    char m_0[96];
    int m_state;
};

bool C085a1dd0::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 14; s = parent085a1dd0[s]) {
        if (state == s)
            r = true;
    }
    return r;
}

extern const int parent088ebce0[] __asm__("d_096b0f70");

struct C088ebce0 {
    bool isInState(int state) const __asm__("FUN_088ebce0");
    char m_0[172];
    int m_state;
};

bool C088ebce0::isInState(int state) const
{
    bool r = state == 0;
    for (int s = m_state; !r && s != 33; s = parent088ebce0[s]) {
        if (state == s)
            r = true;
    }
    return r;
}
