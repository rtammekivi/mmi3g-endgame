/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 printf=0x08048fc4 */
#include "CHBString.h"

extern "C" int printf(const char *format, ...);
void hbSyslog(int code, int severity, const char *fmt, ...) __asm__("FUN_08082e60");

extern const char *colorFormatNames[] __asm__("d_09a5f0d0");
extern const char s_notImplemented[] __asm__("s_099f6bfc");
extern const char s_errorFormat[] __asm__("s_099f6c34");
extern const char s_CGMapColorTools_cpp[] __asm__("s_099f6c58");
extern const char s_line[] __asm__("s_099f6c6c");

void reportMissingConversion(int target, int source) __asm__("FUN_09258600");
void reportMissingConversion(int target, int source)
{
    CHBString text;
    text.format(s_notImplemented, colorFormatNames[target], colorFormatNames[source]);
    CHBString message;
    message.format(s_errorFormat, s_CGMapColorTools_cpp, 895, text.c_str());
    hbSyslog(0, 1, message.c_str());
    printf(s_line, message.c_str());
}
