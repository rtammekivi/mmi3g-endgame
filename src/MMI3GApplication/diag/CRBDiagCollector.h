#ifndef CRBDIAGCOLLECTOR_H
#define CRBDIAGCOLLECTOR_H

#pragma interface

#include "CRBDiagBlock.h"
#include "CHBList.h"
#include "CHBString.h"

class CRBDiagBlockFactory;

template <> CHBList<unsigned char>::CHBList(int capacity);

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

    int functionId(const char *name) const __asm__("FUN_093aaa2c");
    void reset() __asm__("FUN_093ab6bc");
    void setCount(int count) __asm__("FUN_093ab774");
    CDiagParameters *flush() __asm__("FUN_093ab7f8");

private:
    int m_40;
    int m_44;
    CHBString m_text;
    CRBDiagBlockFactory *m_factory;
    CDiagParameters **m_values;
    int m_count;
    int m_64;
    int m_68;
    int m_72;
    unsigned char m_isSorted;
    int m_80;
    CHBList<unsigned char> m_places;
    CHBList<unsigned char> m_kinds;
    CHBList<unsigned char> m_received;
    CHBList<unsigned char> m_required;
};

#endif
