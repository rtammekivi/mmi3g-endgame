#ifndef CRBDIAGBLOCKFACTORY_H
#define CRBDIAGBLOCKFACTORY_H

#pragma interface

#include "CDiagDataBlocks.h"
#include "CRBDiagBlock.h"

class CDiagNextLayer;
class CRBDiagBlocks;

class CRBDiagServices {
public:
    const CRBDiagConnection *first() const __asm__("FUN_093a6e66");
    const CRBDiagConnection *unknown() const __asm__("FUN_093a6e76");
    const CRBDiagConnection *find(unsigned id, unsigned char size) const __asm__("FUN_093a7fa4");
};

class CRBDiagProcessor {
public:
    const char *getName() const { return m_name; }

private:
    char m_0[17];
    char m_name[1];
};

class CRBDiagBlockFactory {
public:
    virtual ~CRBDiagBlockFactory();
    virtual void send(CRBDiagInput *input, CDiagParameters *values);
    virtual int isBusy();
    CRBDiagBlock *createTimer(const char *name) __asm__("FUN_093a6fe0");
    CRBDiagBlock *createConst(int value, int function, const char *name) __asm__("FUN_093a7034");
    CRBDiagBlock *createSelect(int first, int second, int count, const int *values, int target, const char *name)
        __asm__("FUN_093a709c");
    CRBDiagBlock *createIOSub(int subsystem, int function, int kind, int first, int second, const char *name)
        __asm__("FUN_093a7170");
    CRBDiagBlock *createMessageInfo(const char *name) __asm__("FUN_093a71e4");
    CRBDiagBlock *createCalculate(int value, int second, int third, int fourth, int function, const char *name)
        __asm__("FUN_093a729c");
    CRBDiagBlock *createCalculate(int value, int function, const char *name) __asm__("FUN_093a7310");
    CRBDiagBlock *createComponent(int component, int function, const char *name) __asm__("FUN_093a7378");
    CRBDiagBlock *createFormat(int function, int count, const int *values, const char *name) __asm__("FUN_093a73e0");
    CRBDiagBlock *createPass(const char *name) __asm__("FUN_093a74ac");
    CRBDiagBlock *createTable(int rowCount, int columnCount, int cellCount, const int *cells, const char *name)
        __asm__("FUN_093a7560");
    CRBDiagBlock *createDebug(int level, const char *name) __asm__("FUN_093a7110");
    CRBDiagBlock *createNextLayer(CDiagNextLayer *next, const char *name) __asm__("FUN_093a723c");
    CRBDiagBlock *createLength(int length, const char *name) __asm__("FUN_093a744c");
    CRBDiagBlock *createQueue(int size, const char *name) __asm__("FUN_093a7500");
    CRBDiagBlock *createCollector(const char *name) __asm__("FUN_093a75d0");
    CRBDiagBlock *createCollector(const char *text, const char *name) __asm__("FUN_093a7628");

    CRBDiagBlock *createService(int isAsync, int isLittleEndian, const char *name) __asm__("FUN_093a6f68");

    int connect(CRBDiagBlock *block, int output, CRBDiagBlock *target, unsigned short function, int channel,
                CDiagParameters *connectionValues, CDiagParameters *values) __asm__("FUN_093a5830");
    int mapService(unsigned id, unsigned char size, CRBDiagBlock *block, unsigned short function) __asm__("FUN_093a8f00");
    int setDefaultTrigger(CRBDiagBlock *block, unsigned short function) __asm__("FUN_093a76cc");
    int setInitialTrigger(CRBDiagBlock *block, unsigned short function) __asm__("FUN_093a768c");
    int start() __asm__("FUN_093a7934");
    int submit(CDiagDataBlocks *blocks, const CRBDiagConnection *service, CRBDiagExecInfo *execInfo) __asm__("FUN_093a78d4");
    int submitBlocks(CDiagDataBlocks *blocks, const CRBDiagConnection *service, CRBDiagExecInfo *execInfo)
        __asm__("FUN_093a7800");
    int submitData(CDiagDataBlocks *blocks, const CRBDiagConnection *service, CRBDiagExecInfo *execInfo) __asm__("FUN_093a770c");

    unsigned char receive(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code) __asm__("FUN_093a8b5c");
    unsigned char receiveData(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code) __asm__("FUN_093a8480");
    unsigned char receiveBlocks(CDiagDataBlocks *blocks, const CRBDiagServiceKey &key, int code) __asm__("FUN_093a8024");

    void addBlock(CRBDiagBlock *block) __asm__("FUN_093a5d78");

private:
    const char *getProcessorName() const { return m_processor->getName(); }


    CRBDiagBlocks *m_blocks;
    int m_8[2];
    CRBDiagProcessor *m_processor;
    CRBDiagServices *m_services;
};

#endif
