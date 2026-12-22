#ifndef CHBPARANUMBER_H
#define CHBPARANUMBER_H

#pragma interface

#include "CHBParameter.h"
#include "CHBParaNumberInfo.h"

class CHBParaNumber : public CHBParameter {
public:
    CHBParaNumber(CHBParaNumberType type);
    CHBParaNumber(signed char value);
    CHBParaNumber(signed char value, const CHBParaNumberInfo &info);
    CHBParaNumber(unsigned char value);
    CHBParaNumber(unsigned char value, const CHBParaNumberInfo &info);
    CHBParaNumber(short value, const CHBParaNumberInfo &info);
    CHBParaNumber(unsigned short value);
    CHBParaNumber(unsigned short value, const CHBParaNumberInfo &info);
    CHBParaNumber(int value);
    CHBParaNumber(int value, const CHBParaNumberInfo &info);
    CHBParaNumber(unsigned value);
    CHBParaNumber(unsigned value, const CHBParaNumberInfo &info);
    virtual ~CHBParaNumber();
    virtual int type();
    virtual int recover() __asm__("FUN_0809d964");
    virtual int writeToStream(CHBStream *stream) __asm__("FUN_0809d9d8");
    virtual int readFromStream(CHBStream *stream, int statusOnly) __asm__("FUN_0809daf0");
    virtual int validateStream(CHBStream *stream);
    virtual int isValidValue();
    virtual int size();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int set(signed char value) __asm__("FUN_0809d1c0");
    virtual int set(unsigned char value) __asm__("FUN_0809d088");
    virtual int set(unsigned short value) __asm__("FUN_0809d2f4");
    virtual int set(short value) __asm__("FUN_0809d42c");
    virtual int set(int value) __asm__("FUN_0809d674");
    virtual int set(unsigned value) __asm__("FUN_0809d558");
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual signed char getInt8() __asm__("FUN_0809d178");
    virtual unsigned char getUint8() __asm__("FUN_0809d03c");
    virtual unsigned short getUint16() __asm__("FUN_0809d2a8");
    virtual short getInt16() __asm__("FUN_0809d3e4");
    virtual int getInt32() __asm__("FUN_0809d630");
    virtual unsigned getUint32() __asm__("FUN_0809d514");

    void setLocked(int locked) __asm__("FUN_0809e362");
    int isInRange(int current) __asm__("FUN_0809d74c");
    unsigned char currentUint8() const { return m_current.m_uint8; }
    signed char currentInt8() const { return m_current.m_int8; }
    unsigned short currentUint16() const { return m_current.m_uint16; }
    short currentInt16() const { return m_current.m_int16; }
    unsigned currentUint32() const { return m_current.m_uint32; }
    int currentInt32() const { return m_current.m_int32; }
    void setError(int error) { m_error = error; }
    void resetErrorNotReady()
    {
        if (m_error == PARAMETER_BAD_POSITION)
            m_error = PARAMETER_OK;
    }

    const CHBParaNumberInfo *m_info;
    CHBParaNumberValue m_requested;
    CHBParaNumberValue m_current;
};

#endif
