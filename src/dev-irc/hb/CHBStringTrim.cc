/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-builtin -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-irc/hb */
/* asmtree-syms: _ZN15CHBFormatStringC1EPKcz=0x08067ed8 _ZN15CHBFormatStringD1Ev=0x08067e7c _ZdlPv=0x0806a364 _Znwj=0x0806a470 */
#include "CHBString.h"

extern "C" void *memcpy(void *dst, const void *src, unsigned n);
extern "C" void *memmove(void *dst, const void *src, unsigned n);
void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_08042ffc");

struct CHBStringHeader {
    unsigned m_references;
    unsigned m_capacity;
    unsigned m_size;
    unsigned m_length;
    char m_16;
    char m_text[3];
};

static inline int isSpace(const char &c) { return (c >= 9 && c <= 13) || c == ' '; }

CHBString &CHBString::trimmed()
{
    unsigned leading = 0;
    const char *p = ((CHBStringHeader *)m_p)->m_text;
    while (*p && isSpace(*p)) {
        p++;
        leading++;
    }
    int trailing = 0;
    unsigned count = leading;
    if (leading < ((CHBStringHeader *)m_p)->m_length) {
        p = ((CHBStringHeader *)m_p)->m_text + ((CHBStringHeader *)m_p)->m_size - 1;
        while (isSpace(*p)) {
            trailing = 1;
            p--;
            count++;
        }
    }
    if (count) {
        unsigned capacity = ((CHBStringHeader *)m_p)->m_capacity;
        if (capacity > capacity + sizeof(CHBStringHeader)) {
            CHBFormatString text("CHBString::trim: Capacity %d not valid!", capacity);
            hbCheckFailed(789, "CHBString.cpp", text.c_str());
        }
        CHBStringHeader *old = (CHBStringHeader *)operator new(((CHBStringHeader *)m_p)->m_capacity + sizeof(CHBStringHeader));
        memcpy(old, m_p, ((CHBStringHeader *)m_p)->m_capacity + sizeof(CHBStringHeader));
        grow(1, ((CHBStringHeader *)m_p)->m_capacity - count);
        memmove(((CHBStringHeader *)m_p)->m_text, old->m_text + leading, old->m_size - count + 1);
        ((CHBStringHeader *)m_p)->m_length -= count;
        ((CHBStringHeader *)m_p)->m_size -= count;
        if (trailing)
            *(m_p + ((CHBStringHeader *)m_p)->m_size + 17) = 0;
        operator delete(old);
    }
    return *this;
}
