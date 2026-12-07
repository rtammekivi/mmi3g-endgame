/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 */
#include "CHBString.h"
struct N0892e6ac {
    CHBString name(const int &v) __asm__("FUN_0892e6ac");
};
extern const char s0892e6ac_0[] __asm__("s_096d6198");
extern const char s0892e6ac_1[] __asm__("s_096d61a0");
extern const char s0892e6ac_2[] __asm__("s_096d61a8");
extern const char s0892e6ac_3[] __asm__("s_096d61b0");
extern const char s0892e6ac_d[] __asm__("s_096d61bc");
CHBString N0892e6ac::name(const int &v)
{
    switch (v) {
    case 0: return CHBString(s0892e6ac_0);
    case 1: return CHBString(s0892e6ac_1);
    case 2: return CHBString(s0892e6ac_2);
    case 3: return CHBString(s0892e6ac_3);
    default: return CHBString(s0892e6ac_d);
    }
}

struct N0892efe8 {
    CHBString name(const int &v) __asm__("FUN_0892efe8");
};
extern const char s0892efe8_0[] __asm__("s_096d6498");
extern const char s0892efe8_1[] __asm__("s_096d64a0");
extern const char s0892efe8_2[] __asm__("s_096d64a4");
extern const char s0892efe8_3[] __asm__("s_096d64ac");
extern const char s0892efe8_4[] __asm__("s_096d64b0");
CHBString N0892efe8::name(const int &v)
{
    switch (v) {
    case 0: return CHBString(s0892efe8_0);
    case 1: return CHBString(s0892efe8_1);
    case 2: return CHBString(s0892efe8_2);
    case 3: return CHBString(s0892efe8_3);
    case 4: return CHBString(s0892efe8_4);
    default: return CHBString(s0892e6ac_d);
    }
}

struct N089020a8 {
    CHBString name(int v) __asm__("FUN_089020a8");
};
extern const char s089020a8_0[] __asm__("s_096bc6bc");
extern const char s089020a8_1[] __asm__("s_096bc6c4");
extern const char s089020a8_2[] __asm__("s_096bc6cc");
extern const char s089020a8_d[] __asm__("s_096bc6d4");
CHBString N089020a8::name(int v)
{
    switch (v) {
    case 0: return CHBString(s089020a8_0);
    case 1: return CHBString(s089020a8_1);
    case 2: return CHBString(s089020a8_2);
    default: return CHBString(s089020a8_d);
    }
}
