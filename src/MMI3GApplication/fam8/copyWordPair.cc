/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct SWordPair {
    int first;
    int second;
};

void copyWordPair(SWordPair *to, const SWordPair *from) __asm__("FUN_0856026a");
void copyWordPairBackwards(SWordPair *to, const SWordPair *from) __asm__("FUN_08560a5e");

void copyWordPair(SWordPair *to, const SWordPair *from)
{
    to->first = from->first;
    to->second = from->second;
}

void copyWordPairBackwards(SWordPair *to, const SWordPair *from)
{
    to->second = from->second;
    to->first = from->first;
}
