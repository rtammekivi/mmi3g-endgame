/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGcfApiBase.h"

struct CGcfPendingPair {
    CGcfPendingPair &operator=(const CGcfPendingPair &other) __asm__("FUN_08f730ec");

    int key;
    CGcfPending value;
};

CGcfPendingPair &CGcfPendingPair::operator=(const CGcfPendingPair &other)
{
    if (this != &other) {
        key = other.key;
        value = other.value;
    }
    return *this;
}
