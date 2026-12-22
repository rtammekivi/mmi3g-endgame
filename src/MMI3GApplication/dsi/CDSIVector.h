#ifndef CDSIVECTOR_H
#define CDSIVECTOR_H

#include "CHBString.h"

#pragma interface

class CDSIError {
public:
    int get() __asm__("FUN_086fb6d4");
    void set(int error) __asm__("FUN_086fb7b4");
    void clear() __asm__("FUN_086fb854");
    void registerThread(const char *name) __asm__("FUN_086fb8f0");
};

extern CDSIError g_dsiError __asm__("d_09cf5e04");

struct CDSIFloat {
    CDSIFloat(float value) : m_value(value) { swap(); }
    void swap() __asm__("FUN_086ff908");
    short high() const { return ((const short *)&m_value)[0]; }
    short low() const { return ((const short *)&m_value)[1]; }

private:
    float m_value;
    int m_4;
};

class CDSIVector {
public:
    CDSIVector(int size, int growable);
    virtual ~CDSIVector();
    void grow(int size) __asm__("FUN_086fff0c");
    void encodeInt32(int value) __asm__("FUN_0870018c");
    void encodeInt16(short value) __asm__("FUN_08700200");
    void encodeInt8(signed char value) __asm__("FUN_087002b8");
    void encodeBool(bool value) __asm__("FUN_08700344");
    void encodeByteArray(const void *data, int size) __asm__("FUN_087005f8");
    void encodeUnusedByteArray(int size, int fill, int value) __asm__("FUN_08700728");
    int getInt32(int pos) const __asm__("FUN_087004c0");
    long long getInt64(int pos) const __asm__("FUN_08700520");
    short getInt16(int pos) const __asm__("FUN_08700474");
    signed char getInt8(int pos) const __asm__("FUN_08700438");
    void encodeInt64(long long value) __asm__("FUN_087000d4");
    void encodeFloat(float value) __asm__("FUN_0870025c");
    void encodeString(const CHBString &value) __asm__("FUN_08700698");
    void clear() __asm__("FUN_087005e4");
    bool isIncomplete() const __asm__("FUN_087015cc");
    int capacity() const __asm__("FUN_087003bc");
    const unsigned char *data() const __asm__("FUN_08700418");
    int pos() const __asm__("FUN_08700428");
    int mark() const __asm__("FUN_086ff920");
    void seek(int pos) __asm__("FUN_086ff930");
    CHBString toString(bool brackets, bool newlines) const __asm__("FUN_087007d4");

protected:
    int m_4;
    int m_size;
    int m_pos;
    unsigned char *m_data;
    int m_20;
};

#endif
