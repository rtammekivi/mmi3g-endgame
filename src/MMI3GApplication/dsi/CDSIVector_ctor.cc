/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN10CDSIVectorC1Eii=0x086ffdec _ZTV10CDSIVector=0x095d58c8 */
#include "CHBTrace.h"
#pragma interface

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
int catchException(void *exception) __asm__("FUN_086fb6d4");
extern char s_outOfMemory[] __asm__("d_09cf5e04");
extern const CHBTraceInfo s_vectorTrace __asm__("d_09cf6140");
extern const char s_vectorFile[] __asm__("s_095d58f8");
extern const char s_new[] __asm__("s_095d5934");
extern const char s_check[] __asm__("s_095d594c");
extern const char s_maxDecode[] __asm__("s_095d597c");
extern const char s_maxEncode[] __asm__("s_095d59ac");
extern int s_decoders __asm__("d_09a395a8");
extern int s_maxDecoders __asm__("d_09a395a4");
extern int s_encoders __asm__("d_09a395b0");
extern int s_maxEncoders __asm__("d_09a395ac");

class CDSIVector {
public:
    CDSIVector(int size, int kind);
    virtual ~CDSIVector();
    void resize(int size) __asm__("FUN_086ffd14");
    int m_capacity;
    int m_size;
    int m_position;
    char *m_data;
    int m_kind;
};

CDSIVector::CDSIVector(int size, int kind)
    : m_kind(kind)
{
    CHBTrace trace(&s_vectorTrace);
    if (size <= 0)
        hbAssertFailed(56, s_vectorFile);
    trace.info(s_new, m_kind, size);
    m_capacity = m_size = 0;
    m_data = 0;
    m_position = 0;
    resize(size);
    if (catchException(s_outOfMemory) != -1)
        hbAssertFailed(65, s_vectorFile);
    trace.info(s_check, s_encoders, s_maxEncoders, s_decoders, s_maxDecoders);
    if (m_kind == 1) {
        if (++s_decoders > s_maxDecoders) {
            s_maxDecoders = s_decoders;
            trace.info(s_maxDecode, m_kind, s_decoders);
        }
    } else if (m_kind == 2) {
        if (++s_encoders > s_maxEncoders) {
            s_maxEncoders = s_encoders;
            trace.info(s_maxEncode, m_kind, s_encoders);
        }
    }
}
