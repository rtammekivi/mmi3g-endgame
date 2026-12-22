/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _Znaj=0x0807e760 _ZdaPv=0x0807e79c memcpy=0x08049910 __movstrSI12_i4=0x0804d180 _ZN13CDABFMQualityC1Ev=0x09077094 _ZN14CDABDABQualityC1Ev=0x09077118 _ZN11CDABMOTInfoC1Ev=0x09077154 _Z10hbListCopyI11CDABMOTInfoEvPT_PKS1_i=0x088b6d24 _ZN7CHBListI11CDABMOTInfoE6insertEiiPKS0_=0x088b6ef4 _Z10hbListCopyI13CDABFMQualityEvPT_PKS1_i=0x088b8e18 _ZN7CHBListI13CDABFMQualityE7reserveEi=0x088b8e94 _ZN7CHBListI13CDABFMQualityE6resizeEiRKS0_=0x088b8f38 _ZN7CHBListI13CDABFMQualityE6insertEiiPKS0_=0x088b8ff0 _Z10hbListCopyI14CDABDABQualityEvPT_PKS1_i=0x088b9218 _ZN7CHBListI14CDABDABQualityE6insertEiiPKS0_=0x088b93d4 */

#include "CDABTunerPresCtrl.h"
#include "CHBList.h"

extern const char sourceFile[] __asm__("s_096946c0");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

template <> void hbListCopy(CDABFMQuality *dst, const CDABFMQuality *src, int n)
{
    if ((dst == 0 || src == 0 || n < 0) != 0) {
        hbAssertFailed(51, sourceFile);
        return;
    }
    while (n-- > 0)
        dst[n] = src[n];
}

template <> void CHBList<CDABFMQuality>::reserve(int n);
template void CHBList<CDABFMQuality>::resize(int n, const CDABFMQuality &fill);
template void CHBList<CDABFMQuality>::insert(int index, int n, const CDABFMQuality *values);
template void CHBList<CDABDABQuality>::insert(int index, int n, const CDABDABQuality *values);
template void CHBList<CDABMOTInfo>::insert(int index, int n, const CDABMOTInfo *values);
