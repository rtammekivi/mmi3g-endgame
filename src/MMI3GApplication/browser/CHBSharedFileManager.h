#ifndef CHBSHAREDFILEMANAGER_H
#define CHBSHAREDFILEMANAGER_H

#pragma interface

#include "CHBList.h"
#include "CHBSmartSharedMem.h"
#include "CHBString.h"

template <> CHBSmartSharedMemRef &CHBList<CHBSmartSharedMemRef>::operator[](int i);
template <> void CHBList<CHBSmartSharedMemRef>::squeeze();

class CBrowserFileNames {
public:
    int indexOf(const CHBString &name) const __asm__("FUN_080af8b8");
    void append(const CHBString &name) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

class CBrowserUseCounts {
public:
    int &operator[](int index) __asm__("FUN_0806baf8");
    void append(const int &count) __asm__("FUN_0806bec8");
    void remove(int first, int last) __asm__("FUN_080dda68");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_default;
};

class CHBSharedFileManager {
public:
    int size(const CHBString &name) __asm__("FUN_083c6b20");
    void close(const CHBString &name) __asm__("FUN_083c6c0c");
    char *open(const CHBString &name) __asm__("FUN_083c6e68");

private:
    int m_0;
    CHBList<CHBSmartSharedMemRef> m_files;
    CBrowserUseCounts m_useCounts;
    CBrowserFileNames m_names;
};

#endif
