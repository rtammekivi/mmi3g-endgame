/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"
#include "CHBString.h"

struct UdKey {
    int m_p;
};
void udKeyAssign(UdKey *k, const void *s) __asm__("FUN_08078b38");

UdKey udKeyOf(const void *s) __asm__("FUN_087f2e80");
UdKey udKeyOf(const void *s)
{
    UdKey k;
    k.m_p = 0;
    udKeyAssign(&k, s);
    return k;
}

int hashOf(const char *const *s) __asm__("FUN_087f2994");
int hashOf(const char *const *s)
{
    const char *p = *s + 17;
    int h = 5381;
    while (*p) {
        h = (h << 5) + h ^ *p;
        p++;
    }
    return h;
}

class CUdMap {
public:
    const CHBString &get(const CHBString &key) const __asm__("FUN_087f32c8");
};

extern const char msgGetUserDataValue[] __asm__("s_09638180");

class UserDataFile {
public:
    const CHBString &getUserDataValue(const CHBString &key) const __asm__("FUN_087f3308");
    void *m_vptr;
    CHBString m_4;
    CHBString m_8;
    CUdMap m_map;
};

const CHBString &UserDataFile::getUserDataValue(const CHBString &key) const
{
    CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
    if (trace.isEnabled(64))
        trace.debug(msgGetUserDataValue, key.c_str());
    return m_map.get(key);
}

void udMapDtor(char *p) __asm__("FUN_087f2c48");
void udStrDtor(char *p) __asm__("FUN_08077774");
extern const char msgUdfDtor[] __asm__("s_09637f54");

void udfDestroy(char *self) __asm__("FUN_087f2d08");
void udfDestroy(char *self)
{
    *(int *)self = 0x09637e84;
    {
        CHBTrace trace((const CHBTraceInfo *)0x09cfb33c);
        trace.info(msgUdfDtor);
    }
    udStrDtor(self + 64);
    udStrDtor(self + 60);
    udMapDtor(self + 12);
    udStrDtor(self + 8);
    udStrDtor(self + 4);
}
