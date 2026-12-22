/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c */
#include "CSwdlIocTarget.h"
#include "CHBTrace.h"

extern const CHBTraceInfo s_blockTrace __asm__("d_09ce5610");
extern const char s_gotBlock[] __asm__("s_095cb0bc");
extern const char s_written[] __asm__("s_095cb0e8");
extern const char s_closeFailed[] __asm__("s_095cb0fc");
extern const char s_loader[] __asm__("s_095cb114");
extern const char s_application[] __asm__("s_095cb11c");
int writeBytes(CSwdlDeviceVersion *file, const void *data, int size) __asm__("FUN_086e4a60");
int closeFile(CSwdlDeviceVersion *file) __asm__("FUN_086e5ac0");

void CSwdlIocTarget::writeBlock(const void *data, int size, int position)
{
    CHBTrace trace(&s_blockTrace);
    trace.info(s_gotBlock, size, position);
    if (!writeBytes(&m_version, data, size)) {
        updateFailed(130);
        closeFile(&m_version);
    } else {
        m_written += size;
        trace.info(s_written, m_written, m_fileSize);
        if (m_written < m_fileSize) {
            setProgress(m_written);
        } else if (!closeFile(&m_version)) {
            trace.error(s_closeFailed);
            updateFailed(131);
        } else {
            CSwdlMostClient::reset();
            if (m_isApplicationForced) {
                m_address = 0x10000;
                m_name = s_loader;
            } else {
                m_address = 0x10040;
                m_name = s_application;
            }
            startTransfer();
        }
    }
}
