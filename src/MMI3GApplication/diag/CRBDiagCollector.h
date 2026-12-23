#ifndef CRBDIAGCOLLECTOR_H
#define CRBDIAGCOLLECTOR_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CHBList.h"
#include "CHBString.h"

class CRBDiagBlockFactory;

template <> CHBList<char>::CHBList(int capacity);
template <> char &CHBList<char>::operator[](int i);
template <> void CHBList<char>::append(const char &value);

class CRBDiagCollector : public CRBDiagBlock {
public:
    enum {
        FunctionCollect,
        FunctionCollectEvents,
        FunctionFlush,
        FunctionDenial,
        FunctionGetValue,
        FunctionSetValue,
        FunctionNotComplete
    };

    CRBDiagCollector(CRBDiagBlockFactory *factory, const char *name, const char *processor);
    CRBDiagCollector(CRBDiagBlockFactory *factory, const char *text, const char *name, const char *processor);

    virtual void addOutput(int output);
    virtual void onConnect(int function, int channel, CDiagParameters *values);
    virtual int functionId(const char *name) const;
    virtual int onDispatch(const CRBDiagInputRef &input, CDiagParameters **result);

    int collect(CRBDiagExecInfo *execInfo, CDiagParameters *values, int channel, CDiagParameters **result, int isEvent)
        __asm__("FUN_093ab9cc");
    int flush(CDiagParameters *values, CDiagParameters **result) __asm__("FUN_093ab7c4");
    int getValue(CDiagParameters **result) __asm__("FUN_093aab88");
    int setValue(CDiagParameters *values) __asm__("FUN_093aabc0");
    int isComplete() __asm__("FUN_093ab950");
    CDiagParameters *merge(char *hasDenial) __asm__("FUN_093aac04");
    int count(int isSet, int value, char *mode) __asm__("FUN_093aab48");
    void reset() __asm__("FUN_093ab6bc");
    void setCount(int count) __asm__("FUN_093ab774");
    CDiagParameters *flush() __asm__("FUN_093ab7f8");

private:
    int m_value;
    int m_44;
    CHBString m_text;
    CRBDiagBlockFactory *m_factory;
    CDiagParameters **m_values;
    int m_count;
    int m_size;
    int m_valueCount;
    int m_eventCount;
    unsigned char m_isSorted;
    int m_hasDenial;
    CHBList<char> m_places;
    CHBList<char> m_kinds;
    CHBList<char> m_received;
    CHBList<char> m_required;
};

#endif
