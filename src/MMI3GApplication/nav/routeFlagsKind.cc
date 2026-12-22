/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
struct CRouteFlags {
    int m_0;
    unsigned m_flags;
    unsigned m_options;
};

enum {
    FLAG_1 = 1,
    FLAG_2 = 2,
    FLAG_4 = 4,
    FLAG_8 = 8,
    FLAG_DYNAMIC = 16
};

enum { OPTION_80000 = 0x80000 };

int routeFlagsKind(const CRouteFlags *flags) __asm__("FUN_0833d4c0");

int routeFlagsKind(const CRouteFlags *flags)
{
    int kind = 0;
    if (int isSet = flags->m_flags & FLAG_DYNAMIC) {
        if (int isSet = flags->m_flags & FLAG_1)
            kind = 3;
        if (int isSet = flags->m_flags & FLAG_2)
            kind = 4;
        if (int isSet = flags->m_flags & FLAG_4)
            kind = 6;
        if (int isSet = flags->m_options & OPTION_80000)
            kind = 9;
    } else {
        if (int isSet = flags->m_flags & FLAG_1)
            kind = 1;
        if (int isSet = flags->m_flags & FLAG_2)
            kind = 2;
        if (int isSet = flags->m_flags & FLAG_4)
            kind = 5;
        if (int isSet = flags->m_flags & FLAG_8)
            kind = 7;
        if (int isSet = flags->m_options & OPTION_80000)
            kind = 8;
    }
    return kind;
}
