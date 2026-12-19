/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZNK7CHBListIiEixEi=0x080d3950 _ZNK7CHBListI8SIntPairEixEi=0x0887dcbc */
#include "CHBString.h"
#include "CHBList.h"

extern const char sJoinSeparator[] __asm__("s_096813ec");
extern const char sJoinIntFormat[] __asm__("s_096813f0");
extern const char sJoinPairFormat[] __asm__("s_09681444");

struct SIntPair {
    int a;
    int b;
};

void joinInts(const CHBList<int> &list, CHBString &out) __asm__("FUN_0887da50");
void joinStrings(const CHBList<CHBString> &list, CHBString &out) __asm__("FUN_0887de30");
void joinPairs(const CHBList<SIntPair> &list, CHBString &out) __asm__("FUN_0887dcf4");
void joinStrings(const CHBList<CHBString> &list, CHBString &out)
{
    for (int i = 0; i < list.count(); i++) {
        if (i)
            out.append(sJoinSeparator);
        out += list[i];
    }
}

void joinInts(const CHBList<int> &list, CHBString &out)
{
    for (int i = 0; i < list.count(); i++) {
        if (i)
            out.append(sJoinSeparator);
        int v = list[i];
        out.format(sJoinIntFormat, out.c_str(), v);
    }
}

void joinPairs(const CHBList<SIntPair> &list, CHBString &out)
{
    for (int i = 0; i < list.count(); i++) {
        if (i)
            out.append(sJoinSeparator);
        const char *prev = out.c_str();
        SIntPair p = list[i];
        out.format(sJoinPairFormat, prev, p);
    }
}
