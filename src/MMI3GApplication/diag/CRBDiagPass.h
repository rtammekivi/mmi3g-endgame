#ifndef CRBDIAGPASS_H
#define CRBDIAGPASS_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CHBList.h"

class CRBDiagBlockFactory;

template <> CHBList<short>::CHBList(int capacity);
template <> short &CHBList<short>::operator[](int i);

class CRBDiagPass : public CRBDiagBlock {
public:
    enum {
        FunctionPass,
        FunctionSet,
        FunctionGet,
        FunctionConnect,
        FunctionConnectValue,
        FunctionGetFirst,
        FunctionGetNext,
        FunctionDenial,
        FunctionSimulatePass,
        FunctionSetAt,
        FunctionClear,
        FunctionCompare,
        FunctionCopyToBuffer,
        NoFunction = 0xffff
    };

    CRBDiagPass(CRBDiagBlockFactory *factory, const char *name, const char *processor);
    CRBDiagPass(CRBDiagBlockFactory *factory, unsigned char format, const char *name, const char *processor);
    virtual const char *functionName(int function) const;
    virtual void addOutput(int output);
    virtual int functionId(const char *name) const;
    virtual void onConnect(int function, int channel, CDiagParameters *values);
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int clear(CRBDiagExecInfo *execInfo, CDiagParameters **result) __asm__("FUN_093af6fc");
    int getNext(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093af74c");
    int getFirst(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093af7d8");
    int set(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093af858");
    void loadBuffer() __asm__("FUN_093afb2c");
    int convert(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093af8d8");
    int compare(CRBDiagExecInfo *execInfo, CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093afc00");
    int connectValues(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093afcd4");
    int connectParameters(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093afd90");
    int setAt(CDiagParameters *values, int index, CDiagParameters **result) __asm__("FUN_093aff88");

    int get(CDiagParameters **result) __asm__("FUN_093afbbc");
    int copyToBuffer(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093afe58");

private:
    char m_format;
    CRBDiagBlockFactory *m_factory;
    unsigned short m_position;
    CDiagParameters *m_values;
    int m_hasBuffer;
    char *m_buffer;
    short m_groupSize;
    short m_received;
    int m_hasDenial;
    CHBList<short> m_ranges;
};

#endif
