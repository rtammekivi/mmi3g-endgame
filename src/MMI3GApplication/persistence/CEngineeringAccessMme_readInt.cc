/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CEngineeringAccess.h"

struct FILE;
extern "C" FILE *fopen(const char *path, const char *mode) __asm__("FUN_0804b778");
extern "C" int fclose(FILE *file) __asm__("FUN_0804b98c");

extern const CHBTraceInfo tiMmeReadInt __asm__("d_09d045f4");
extern const char sReadInt[] __asm__("s_096d60bc");
extern const char sGracenoteFile[] __asm__("s_096d60f4");
extern const char sReadText[] __asm__("s_096d6114");
extern const char sGracenoteAvailable[] __asm__("s_096d6118");
extern const char sGracenoteMissing[] __asm__("s_096d6138");
extern const char sInvalidKey[] __asm__("s_096d615c");

void CEngineeringAccessMme::requestReadInt(const long long &key)
{
    CHBTrace trace(&tiMmeReadInt);
    trace.info(sReadInt, key);
    bool available = false;
    m_request.m_value = 0;
    switch (key) {
    case 0x100029: {
        FILE *file = fopen(sGracenoteFile, sReadText);
        if (file) {
            trace.info(sGracenoteAvailable);
            fclose(file);
            available = true;
        } else {
            trace.info(sGracenoteMissing);
        }
        m_stub->responseReadInt(1, key, available, 0);
        break;
    }
    default:
        trace.info(sInvalidKey);
        m_stub->responseReadInt(1, key, available, 2);
        break;
    }
}
