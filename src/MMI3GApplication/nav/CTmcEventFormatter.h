#ifndef CTMCEVENTFORMATTER_H
#define CTMCEVENTFORMATTER_H

#pragma interface
#include "tmcEvents.h"

class CTmcEventTextCompare {
public:
    int operator()(const CTmcEventText &a, const CTmcEventText &b) const __asm__("FUN_085b0368");
};

class CTmcEventTextList {
public:
    int find(const CTmcEventText &text) const __asm__("FUN_085b0420");
    int insert(CTmcEventText *text) __asm__("FUN_085b0744");
    CTmcEventText *const &operator[](int index) const __asm__("FUN_0807193c");

private:
    int m_data[6];
};

class CTmcEventFormatter {
public:
    virtual ~CTmcEventFormatter();
    CTmcEventText format(const CTmcEvent *event) const __asm__("FUN_085bbfa8");

private:
    void addTexts() __asm__("FUN_085b07c4");
    int indexOf(int code) const;

    CTmcEventTextList m_texts;
};

#endif
