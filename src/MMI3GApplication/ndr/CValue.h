#ifndef CVALUE_H
#define CVALUE_H

#pragma interface

class CNdrLog {
public:
    ~CNdrLog();

    static CNdrLog &instance() __asm__("FUN_08f56f84");
    static void setCode(int code, int offset) __asm__("FUN_08f57148");
    static int write(int severity, const char *format, ...) __asm__("FUN_08f570cc");

    virtual void vf00();
};

struct CValueData {
    enum { HeaderSize = 8 };

    char *bytes() { return (char *)this + HeaderSize; }

    short m_type;
    unsigned short m_stamp;
    unsigned m_length;
};

class CValue {
public:
    enum Type { Empty, SByte, UByte, Int, Short, UShort, Long, ULong, Float, Array, Text, Record };

    CValue();
    CValue(const char *text);
    CValue(unsigned size, const void *data, int isImported);
    CValue(int type, unsigned short stamp, unsigned length, const void *data);
    CValue(unsigned count, unsigned elementSize);
    CValue(unsigned long value);
    CValue(long value);
    CValue(const CValue &other);
    virtual ~CValue();

    virtual unsigned get(unsigned size, void *data) const __asm__("FUN_08f51eac");
    virtual unsigned get(unsigned size, char *text) const __asm__("FUN_08f51ec0");
    virtual const CValueData *data() const __asm__("FUN_08f51ad2");
    virtual char *buffer() const __asm__("FUN_08f51ab0");
    virtual unsigned length() const __asm__("FUN_08f51ed4");
    virtual unsigned size() const __asm__("FUN_08f51ae2");
    virtual int type() const __asm__("FUN_08f51eec");
    virtual unsigned short stamp() const __asm__("FUN_08f51f04");
    virtual CValue member(unsigned key) const __asm__("FUN_08f527b0");
    virtual unsigned count() const __asm__("FUN_08f51f20");
    virtual void import(unsigned size, const void *data) __asm__("FUN_08f521ec");
    virtual void updateValue(unsigned size, const void *data) __asm__("FUN_08f52558");
    virtual void append(unsigned key, const CValue &value) __asm__("FUN_08f52fb4");
    virtual void reset(short type) __asm__("FUN_08f52f84");
    virtual void resize(unsigned length) __asm__("FUN_08f52e78");
    virtual unsigned fill(unsigned length, char value) __asm__("FUN_08f52df0");
    virtual unsigned setSByte(signed char value) __asm__("FUN_08f536d0");
    virtual unsigned setUByte(unsigned char value) __asm__("FUN_08f53690");
    virtual unsigned setShort(short value) __asm__("FUN_08f53650");
    virtual unsigned setUShort(unsigned short value) __asm__("FUN_08f53610");
    virtual unsigned setLong(long value) __asm__("FUN_08f53590");
    virtual unsigned setULong(unsigned long value) __asm__("FUN_08f53510");
    virtual unsigned setInt(int value) __asm__("FUN_08f534d0");
    virtual unsigned setFloat(float value) __asm__("FUN_08f53490");
    virtual unsigned setDouble(double value) __asm__("FUN_08f5344c");
    virtual unsigned setText(const char *text, unsigned length) __asm__("FUN_08f533b0");
    virtual unsigned setBytes(const void *data, unsigned length) __asm__("FUN_08f53370");
    virtual unsigned setAt(const CValue &value, unsigned index) __asm__("FUN_08f53110");
    virtual signed char toSByte() const __asm__("FUN_08f51b9c");
    virtual unsigned char toUByte() const __asm__("FUN_08f51bae");
    virtual short toShort() const __asm__("FUN_08f51bc0");
    virtual unsigned short toUShort() const __asm__("FUN_08f51bd2");
    virtual long toLong() const __asm__("FUN_08f51be4");
    virtual unsigned long toULong() const __asm__("FUN_08f51bf4");
    virtual int toBool() const __asm__("FUN_08f51c80");
    virtual float toFloat() const __asm__("FUN_08f51d14");
    virtual double toDouble() const __asm__("FUN_08f51dd8");
    virtual CValue at(unsigned index) const __asm__("FUN_08f528c0");
    virtual int isValid() const __asm__("FUN_08f522a8");
    virtual int isNumeric() const __asm__("FUN_08f522c2");
    virtual int isLessOrEqual(const CValue &other) const __asm__("FUN_08f52300");
    virtual int isGreaterOrEqual(const CValue &other) const __asm__("FUN_08f5242c");

    CValue &operator=(const CValue &other) __asm__("FUN_08f52240");
    CValue &addSByte(signed char value) __asm__("FUN_08f51f6c");
    CValue &addUByte(unsigned char value) __asm__("FUN_08f51fa4");
    CValue &addShort(short value) __asm__("FUN_08f51fdc");
    CValue &addUShort(unsigned short value) __asm__("FUN_08f52014");
    CValue &addLong(long value) __asm__("FUN_08f5204c");
    CValue &addULong(unsigned long value) __asm__("FUN_08f52084");
    CValue &addFloat(float value) __asm__("FUN_08f520bc");
    int increase(int amount, unsigned index) __asm__("FUN_08f529c8");
    void clearStamps() __asm__("FUN_08f52cc8");

private:
    unsigned read(unsigned size, void *data) const __asm__("FUN_08f51c04");
    unsigned doSet(short type, unsigned short stamp, unsigned length, const void *data) __asm__("FUN_08f520f4");
    void init(unsigned length) __asm__("FUN_08f526a0");
    void clearMemberStamps(int type, char *data, char *end) __asm__("FUN_08f52b68");
    void setStamp() __asm__("FUN_08f52da8");

    CValueData *m_data;
    unsigned long m_value;
    unsigned m_capacity;
};

inline int CValue::type() const
{
    return m_data ? m_data->m_type : 0;
}

#endif
