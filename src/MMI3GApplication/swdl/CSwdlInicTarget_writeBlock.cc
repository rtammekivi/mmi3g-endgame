/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls -fcheck-new */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c _ZN16CSwdlFlashWorkerC1EP18CSwdlDevCtrlClient=0x086ef0d0 */
#include "CSwdlInicTarget.h"
#include "CHBTrace.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size);
extern const CHBTraceInfo s_blockTrace __asm__("d_09ce54d8");
extern const char s_writeFailed[] __asm__("s_095c9ab0");
extern const char s_updateError[] __asm__("s_095c9ac4");
int writeBytes(CSwdlDeviceVersion *file, const void *data, int size) __asm__("FUN_086e4a60");
int closeFile(CSwdlDeviceVersion *file) __asm__("FUN_086e5ac0");
int stopUpdate(CSwdlWorker *worker) __asm__("FUN_086eee90");
int startWorker(CSwdlWorker *worker, int size) __asm__("FUN_086eed04");
int numberOf(const CASWDLString &text) __asm__("FUN_08609d1c");

class CSwdlFlashWorker : public CSwdlWorker {
public:
    CSwdlFlashWorker(CSwdlDevCtrlClient *client);
    int m_4[11];
};

void CSwdlInicTarget::writeBlock(const void *data, int size)
{
    CHBTrace trace(&s_blockTrace);
    m_size += size;
    if (!writeBytes(&m_version, data, size)) {
        trace.error(s_writeFailed);
        updateFailed(130);
    }
    if (m_size < m_fileSize) {
        setProgress(m_size);
    } else {
        closeFile(&m_version);
        if (!m_worker)
            m_worker = new CSwdlFlashWorker(this);
        int error = startWorker(m_worker, numberOf(m_name));
        if (error) {
            trace.error(s_updateError, error);
            if (error == 1) {
                m_progress.restart(1000, 20);
            } else {
                stopUpdate(m_worker);
                updateFailed((unsigned char)(error - 112));
            }
        }
    }
}
