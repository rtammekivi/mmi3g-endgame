#ifndef CMOSTPHONEBOOKFUNCTIONS_H
#define CMOSTPHONEBOOKFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange phonebookFunctionD00Item1Range __asm__("d_09d7d068");
extern const CMostRange phonebookFunctionD00Item2Range __asm__("d_09d7d058");

class CMostPhonebookFunction93 : public CMostPropertyCtl {
public:
    CMostPhonebookFunction93();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CHBParaTag m_item2;
    CHBParaTag m_item3;
    CHBParaString m_item4;
};

class CMostPhonebookFunctionD00 : public CMostValueProperty {
public:
    CMostPhonebookFunctionD00();
    virtual void p0();

private:
    CHBParaTag m_item1;
    CHBParaTag m_item2;
    CHBParaTag m_item3;
    CMostSource m_item4;
};

#endif
