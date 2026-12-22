#ifndef CMOSTMMEFUNCTIONS_H
#define CMOSTMMEFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange mmeFunction123Item1Range __asm__("d_09d7d008");
extern const CMostRange mmeFunction123Item2Range __asm__("d_09d7cff8");
extern const CMostRange mmeFunction124Item1Range __asm__("d_09d7cfe8");
extern const CMostRange mmeFunction125Item1Range __asm__("d_09d7cfd8");

class CMostMmeFunction116 : public CMostValueProperty {
public:
    CMostMmeFunction116();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostMmeFunction120 : public CMostPropertyCtl {
public:
    CMostMmeFunction120();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostMmeFunction122 : public CMostPropertyCtl {
public:
    CMostMmeFunction122();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostStringItem m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
};

class CMostMmeFunction123 : public CMostValueProperty {
public:
    CMostMmeFunction123();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
};

class CMostMmeFunction124 : public CMostValueProperty {
public:
    CMostMmeFunction124();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CHBParaTag m_item4;
    CHBParaTag m_item5;
};

class CMostMmeFunction125 : public CMostPropertyCtl {
public:
    CMostMmeFunction125();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
    CMostSource m_item6;
    CHBParaTag m_item7;
    CHBParaTag m_item8;
};

class CMostMmeFunction121 : public CMostPropertyCtl {
public:
    CMostMmeFunction121();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostStringItem m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
};

#endif
