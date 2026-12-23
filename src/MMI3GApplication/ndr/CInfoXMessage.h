#ifndef MMI3GAPPLICATION_CINFOXMESSAGE_H
#define MMI3GAPPLICATION_CINFOXMESSAGE_H

#pragma interface

#include "CValue.h"

class CInfoXMessage {
public:
    CInfoXMessage();
    CInfoXMessage(int id, int type);
    CInfoXMessage(int id, int type, const CValue &value);
    CInfoXMessage(const CInfoXMessage &message);
    virtual ~CInfoXMessage();
    virtual int id() const __asm__("FUN_08f51588");
    virtual void setId(int id) __asm__("FUN_08f51598");
    virtual int type() const __asm__("FUN_08f515a8");
    virtual void setType(int type) __asm__("FUN_08f515b8");
    virtual unsigned index() const __asm__("FUN_08f515c8");
    virtual void setIndex(unsigned index) __asm__("FUN_08f515d8");
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual unsigned long toULong() const __asm__("FUN_08f516d8");
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual const CValue &value() const __asm__("FUN_08f517f8");
    virtual CValue &value() __asm__("FUN_08f5180a");
    virtual CInfoXMessage &operator=(const CValue &value) __asm__("FUN_08f51894");
    virtual CInfoXMessage &operator=(const CInfoXMessage &message) __asm__("FUN_08f5181c");
    virtual int isTyped() const __asm__("FUN_08f518ac");
    virtual int isValid() const __asm__("FUN_08f518c4");

private:
    int m_id;
    int m_type;
    unsigned m_index;
    CValue m_value;
};

class CInfoXStream {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void transfer(const void *data, unsigned length);
};

class CInfoXOutput : public CInfoXStream {
};

class CInfoXInput : public CInfoXStream {
};

CInfoXOutput &operator<<(CInfoXOutput &stream, const CValue &value) __asm__("FUN_08f518dc");
CInfoXOutput &operator<<(CInfoXOutput &stream, const CInfoXMessage &message) __asm__("FUN_08f5191c");
CInfoXInput &operator>>(CInfoXInput &stream, CValue &value) __asm__("FUN_08f51998");
CInfoXInput &operator>>(CInfoXInput &stream, CInfoXMessage &message) __asm__("FUN_08f51a28");

#endif
