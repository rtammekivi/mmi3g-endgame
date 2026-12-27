#ifndef CMOSTTELEPHONEFUNCTIONS_H
#define CMOSTTELEPHONEFUNCTIONS_H

#pragma interface

#include "CMostValueProperty.h"

extern const CMostRange telephoneFunction103Item1Range __asm__("d_09d7d578");
extern const CMostRange telephoneFunction110Item1Range __asm__("d_09d7d568");
extern const CMostRange telephoneFunction200Item1Range __asm__("d_09d7d558");
extern const CMostRange telephoneFunction201Item1Range __asm__("d_09d7d548");
extern const CMostRange telephoneFunction202Item1Range __asm__("d_09d7d538");
extern const CMostRange telephoneFunction262Item1Range __asm__("d_09d7d508");
extern const CMostRange telephoneFunction262Item2Range __asm__("d_09d7d4f8");
extern const CMostRange telephoneFunction262Item3Range __asm__("d_09d7d4e8");
extern const CMostRange telephoneFunction262Item4Range __asm__("d_09d7d4d8");
extern const CMostRange telephoneFunction264Item1Range __asm__("d_09d7d4c8");
extern const CMostRange telephoneFunction264Item2Range __asm__("d_09d7d4b8");
extern const CMostRange telephoneFunction264Item3Range __asm__("d_09d7d4a8");
extern const CMostRange telephoneFunction402Item1Range __asm__("d_09d7d498");
extern const CMostRange telephoneFunction402Item2Range __asm__("d_09d7d488");
extern const CMostRange telephoneFunction403Item1Range __asm__("d_09d7d478");
extern const CMostRange telephoneFunction403Item2Range __asm__("d_09d7d468");
extern const CMostRange telephoneFunction404Item1Range __asm__("d_09d7d458");
extern const CMostRange telephoneFunction404Item2Range __asm__("d_09d7d448");
extern const CMostRange telephoneFunction501Item1Range __asm__("d_09d7d318");
extern const CMostRange telephoneFunction502Item1Range __asm__("d_09d7d308");
extern const CMostRange telephoneFunction503Item1Range __asm__("d_09d7d2f8");
extern const CMostRange telephoneFunction600Item1Range __asm__("d_09d7d258");
extern const CMostRange telephoneFunction600Item2Range __asm__("d_09d7d248");
extern const CMostRange telephoneFunction603Item1Range __asm__("d_09d7d238");
extern const CMostRange telephoneFunction603Item2Range __asm__("d_09d7d228");
extern const CMostRange telephoneFunction603Item3Range __asm__("d_09d7d218");
extern const CMostRange telephoneFunction604Item1Range __asm__("d_09d7d208");
extern const CMostRange telephoneFunction604Item2Range __asm__("d_09d7d1f8");
extern const CMostRange telephoneFunctionC51Item1Range __asm__("d_09d7d128");
extern const CMostRange telephoneFunctionC51Item2Range __asm__("d_09d7d118");

class CMostTelephoneFunction103 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction103();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunction110 : public CMostValueProperty {
public:
    CMostTelephoneFunction110();
    virtual void p0();

private:
    CMostSource m_item1;
    CMostStringItem m_item2;
    CMostSource m_item3;
};

class CMostTelephoneFunction111 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction111();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostStringItem m_item2;
    CMostSource m_item3;
};

class CMostTelephoneFunction112 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction112();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction114 : public CMostValueProperty {
public:
    CMostTelephoneFunction114();
    virtual void p0();

private:
    CHBParaString m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunction115 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction115();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
};

class CMostTelephoneFunction200 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction200();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
};

class CMostTelephoneFunction201 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction201();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
    CHBParaString m_item3;
};

class CMostTelephoneFunction202 : public CMostTextProperty {
public:
    CMostTelephoneFunction202();
    virtual void p0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction250 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction250();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
};

class CMostTelephoneFunction251 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction251();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction252 : public CMostTextProperty {
public:
    CMostTelephoneFunction252();
    virtual void p0();

private:
    CHBParaString m_item1;
};

class CMostTelephoneFunction255 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction255();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction262 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction262();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
    CMostSource m_item2;
    CHBParaString m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
    CMostSource m_item6;
};

class CMostTelephoneFunction263 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction263();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_item1;
};

class CMostTelephoneFunction264 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction264();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
    CHBParaString m_item2;
    CMostSource m_item3;
    CMostSource m_item4;
    CMostSource m_item5;
};

