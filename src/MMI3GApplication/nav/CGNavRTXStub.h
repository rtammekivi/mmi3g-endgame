#ifndef CGNAVRTXSTUB_H
#define CGNAVRTXSTUB_H

#pragma interface

#include "CHBStub.h"
#include "CNavLocation.h"

struct CGNavRTXAttributeA {
    CGNavRTXAttributeA &operator=(const CGNavRTXAttributeA &other) __asm__("FUN_08d66e9c");
    int m_data[184];
};

struct CGNavRTXAttributeB {
    CGNavRTXAttributeB &operator=(const CGNavRTXAttributeB &other) __asm__("FUN_08164038");
    int m_data[23];
};

struct CGNavRTXAttributes {
    void setValue0(const int &value) { m_value0 = value; }
    void setValue4(const int &value) { m_value4 = value; }
    void setValue8(const int &value) { m_value8 = value; }
    void setValue12(const int &value) { m_value12 = value; }
    void setValue16(const int &value) { m_value16 = value; }
    void setAttribute20(const CGNavRTXAttributeA &attribute) { m_attribute20 = attribute; }
    void setValue756(const int &value) { m_value756 = value; }
    void setAttribute760(const CGNavRTXAttributeB &attribute) { m_attribute760 = attribute; }
    void setValue852(const int &value) { m_value852 = value; }
    void setValue856(const int &value) { m_value856 = value; }

    int m_value0;
    int m_value4;
    int m_value8;
    int m_value12;
    int m_value16;
    CGNavRTXAttributeA m_attribute20;
    int m_value756;
    CGNavRTXAttributeB m_attribute760;
    int m_value852;
    int m_value856;
};

class CGNavRTXMessage : public CHBStubMessage {
public:
    CGNavRTXAttributes m_data;
};

class CGNavRTXStub : public CHBStub {
public:
    void notify(unsigned id) __asm__("FUN_0817f78c");

private:
    CGNavRTXMessage *createMessage(const CHBStubClient &client) __asm__("FUN_0817f3fc");

    CGNavRTXAttributes m_data;
    int m_states[10];
};

#endif
