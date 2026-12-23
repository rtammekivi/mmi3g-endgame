/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CRBDiagServiceC1EP19CRBDiagBlockFactoryiRK14CDiagByteOrderPKcS6_=0x093ae988 _ZN14CDiagByteOrderC1E14EDiagByteOrder=0x086f169c _Znwj=0x0807e738 _ZN12CRBDiagTimerC1EP19CRBDiagBlockFactoryPKcS3_=0x093ad230 _ZN12CRBDiagConstC1EiiPKcS1_=0x093a8f6c _ZN13CRBDiagSelectC1EiiiPKiiPKcS3_=0x093af108 _ZN12CRBDiagIOSubC1EiiiiiP19CRBDiagBlockFactoryPKcS3_=0x093b44d0 _ZN18CRBDiagMessageInfoC1EP19CRBDiagBlockFactoryPKcS3_=0x093b1138 _ZN16CRBDiagCalculateC1EiiiisPKcS1_=0x093abe2c _ZN16CRBDiagCalculateC1EisPKcS1_=0x093abdbc _ZN16CHBDiagComponentC1EP19CRBDiagBlockFactoryiiPKcS3_=0x093aa404 _ZN13CRBDiagFormatC1EiiPKiPKcS3_=0x093b55a8 _ZN11CRBDiagPassC1EP19CRBDiagBlockFactoryPKcS3_=0x093aff24 _ZN12CRBDiagTableC1EP19CRBDiagBlockFactoryiiiPKiPKcS5_=0x093ae13c _ZN16CRBDiagCollectorC1EP19CRBDiagBlockFactoryPKcS3_=0x093ab630 _ZN16CRBDiagCollectorC1EP19CRBDiagBlockFactoryPKcS3_S3_=0x093ab5a0 */
#include "CRBDiagBlockFactory.h"
#include "CRBDiagCalculate.h"
#include "CRBDiagCollector.h"
#include "CHBDiagComponent.h"
#include "CRBDiagConst.h"
#include "CRBDiagFormat.h"
#include "CRBDiagIOSub.h"
#include "CRBDiagMessageInfo.h"
#include "CRBDiagPass.h"
#include "CRBDiagSelect.h"
#include "CRBDiagService.h"
#include "CRBDiagTable.h"
#include "CRBDiagTimer.h"

CRBDiagBlock *CRBDiagBlockFactory::createTimer(const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagTimer *block = new CRBDiagTimer(this, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createConst(int value, int function, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagConst *block = new CRBDiagConst(value, function, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createSelect(int first, int second, int count, const int *values, int target, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagSelect *block = new CRBDiagSelect(first, second, count, values, target, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createIOSub(int subsystem, int function, int kind, int first, int second, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagIOSub *block = new CRBDiagIOSub(subsystem, function, kind, first, second, this, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createMessageInfo(const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagMessageInfo *block = new CRBDiagMessageInfo(this, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createCalculate(int value, int second, int third, int fourth, int function, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagCalculate *block = new CRBDiagCalculate(value, second, third, fourth, function, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createCalculate(int value, int function, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagCalculate *block = new CRBDiagCalculate(value, function, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createComponent(int component, int function, const char *name)
{
    const char *processor = getProcessorName();
    CHBDiagComponent *block = new CHBDiagComponent(this, component, function, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createFormat(int function, int count, const int *values, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagFormat *block = new CRBDiagFormat(function, count, values, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createPass(const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagPass *block = new CRBDiagPass(this, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createTable(int rowCount, int columnCount, int cellCount, const int *cells, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagTable *block = new CRBDiagTable(this, rowCount, columnCount, cellCount, cells, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createCollector(const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagCollector *block = new CRBDiagCollector(this, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createCollector(const char *text, const char *name)
{
    const char *processor = getProcessorName();
    CRBDiagCollector *block = new CRBDiagCollector(this, text, name, processor);
    addBlock(block);
    return block;
}

CRBDiagBlock *CRBDiagBlockFactory::createService(int isAsync, int isLittleEndian, const char *name)
{
    EDiagByteOrder value;
    if (isLittleEndian)
        value = DIAG_LITTLE_ENDIAN;
    else
        value = DIAG_BIG_ENDIAN;
    CDiagByteOrder order(value);
    const char *processor = getProcessorName();
    CRBDiagService *block = new CRBDiagService(this, isAsync, order, name, processor);
    addBlock(block);
    return block;
}
