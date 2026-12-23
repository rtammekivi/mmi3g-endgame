#ifndef CRBDIAGBLOCKFACTORY_H
#define CRBDIAGBLOCKFACTORY_H

#pragma interface

class CRBDiagBlock;
class CRBDiagBlocks;

class CRBDiagProcessor {
public:
    const char *getName() const { return m_name; }

private:
    char m_0[17];
    char m_name[1];
};

class CRBDiagBlockFactory {
public:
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
    CRBDiagBlock *createCollector(const char *name) __asm__("FUN_093a75d0");
    CRBDiagBlock *createCollector(const char *text, const char *name) __asm__("FUN_093a7628");

    void addBlock(CRBDiagBlock *block) __asm__("FUN_093a5d78");

private:
    const char *getProcessorName() const { return m_processor->getName(); }

    int m_0;
    CRBDiagBlocks *m_blocks;
    int m_8[2];
    CRBDiagProcessor *m_processor;
};

#endif
