#ifndef NAVPARAMETER_H
#define NAVPARAMETER_H

#include "MOSTStream.h"

class CNavPayload {
public:
    CNavPayload();

    const SMostBlock *getBlock() const __asm__("FUN_0820cca8");
    const unsigned short *getLength() const __asm__("FUN_081fd174");

private:
    unsigned short m_length;
    const char *m_data;
};

class CNavParameterView {
public:
    CNavParameterView();
    ~CNavParameterView();

    void init(const char *data, unsigned int size) __asm__("FUN_08e9e19c");
    char *getEnd() const __asm__("FUN_08e9e1ae");
    unsigned int getSize() const __asm__("FUN_08e9e1d2");
    int getType(int *type) const __asm__("FUN_08e9f1ec");
    int getCriterion(int *criterion) const __asm__("FUN_08e9f1c4");
    int getPayload(CNavPayload *payload) const __asm__("FUN_08ea05d0");
    int read(const char *data, unsigned int size, const char **position) __asm__("FUN_08e9f210");

private:
    int m_0;
    unsigned int m_size;
    const char *m_data;
};

#endif
