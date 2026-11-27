/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct PCtrlEnum {
    int value;
    const char *name;
};

int PCtrlEnum_FromString(const char *s, int *value, const struct PCtrlEnum *t) __asm__("FUN_081494ec");
int PCtrlEnum_ToString(int value, const char **s, const struct PCtrlEnum *t) __asm__("FUN_0814954c");
int PCtrlEnum_ToString(int value, const char **s, const struct PCtrlEnum *t) __asm__("FUN_0814954c");
int PCtrl_GetPhoneResultID(const char *s, int *value) __asm__("FUN_08149588");
int PCtrl_BssHfpError_fromStr(const char *s, int *value) __asm__("FUN_081495a4");
int PCtrl_BssError_fromStr(const char *s, int *value) __asm__("FUN_081495c0");
int PCtrl_BssSapResult_fromStr(const char *s, int *value) __asm__("FUN_081495dc");
int PCtrl_GetPhoneTypeID(const char *s, int *value) __asm__("FUN_081495f8");
int PCtrl_GetPhoneTypeString(int value, const char **s) __asm__("FUN_08149614");
int PCtrl_GetPhoneDispositionID(const char *s, int *value) __asm__("FUN_08149630");
int PCtrl_GetPhoneDispositionString(int value, const char **s) __asm__("FUN_0814964c");
int PCtrl_GetServiceTypeID(const char *s, int *value) __asm__("FUN_08149668");
int PCtrl_GetServiceTypeString(int value, const char **s) __asm__("FUN_08149684");
int PCtrlBssGapError_fromStr(const char *s, int *value) __asm__("FUN_081496a0");
int PCtrlBssGapError_toStr(int value, const char **s) __asm__("FUN_081496bc");
int HandsFree_FromString(const char *s, int *value) __asm__("FUN_081496d8");
int LineState_FromString(const char *s, int *value) __asm__("FUN_081496f4");
int LineStateCause_FromString(const char *s, int *value) __asm__("FUN_08149710");
int BssDisconnectReason_FromString(const char *s, int *value) __asm__("FUN_0814972c");
int BssDisconnectReason_ToString(int value, const char **s) __asm__("FUN_08149748");
int DmlMgrResult_FromString(const char *s, int *value) __asm__("FUN_08149764");
int NetAccessResult_FromString(const char *s, int *value) __asm__("FUN_08149780");
int ModemType_FromString(const char *s, int *value) __asm__("FUN_0814979c");
int ModemType_ToString(int value, const char **s) __asm__("FUN_081497b8");
int ModemDispos_FromString(const char *s, int *value) __asm__("FUN_081497d4");
int ModemDispos_ToString(int value, const char **s) __asm__("FUN_081497f0");
int BssDunResult_FromString(const char *s, int *value) __asm__("FUN_0814980c");
int ModemResult_FromString(const char *s, int *value) __asm__("FUN_08149828");
int SimServiceResult_FromString(const char *s, int *value) __asm__("FUN_08149844");
int SimServiceReason_FromString(const char *s, int *value) __asm__("FUN_08149860");
int DunResult_FromString(const char *s, int *value) __asm__("FUN_0814987c");
int PhonePower_FromString(const char *s, int *value) __asm__("FUN_08149898");
int NadPower_FromString(const char *s, int *value) __asm__("FUN_081498b4");
int SimState_FromString(const char *s, int *value) __asm__("FUN_081498d0");
int PhoneCtrlResult_ToString(int value, const char **s) __asm__("FUN_081498ec");

extern const struct PCtrlEnum enum_08342b90[] __asm__("d_083428ee+674");
extern const struct PCtrlEnum enum_08342b78[] __asm__("d_083428ee+650");
extern const struct PCtrlEnum enum_08342b60[] __asm__("d_083428ee+626");
extern const struct PCtrlEnum enum_08342b30[] __asm__("d_083428ee+578");
extern const struct PCtrlEnum enum_08342af0[] __asm__("d_083428ee+514");
extern const struct PCtrlEnum enum_08342ab8[] __asm__("d_083428ee+458");
extern const struct PCtrlEnum enum_08342aa0[] __asm__("d_083428ee+434");
extern const struct PCtrlEnum enum_08342a88[] __asm__("d_083428ee+410");
extern const struct PCtrlEnum enum_08342a68[] __asm__("d_083428ee+378");
extern const struct PCtrlEnum enum_08342a28[] __asm__("d_083428ee+314");
extern const struct PCtrlEnum enum_083429f0[] __asm__("d_083428ee+258");
extern const struct PCtrlEnum enum_083429d8[] __asm__("d_083428ee+234");
extern const struct PCtrlEnum enum_08342998[] __asm__("d_083428ee+170");
extern const struct PCtrlEnum enum_08342980[] __asm__("d_083428ee+146");
extern const struct PCtrlEnum enum_08342950[] __asm__("d_083428ee+98");
extern const struct PCtrlEnum enum_08342920[] __asm__("d_083428ee+50");
extern const struct PCtrlEnum enum_083428f0[] __asm__("d_083428ee+2");
extern const struct PCtrlEnum enum_08342cf8[] __asm__("d_083428ee+1034");
extern const struct PCtrlEnum enum_08342cc0[] __asm__("d_083428ee+978");
extern const struct PCtrlEnum enum_08342c98[] __asm__("d_083428ee+938");
extern const struct PCtrlEnum enum_08342c60[] __asm__("d_083428ee+882");
extern const struct PCtrlEnum enum_08342c38[] __asm__("d_083428ee+842");
extern const struct PCtrlEnum enum_08342c20[] __asm__("d_083428ee+818");
extern const struct PCtrlEnum enum_08342be0[] __asm__("d_083428ee+754");
extern const struct PCtrlEnum enum_08342ba8[] __asm__("d_083428ee+698");

int PCtrl_GetPhoneResultID(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342cf8);
}

int PCtrl_BssHfpError_fromStr(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342cc0);
}

int PCtrl_BssError_fromStr(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342c98);
}

int PCtrl_BssSapResult_fromStr(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342c60);
}

int PCtrl_GetPhoneTypeID(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342c38);
}

int PCtrl_GetPhoneTypeString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342c38);
}

int PCtrl_GetPhoneDispositionID(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342c20);
}

int PCtrl_GetPhoneDispositionString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342c20);
}

int PCtrl_GetServiceTypeID(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342be0);
}

int PCtrl_GetServiceTypeString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342be0);
}

int PCtrlBssGapError_fromStr(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342ba8);
}

int PCtrlBssGapError_toStr(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342ba8);
}

int HandsFree_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342b90);
}

int LineState_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342b78);
}

int LineStateCause_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342b60);
}

int BssDisconnectReason_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342b30);
}

int BssDisconnectReason_ToString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342b30);
}

int DmlMgrResult_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342af0);
}

int NetAccessResult_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342ab8);
}

int ModemType_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342aa0);
}

int ModemType_ToString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342aa0);
}

int ModemDispos_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342a88);
}

int ModemDispos_ToString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_08342a88);
}

int BssDunResult_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342a68);
}

int ModemResult_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342a28);
}

int SimServiceResult_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_083429f0);
}

int SimServiceReason_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_083429d8);
}

int DunResult_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342998);
}

int PhonePower_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342980);
}

int NadPower_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342950);
}

int SimState_FromString(const char *s, int *value)
{
    return PCtrlEnum_FromString(s, value, enum_08342920);
}

int PhoneCtrlResult_ToString(int value, const char **s)
{
    return PCtrlEnum_ToString(value, s, enum_083428f0);
}
