/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: memset=0x0804b7cc _ZN9CHBStringD1Ev=0x08077774 _ZN9ExtMed7E9C1Ev=0x0839b20c */
#include "CHBString.h"

extern "C" void *memset(void *, int, unsigned);

extern char buf085d448c[] __asm__("d_09a37ed4");
int conv085d448c(const CHBString *s, char *buf, int cap, int flags) __asm__("FUN_08c7ac14");

class ExtMed7Conv {
public:
    const char *f085d448c(const CHBString *s) __asm__("FUN_085d448c");
    int f085d44d0(const CHBString *s) __asm__("FUN_085d44d0");
};

int conv085d44d0(const CHBString *s, unsigned short *buf, unsigned *n) __asm__("FUN_08c79f8c");

const char *ExtMed7Conv::f085d448c(const CHBString *s)
{
    memset(buf085d448c, 0, 600);
    if (conv085d448c(s, buf085d448c, 600, 63))
        return buf085d448c;
    return s->c_str();
}

int ExtMed7Conv::f085d44d0(const CHBString *s)
{
    int found = 0;
    unsigned c = s->size() + 1;
    unsigned short buf[c + 1];
    unsigned n = c + 1;
    conv085d44d0(s, buf, &n);
    for (unsigned i = 0; i < n; i++) {
        if (buf[i] > 255) {
            found = 1;
            break;
        }
    }
    return found;
}

struct ExtMed7E9 {
    ExtMed7E9();
    int m_0;
    CHBString m_4;
    int m_8;
    int m_12;
};

class ExtMed7List {
public:
    void clear() __asm__("FUN_0839e9d0");
    void resize(int n, const ExtMed7E9 &fill) __asm__("FUN_0839e94c");
};

void ExtMed7List::clear()
{
    resize(0, ExtMed7E9());
}
