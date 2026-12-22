/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znaj=0x0807e760 _ZdaPv=0x0807e79c */
#include "CHBString.h"

struct sqlite3_context;
struct Mem;
typedef void (*Destructor)(void *);

extern "C" const char *sqlite3_value_text(Mem *value) __asm__("FUN_0804945c");
extern "C" long long sqlite3_value_int64(Mem *value) __asm__("FUN_0804afb4");
extern "C" void sqlite3_result_text(sqlite3_context *context, const char *text, int size, Destructor destructor)
    __asm__("FUN_0804b510");

void lastStep(sqlite3_context *context, int count, Mem **values) __asm__("FUN_085cadb8");
void lastFinal(sqlite3_context *context) __asm__("FUN_085caf7c");

extern CHBString lastText __asm__("d_09ce16b8");
extern long long lastKeyCount __asm__("d_09a37c48");
extern long long *lastKeys __asm__("d_09a37c50");
extern const char sNoText[] __asm__("s_0958a980");

void lastStep(sqlite3_context *, int count, Mem **values)
{
    int index;
    int equal = 1;
    int first = 0;
    int i;
    if (count <= 2)
        return;
    if (!lastKeys) {
        int keys = (count - 1) / 2;
        lastKeys = new long long[keys];
        lastKeyCount = keys;
        first = 1;
        for (i = 0; i < lastKeyCount; i++)
            lastKeys[i] = 0;
    }
    CHBString text(sqlite3_value_text(values[0]));
    index = -1;
    for (i = 0; equal && i < lastKeyCount; i++) {
        index += 2;
        long long key = sqlite3_value_int64(values[index]);
        long long direction = sqlite3_value_int64(values[index + 1]);
        if (first || key != lastKeys[i]) {
            equal = 0;
            long long greater, less;
            if (direction < 0) {
                greater = lastKeys[i];
                less = key;
            } else {
                greater = key;
                less = lastKeys[i];
            }
            int replace = first;
            if (!replace)
                replace = greater > less;
            if (replace) {
                lastText = text;
                for (int j = i; j < lastKeyCount; j++) {
                    lastKeys[j] = sqlite3_value_int64(values[index]);
                    index += 2;
                }
            }
        }
    }
}

void lastFinal(sqlite3_context *context)
{
    sqlite3_result_text(context, lastText.c_str(), -1, (Destructor)-1);
    lastText = CHBString(sNoText);
    lastKeyCount = 0;
    if (lastKeys) {
        delete[] lastKeys;
        lastKeys = 0;
    }
}
