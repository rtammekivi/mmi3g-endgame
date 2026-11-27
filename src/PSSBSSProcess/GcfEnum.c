/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */
struct GcfEnum {
    int value;
    const char *name;
};

int GcfEnum_FromString(const char *s, int *value, const struct GcfEnum *t) __asm__("FUN_08102a88");
int GcfEnum_ToString(int value, const char **s, const struct GcfEnum *t) __asm__("FUN_08102ae8");
int RemoteCtrlResult_FromString(const char *s, int *value) __asm__("FUN_08102b24");
int HspGwResult_FromString(const char *s, int *value) __asm__("FUN_08102b40");
int HfpGwError_FromString(const char *s, int *value) __asm__("FUN_08102b5c");
int SppcrdError_FromString(const char *s, int *value) __asm__("FUN_08102b78");
int BthsError_FromString(const char *s, int *value) __asm__("FUN_08102b94");
int RcDispos_FromString(const char *s, int *value) __asm__("FUN_08102bb0");
int RcDispos_ToString(int value, const char **s) __asm__("FUN_08102bcc");
int Profile_FromString(const char *s, int *value) __asm__("FUN_08102be8");
int Profile_ToString(int value, const char **s) __asm__("FUN_08102c04");
int GapError_FromString(const char *s, int *value) __asm__("FUN_08102c20");
int GapError_ToString(int value, const char **s) __asm__("FUN_08102c3c");
int DisconnectReason_FromString(const char *s, int *value) __asm__("FUN_08102c58");
int DisconnectReason_ToString(int value, const char **s) __asm__("FUN_08102c74");
int DmlMgrResult_FromString(const char *s, int *value) __asm__("FUN_08102c90");

extern const struct GcfEnum enum_082f1004[] __asm__("d_082f1004");
extern const struct GcfEnum enum_082f0fe4[] __asm__("d_082f0fe4");
extern const struct GcfEnum enum_082f0fbc[] __asm__("d_082f0fbc");
extern const struct GcfEnum enum_082f0f94[] __asm__("d_082f0f94");
extern const struct GcfEnum enum_082f0f6c[] __asm__("d_082f0f6c");
extern const struct GcfEnum enum_082f0f54[] __asm__("d_082f0f54");
extern const struct GcfEnum enum_082f0f1c[] __asm__("d_082f0f1c");
extern const struct GcfEnum enum_082f0ef4[] __asm__("d_082f0ef4");
extern const struct GcfEnum enum_082f0ecc[] __asm__("d_082f0ecc");
extern const struct GcfEnum enum_082f0e8c[] __asm__("d_082f0e8c");

int RemoteCtrlResult_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f1004);
}

int HspGwResult_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0fe4);
}

int HfpGwError_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0fbc);
}

int SppcrdError_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0f94);
}

int BthsError_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0f6c);
}

int RcDispos_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0f54);
}

int RcDispos_ToString(int value, const char **s)
{
    return GcfEnum_ToString(value, s, enum_082f0f54);
}

int Profile_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0f1c);
}

int Profile_ToString(int value, const char **s)
{
    return GcfEnum_ToString(value, s, enum_082f0f1c);
}

int GapError_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0ef4);
}

int GapError_ToString(int value, const char **s)
{
    return GcfEnum_ToString(value, s, enum_082f0ef4);
}

int DisconnectReason_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0ecc);
}

int DisconnectReason_ToString(int value, const char **s)
{
    return GcfEnum_ToString(value, s, enum_082f0ecc);
}

int DmlMgrResult_FromString(const char *s, int *value)
{
    return GcfEnum_FromString(s, value, enum_082f0e8c);
}
