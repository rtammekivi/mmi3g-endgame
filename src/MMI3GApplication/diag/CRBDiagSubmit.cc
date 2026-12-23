/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: printf=0x08048fc4 _ZN12CRBDiagInputC1EP15CRBDiagExecInfoRK17CRBDiagConnectionP15CDiagParameters=0x093a5d90 _ZN12CRBDiagInputD1Ev=0x093a5e34 _ZN15CDiagDataBlocksC1EiPKh=0x08fd9bec _ZN15CDiagDataBlocksD1Ev=0x08fda0dc _ZN14CDiagParameterC1Ev=0x08fd5a08 _ZN14CDiagParameterC1ERKS_=0x08fd5c40 _ZN14CDiagParameterD1Ev=0x08fd5c18 _ZN17CRBDiagServiceKeyC1Ev=0x08fd9130 _ZN17CRBDiagServiceKeyD1Ev=0x08fd92f4 _ZN15CRBDiagExecInfoC1E14CDiagParameterRK17CRBDiagServiceKeyi=0x093b64d8 _ZN15CRBDiagExecInfoD1Ev=0x093b6480 */
#include "CRBDiagBlockFactory.h"

extern "C" int printf(const char *format, ...);

extern const char textCannotSend[] __asm__("s_09a24a24");
extern const char sourceFile[] __asm__("s_09a24a38");

int CRBDiagBlockFactory::connect(CRBDiagBlock *block, int output, CRBDiagBlock *target, unsigned short function, int channel,
                                 CDiagParameters *connectionValues, CDiagParameters *values)
{
    if (block)
        return block->connect(output, target, function, channel, connectionValues, values);
    return 0;
}

int CRBDiagBlockFactory::submitData(CDiagDataBlocks *blocks, const CRBDiagConnection *service, CRBDiagExecInfo *execInfo)
{
    if (!execInfo)
        return 0;
    CDiagParameters *values = 0;
    int rest = blocks->totalSize() - execInfo->target().size();
    if (rest > 0) {
        values = createParameters(0, 0);
        const unsigned char *data = blocks->data() + execInfo->target().size();
        for (int i = 0; i < rest; i++)
            values->append(*data++);
    }
    CRBDiagInput input(execInfo, *service, 0);
    send(&input, values);
    if (!isBusy()) {
        CRBDiagLowerLayer *lower = execInfo->lowerLayer();
        if (lower && !lower->submitError(execInfo))
            printf(textCannotSend);
    }
    return 1;
}

int CRBDiagBlockFactory::submitBlocks(CDiagDataBlocks *blocks, const CRBDiagConnection *service, CRBDiagExecInfo *execInfo)
{
    int isSubmitted = 0;
    if (!execInfo)
        hbAssertFailed(771, sourceFile);
    else {
        unsigned size = execInfo->target().size();
        blocks->consume(size);
        CDiagParameters *values = createParameters(blocks, 0);
        CRBDiagInput input(execInfo, *service, 0);
        send(&input, values);
        delete values;
        if (!isBusy()) {
            CRBDiagLowerLayer *lower = execInfo->lowerLayer();
            if (lower)
                lower->submitError(execInfo);
        }
        isSubmitted = 1;
    }
    return isSubmitted;
}

int CRBDiagBlockFactory::submit(CDiagDataBlocks *blocks, const CRBDiagConnection *service, CRBDiagExecInfo *execInfo)
{
    if (blocks->count())
        return submitBlocks(blocks, service, execInfo);
    return submitData(blocks, service, execInfo);
}

int CRBDiagBlockFactory::start()
{
    if (!m_services->first())
        return 1;
    CDiagDataBlocks blocks(0, 0);
    CDiagParameter target;
    CRBDiagServiceKey key;
    CRBDiagExecInfo execInfo(target, key, CRBDiagExecInfo::NoFunction);
    return submit(&blocks, m_services->first(), &execInfo);
}