class CMostTelephoneFunction402 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction402();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunction403 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction403();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunction404 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction404();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunction422 : public CMostTextProperty {
public:
    CMostTelephoneFunction422();
    virtual void p0();

private:
    CHBParaString m_item1;
};

class CMostTelephoneFunction428 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction428();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_item1;
};

class CMostTelephoneFunction441 : public CMostTextProperty {
public:
    CMostTelephoneFunction441();
    virtual void p0();

private:
    CHBParaString m_item1;
};

class CMostTelephoneFunction442 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction442();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction443 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction443();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_item1;
};

class CMostTelephoneFunction501 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction501();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CHBParaString m_item2;
    CHBParaString m_item3;
    CHBParaString m_item4;
    CHBParaString m_item5;
    CHBParaString m_item6;
    CHBParaString m_item7;
    CHBParaTag m_item8;
};

class CMostTelephoneFunction502 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction502();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
    CMostSource m_item2;
    CHBParaString m_item3;
    CHBParaBool m_item4;
    CHBParaBool m_item5;
    CHBParaString m_item6;
    CHBParaString m_item7;
    CHBParaString m_item8;
};

class CMostTelephoneFunction503 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction503();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_item1;
    CHBParaBool m_item2;
    CMostSource m_item3;
    CHBParaString m_item4;
    CHBParaBool m_item5;
    CHBParaString m_item6;
    CHBParaString m_item7;
};

class CMostTelephoneFunction504 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction504();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_item1;
    CHBParaString m_item2;
};

class CMostTelephoneFunction506 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction506();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
    CHBParaTag m_item2;
};

class CMostTelephoneFunction507 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction507();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_item1;
};

class CMostTelephoneFunction521 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction521();
    virtual void p0();
    virtual void c0();

private:
    CMostStringItem m_item1;
    CHBParaString m_item2;
    CHBParaString m_item3;
    CHBParaString m_item4;
    CHBParaTag m_item5;
};

class CMostTelephoneFunction522 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction522();
    virtual void p0();
    virtual void c0();

private:
    CHBParaString m_item1;
    CMostStringItem m_item2;
};

class CMostTelephoneFunction559 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction559();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction560 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction560();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
};

class CMostTelephoneFunction600 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction600();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
    CMostSource m_item2;
    CMostULongItem m_item3;
    CMostSource m_item4;
    CHBParaString m_item5;
    CHBParaBool m_item6;
    CHBParaBool m_item7;
    CMostSource m_item8;
};

class CMostTelephoneFunction601 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction601();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction602 : public CMostPropertyCtl {
public:
    CMostTelephoneFunction602();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
};

class CMostTelephoneFunction603 : public CMostValueProperty {
public:
    CMostTelephoneFunction603();
    virtual void p0();

private:
    CHBParaBool m_item1;
    CMostSource m_item2;
    CMostSource m_item3;
    CHBParaBool m_item4;
    CHBParaBool m_item5;
    CMostSource m_item6;
};

class CMostTelephoneFunction604 : public CMostValueProperty {
public:
    CMostTelephoneFunction604();
    virtual void p0();

private:
    CHBParaBool m_item1;
    CMostSource m_item2;
    CMostULongItem m_item3;
    CMostSource m_item4;
    CHBParaBool m_item5;
    CHBParaBool m_item6;
    CMostSource m_item7;
};

class CMostTelephoneFunctionC02 : public CMostPropertyCtl {
public:
    CMostTelephoneFunctionC02();
    virtual void p0();
    virtual void c0();

private:
    CHBParaBool m_item1;
};

class CMostTelephoneFunctionC08 : public CMostPropertyCtl {
public:
    CMostTelephoneFunctionC08();
    virtual void p0();
    virtual void c0();

private:
    CHBParaTag m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunctionC51 : public CMostPropertyCtl {
public:
    CMostTelephoneFunctionC51();
    virtual void p0();
    virtual void c0();

private:
    CMostSource m_item1;
    CMostSource m_item2;
};

class CMostTelephoneFunctionC55 : public CMostPropertyCtl {
public:
    CMostTelephoneFunctionC55();
    virtual void p0();
    virtual void c0();
};

class CMostTelephoneFunctionF00 : public CMostValueProperty {
public:
    CMostTelephoneFunctionF00();
    virtual void p0();

private:
    CHBParaString m_item1;
};

#endif
