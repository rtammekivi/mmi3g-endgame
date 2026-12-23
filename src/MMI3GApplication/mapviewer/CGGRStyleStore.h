#ifndef CGGRSTYLESTORE_H
#define CGGRSTYLESTORE_H

#pragma interface

#include "CGGRLineStyle.h"
#include "CGGROpenGL.h"

void setLineStyles(CGGRLineStyle *style, const SGMapLineStyles &styles) __asm__("FUN_092d2888");

struct SGMapFillStyle {
    int m_0[10];
};

class CGGRMapFillStyle {
public:
    ~CGGRMapFillStyle();
    void set(const SGMapFillStyle &fill) __asm__("FUN_09320fbc");

private:
    int m_0[15];
};

struct SGGRLineStyleEntry {
    SGGRLineStyleEntry();
    ~SGGRLineStyleEntry();

    CGGRLineStyle *m_style;
    SGMapLineStyles *m_original;
};

struct SGGRFillStyleEntry {
    SGGRFillStyleEntry();
    SGGRFillStyleEntry(CGGRMapFillStyle *const &style, SGMapFillStyle *const &original);
    ~SGGRFillStyleEntry();

    CGGRMapFillStyle *m_style;
    SGMapFillStyle *m_original;
};

typedef CHBList<SGGRLineStyleEntry> CGGRLineStyleEntries;
typedef CHBList<SGGRFillStyleEntry> CGGRFillStyleEntries;

template <> CGGRLineStyleEntries::CHBList();
template <> CGGRLineStyleEntries::~CHBList();
template <> SGGRLineStyleEntry &CGGRLineStyleEntries::operator[](int index);
template <> void CGGRLineStyleEntries::resize(int count, const SGGRLineStyleEntry &fill);
template <> CGGRFillStyleEntries::CHBList();
template <> CGGRFillStyleEntries::~CHBList();
template <> SGGRFillStyleEntry &CGGRFillStyleEntries::operator[](int index);
template <> void CGGRFillStyleEntries::resize(int count, const SGGRFillStyleEntry &fill);
template <> void CGGRFillStyleEntries::insert(int index, int count, const SGGRFillStyleEntry *values);

class CGGRStyleMutex;

void constructMutex(CGGRStyleMutex *mutex, int isRecursive, int isShared) __asm__("FUN_080847d8");

class CGGRStyleMutex {
public:
    CGGRStyleMutex() { constructMutex(this, 1, 0); }
    ~CGGRStyleMutex() __asm__("FUN_080847ec");
    operator int *() { return m_0; }

private:
    int m_0[2];
};

class CGGRStyleStore {
public:
    CGGRStyleStore() {}
    ~CGGRStyleStore();
    void restore() __asm__("FUN_092f12cc");
    void add(CGGRMapFillStyle *style) __asm__("FUN_092f16fc");
    void add(CGGRMapFillStyle *style, const SGMapFillStyle &original) __asm__("FUN_092f176c");

private:
    template <class T> static void append(CHBList<T> &list, const T &value) { list.insert(list.count(), 1, &value); }
    void clear()
    {
        for (int i = 0; i < m_lines.count(); i++)
            delete m_lines[i].m_original;
        m_lines.resize(0, SGGRLineStyleEntry());
        for (int i = 0; i < m_fills.count(); i++)
            delete m_fills[i].m_original;
        m_fills.resize(0, SGGRFillStyleEntry());
    }

    CGGRLineStyleEntries m_lines;
    CGGRFillStyleEntries m_fills;
    CGGRStyleMutex m_mutex;
};

#endif
