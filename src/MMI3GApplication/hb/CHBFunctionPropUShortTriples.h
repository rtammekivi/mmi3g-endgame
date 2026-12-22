#ifndef CHBFUNCTIONPROPUSHORTTRIPLES_H
#define CHBFUNCTIONPROPUSHORTTRIPLES_H

#pragma interface
#include "CHBFunctionPropArrayOfRecord.h"
#include "CHBParaNumber.h"

class CHBParaNumberVector {
public:
    CHBParaNumberVector();
    ~CHBParaNumberVector();
    CHBParaNumber *&at(int index) __asm__("FUN_0805f3e4");
    void append(CHBParaNumber *const &parameter) __asm__("FUN_0805f580");
    void remove(int first, int last) __asm__("FUN_080772e0");

    int m_count;
    int m_capacity;
    CHBParaNumber **m_data;
    CHBParaNumber *m_default;
};

class CHBFunctionPropUShortTriples : public CHBFunctionPropArrayOfRecord {
public:
    CHBFunctionPropUShortTriples();
    virtual ~CHBFunctionPropUShortTriples();

    CHBParaNumberVector m_first;
    CHBParaNumberVector m_second;
    CHBParaNumberVector m_third;
};

#endif
