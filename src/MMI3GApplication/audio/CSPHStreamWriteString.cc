/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"
#include "CHBTrace.h"

extern char streamLock __asm__("d_09cf5e04");

int lockStatus(char *lock) __asm__("FUN_086fb6d4");
void terminateString(CHBString &text) __asm__("FUN_086ff8b4");

struct CHBStringData {
    int m_references;
    int m_size;
    int m_capacity;
    int m_length;
    char m_text[1];
};

static inline const CHBStringData *dataOf(const CHBString &text)
{
    return (const CHBStringData *)(text.c_str() - 17);
}

class CSPHStream {
public:
    void write(short value) __asm__("FUN_08700200");
    void write(const char *data, int size) __asm__("FUN_087005f8");
    void write(const CHBString &text) __asm__("FUN_08700698");
};

void CSPHStream::write(const CHBString &text)
{
    CHBString copy(text);
    terminateString(copy);
    unsigned short size = dataOf(copy)->m_size;
    write(size);
    if (lockStatus(&streamLock) != -1)
        return;
    write(copy.c_str(), size);
    if (lockStatus(&streamLock) != -1)
        return;
}
