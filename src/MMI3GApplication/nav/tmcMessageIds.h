#ifndef TMCMESSAGEIDS_H
#define TMCMESSAGEIDS_H

#pragma interface

class CTmcIdCompare {
public:
    int compare(const int &a, const int &b) const { return a > b ? -1 : b > a ? 1 : 0; }
};

int tmcLowerBound(const int *first, int count, const int &value, const CTmcIdCompare &compare) __asm__("FUN_085adaa0");

class CTmcMessageIds {
public:
    CTmcMessageIds(int multi);
    ~CTmcMessageIds();
    int count() const { return m_count; }
    int insert(const int &id) __asm__("FUN_085adb2c");
    int indexOf(const int &id) const __asm__("FUN_085adb94");
    void remove(const int &id) __asm__("FUN_085aecb8");

private:
    int find(const int &id) const __asm__("FUN_085adaec");
    int &operator[](int index) __asm__("FUN_08073230");
    const int &operator[](int index) const __asm__("FUN_080a0610");
    void insert(int index, int count, const int *ids) __asm__("FUN_0806dee8");

    int m_count;
    int m_data[3];
    int m_multi;
};

#endif
