#ifndef CGCAMERACONFIGURATION_H
#define CGCAMERACONFIGURATION_H

#include "CHBSortedList.h"

#pragma interface

struct CGCameraParameters {
    CGCameraParameters() __asm__("FUN_08d314ec");
    CGCameraParameters &operator=(const CGCameraParameters &other) __asm__("FUN_08d31550");

    float m_values[6];
};

struct CGCameraEntry {
    CGCameraEntry() {}
    CGCameraEntry(int scale) { m_scale = scale; }
    CGCameraEntry &operator=(const CGCameraEntry &other)
    {
        m_scale = other.m_scale;
        m_parameters = other.m_parameters;
        return *this;
    }

    int m_scale;
    CGCameraParameters m_parameters;
};

int isScaleGreater(const CGCameraEntry &a, const CGCameraEntry &b) __asm__("FUN_08d12080");

struct CGCompareCameraScales {
    ~CGCompareCameraScales() {}
};

typedef CHBList<CGCameraEntry> CGCameraList;

template <> const CGCameraEntry &CGCameraList::operator[](int i) const __asm__("FUN_08d12210");

int upperBound(const CGCameraEntry *entries, int count, const CGCameraEntry &entry, CGCompareCameraScales compare);

class CGByteBuffer;
class CGOutputFile;

struct CGCameraTable : CGCameraList {
    CGCameraTable(int allowsDuplicates) __asm__("FUN_08d12150");
    ~CGCameraTable();

    int m_allowsDuplicates;
    CGCompareCameraScales m_compare;
};

class CGCameraConfiguration : public CGCameraTable {
public:
    CGCameraConfiguration();
    const CGCameraParameters &find(int scale) const;
    void write(CGOutputFile &file) const;
    void read(const CGByteBuffer &buffer);
    void add(int scale, const CGCameraParameters &parameters) __asm__("FUN_08d12790");

private:
    int indexAfter(const CGCameraEntry &entry) const
    {
        int count = m_count;
        return upperBound(count > 0 ? &(*this)[0] : 0, count, entry, m_compare);
    }
    int insertSorted(const CGCameraEntry &entry) __asm__("FUN_08d12608");
};

#endif
