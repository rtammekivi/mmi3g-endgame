/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CHBFormatStringC1EPKcz=0x0806dd60 memcpy=0x08049910 */
typedef __builtin_va_list va_list;
#include "CHBString.h"

int hbVsnprintf(char *buf, unsigned size, const char *fmt, va_list ap) __asm__("FUN_08084ba0");

CHBFormatString::CHBFormatString(const char *fmt, ...)
{
    int ok = 0;
    if (fmt) {
        va_list ap;
        __builtin_va_start(ap, fmt);
        ok = hbVsnprintf(m_buf, sizeof(m_buf), fmt, ap) != -1;
    }
    if (!ok)
        m_buf[0] = 0;
}

int hbFormatV(char *buf, unsigned size, const char *fmt, va_list ap) __asm__("FUN_08080870");

int hbVsnprintf(char *buf, unsigned size, const char *fmt, va_list ap)
{
    return hbFormatV(buf, size, fmt, ap);
}
