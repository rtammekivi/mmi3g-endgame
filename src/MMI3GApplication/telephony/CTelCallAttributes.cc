/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

struct CTelIntList {
    int operator==(const CTelIntList &other) const __asm__("FUN_0860e960");
    CTelIntList &operator=(const CTelIntList &other) __asm__("FUN_0832d5f8");
    int m_0[4];
};

struct CTelCallStateList {
    int operator==(const CTelCallStateList &other) const __asm__("FUN_08f7c560");
    CTelCallStateList &operator=(const CTelCallStateList &other) __asm__("FUN_084ab958");
    int m_0[4];
};

struct CTelCallTypeList {
    int operator==(const CTelCallTypeList &other) const __asm__("FUN_08f7c5e0");
    CTelCallTypeList &operator=(const CTelCallTypeList &other) __asm__("FUN_084aba34");
    int m_0[4];
};

struct CTelStringList {
    int operator==(const CTelStringList &other) const __asm__("FUN_081d7d04");
    CTelStringList &operator=(const CTelStringList &other) __asm__("FUN_080b1208");
    int m_0[4];
};

struct CTelMultipartyList {
    int operator==(const CTelMultipartyList &other) const __asm__("FUN_08f7c660");
    CTelMultipartyList &operator=(const CTelMultipartyList &other) __asm__("FUN_084abb10");
    int m_0[4];
};

struct CTelHoldList {
    int operator==(const CTelHoldList &other) const __asm__("FUN_08f7c6e0");
    CTelHoldList &operator=(const CTelHoldList &other) __asm__("FUN_084abbec");
    int m_0[4];
};

struct CTelReleaseList {
    int operator==(const CTelReleaseList &other) const __asm__("FUN_08f7c760");
    CTelReleaseList &operator=(const CTelReleaseList &other) __asm__("FUN_084abcc8");
    int m_0[4];
};

struct CTelCallAttributes {
    int operator==(const CTelCallAttributes &other) const __asm__("FUN_08f7c78c");
    CTelCallAttributes &operator=(const CTelCallAttributes &other) __asm__("FUN_08f7cb00");

    CTelIntList ids;
    CTelCallStateList states;
    CTelCallTypeList types;
    CTelStringList numbers;
    CTelIntList numberTypes;
    CTelStringList names;
    CTelIntList durations;
    CTelMultipartyList multiparty;
    CTelHoldList holds;
    CTelReleaseList releaseCauses;
};

int CTelCallAttributes::operator==(const CTelCallAttributes &other) const
{
    int same = 1;
    if (this != &other) {
        same = ids == other.ids;
        if (same)
            same = states == other.states;
        if (same)
            same = types == other.types;
        if (same)
            same = numbers == other.numbers;
        if (same)
            same = numberTypes == other.numberTypes;
        if (same)
            same = names == other.names;
        if (same)
            same = durations == other.durations;
        if (same)
            same = multiparty == other.multiparty;
        if (same)
            same = holds == other.holds;
        if (same)
            same = releaseCauses == other.releaseCauses;
    }
    return same;
}

CTelCallAttributes &CTelCallAttributes::operator=(const CTelCallAttributes &other)
{
    if (&other != this) {
        ids = other.ids;
        states = other.states;
        types = other.types;
        numbers = other.numbers;
        numberTypes = other.numberTypes;
        names = other.names;
        durations = other.durations;
        multiparty = other.multiparty;
        holds = other.holds;
        releaseCauses = other.releaseCauses;
    }
    return *this;
}
