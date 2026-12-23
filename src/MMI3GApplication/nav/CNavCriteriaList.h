#ifndef CNAVCRITERIALIST_H
#define CNAVCRITERIALIST_H

#pragma interface

#include "navParameter.h"

class CNavCriteriaList;

class INavCriteriaTracer {
public:
    virtual void begin(const CNavCriteriaList *list) = 0;
    virtual int trace(const CNavParameterView *parameter) = 0;
    virtual void end(const CNavCriteriaList *list) = 0;
};

class CNavParameterViews {
public:
    void clear() __asm__("FUN_08212300");
    const CNavParameterView *at(int index) const __asm__("FUN_08211a7c");
    const CNavParameterView *getLast() const __asm__("FUN_08ea0c88");
    CNavParameterView *getLast() __asm__("FUN_08ea0e6c");
    void append(const CNavParameterView *view) __asm__("FUN_08ea0ff0");
    int isEmpty() const { return m_count == 0; }

    int m_count;
    int m_data[5];
};

class CNavCriteriaIterator {
public:
    CNavCriteriaIterator(const CNavCriteriaIterator &other);
    ~CNavCriteriaIterator();

    const CNavParameterView *get() const __asm__("FUN_08211ab4");
    CNavCriteriaIterator &next() __asm__("FUN_0820ed24");
    int isDifferent(const CNavCriteriaIterator &other) const __asm__("FUN_08211210");

private:
    const CNavCriteriaList *m_list;
    int m_index;
};

class CNavCriteriaList {
public:
    enum { MAX_SIZE = 2048 };

    CNavCriteriaList &operator=(const CNavCriteriaList &other) __asm__("FUN_08ea14b8");
    int isEqual(const char *data, unsigned int size) const __asm__("FUN_08ea0b80");
    void trace(INavCriteriaTracer *tracer) const __asm__("FUN_08ea0c24");
    unsigned int getSize() const __asm__("FUN_08ea0ca0");
    unsigned int getPackedSize() const __asm__("FUN_08ea0cd8");
    int pack(char *buffer, unsigned int size) const __asm__("FUN_08ea0d14");
    CNavParameterView *add(unsigned int size) __asm__("FUN_08ea100c");
    int unpack(const char *data, unsigned int size) __asm__("FUN_08ea13f4");

    int getCount() const __asm__("FUN_08206160");
    void reset() __asm__("FUN_08ea0c0c");
    CNavCriteriaIterator begin() const __asm__("FUN_0821119c");
    CNavCriteriaIterator end() const __asm__("FUN_082111c4");

private:
    int m_0;
    CNavParameterViews m_views;
    char m_data[MAX_SIZE];
};

#endif
