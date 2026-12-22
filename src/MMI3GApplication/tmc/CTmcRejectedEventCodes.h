#ifndef CTMCREJECTEDEVENTCODES_H
#define CTMCREJECTEDEVENTCODES_H

#pragma interface

class CTmcEventCodeList {
public:
    CTmcEventCodeList(int ordered);
    ~CTmcEventCodeList();
    int count() const { return m_count; }
    int &operator[](int index) __asm__("FUN_080dd914");
    int index(const int &code) const __asm__("FUN_080dd9b4");
    int insert(const int &code) __asm__("FUN_080dda00");
    void remove(int first, int last) __asm__("FUN_080dda68");

private:
    int m_count;
    int m_capacity;
    int *m_data;
    int m_growth;
    int m_ordered;
    int m_reserved;
};

class CTmcRejectedEventCodes : public CTmcEventCodeList {
public:
    static CTmcRejectedEventCodes *instance() __asm__("FUN_0855b984");
    CTmcEventCodeList *codes() __asm__("FUN_0855ad60");

private:
    CTmcRejectedEventCodes();
};

#endif
