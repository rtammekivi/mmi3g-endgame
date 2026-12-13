#ifndef NDR_CVALUE_H
#define NDR_CVALUE_H

#pragma interface

struct CValueHeader {
    short type;
    unsigned short sub;
    unsigned size;
};

class CValue {
public:
    CValue() __asm__("FUN_08048910");
    CValue(const char *s) __asm__("FUN_08048254");
    CValue(int v) __asm__("FUN_080484b4");
    CValue(bool v) __asm__("FUN_080486b4");
    virtual ~CValue();
    virtual int get(unsigned n, void *buf) __asm__("FUN_08046dcc");
    virtual int get2(unsigned n, void *buf) __asm__("FUN_08046de0");
    virtual CValueHeader *header() __asm__("FUN_080469f2");
    virtual void *payload() __asm__("FUN_080469d0");
    virtual int size() __asm__("FUN_08046df4");
    virtual unsigned totalSize() __asm__("FUN_08046a02");
    virtual int type() __asm__("FUN_08046e0c");
    virtual unsigned subType() __asm__("FUN_08046e24");
    virtual CValue member(int key) __asm__("FUN_080477b8");
    virtual int toInt() __asm__("FUN_08046e40");
    virtual void setRaw(unsigned n, const void *buf) __asm__("FUN_080471f4");
    virtual void update(unsigned n, const void *data) __asm__("FUN_08047560");
    virtual void append(int key, const CValue &v) __asm__("FUN_08047e18");
    virtual void setType(short type) __asm__("FUN_08047de8");
    virtual void resize(unsigned n) __asm__("FUN_08047cdc");
    virtual unsigned fill(unsigned n, char c) __asm__("FUN_08047c54");
    virtual int putBool(bool v) __asm__("FUN_08048674");
    virtual int putUChar(unsigned char v) __asm__("FUN_080485f4");
    virtual int putShort(short v) __asm__("FUN_08048574");
    virtual int putUShort(unsigned short v) __asm__("FUN_080484f4");
    virtual int putInt(int v) __asm__("FUN_08048474");
    virtual int putUInt(unsigned v) __asm__("FUN_080483f4");
    virtual int setLong(long v) __asm__("FUN_08048374");
    virtual int putFloat(float v) __asm__("FUN_080482f4");
    virtual int putDouble(double v) __asm__("FUN_080482b0");
#ifdef CVALUE_IMPL
    virtual int setBytes(const void *buf, int n) __asm__("FUN_08048214");
#else
    virtual void setBytes(const void *buf, int n) __asm__("FUN_08048214");
#endif
    virtual int setData(const void *buf, int n) __asm__("FUN_080481d4");
    virtual int setElement(const CValue *v, unsigned i) __asm__("FUN_08047f74");
    virtual signed char asChar() __asm__("FUN_08046abc");
    virtual unsigned char asUChar() __asm__("FUN_08046ace");
    virtual short asShort() __asm__("FUN_08046ae0");
    virtual unsigned short asUShort() __asm__("FUN_08046af2");
    virtual int asInt() __asm__("FUN_08046b04");
    virtual unsigned asUInt() __asm__("FUN_08046b14");
    virtual bool asBool() __asm__("FUN_08046ba0");
    virtual float asFloat() __asm__("FUN_08046c34");
    virtual double asDouble() __asm__("FUN_08046cf8");
    virtual CValue at(unsigned i) __asm__("FUN_080478c8");
    virtual int isValid() __asm__("FUN_080472b0");
    virtual int isNumeric() __asm__("FUN_080472ca");
    virtual int equals(const CValue &v) __asm__("FUN_08047308");
    virtual int greater(const CValue &v) __asm__("FUN_08047434");
    virtual int add(int delta, unsigned idx) __asm__("FUN_080479e0");
    CValue &operator=(const CValue &v) __asm__("FUN_08047248");
    void setInt(int v) __asm__("FUN_08046f34");
    CValue &assign(int v) __asm__("FUN_08046f34");
    CValue &assign(unsigned short v) __asm__("FUN_08046f6c");
    CValue &assign(unsigned char v) __asm__("FUN_08046ec4");
    CValue &assign(long v) __asm__("FUN_08046efc");
    CValue &assignChar(signed char v) __asm__("FUN_08046e8c");
    CValue &assignFloat(float v) __asm__("FUN_08047014");
    void setUShort(unsigned short v) __asm__("FUN_08046f6c");
    unsigned char ucharValue() const __asm__("FUN_08047062");
    int intValue() const __asm__("FUN_080470ba");
    CValue &fix(int n) __asm__("FUN_08046fa4");
    int isTrue() const __asm__("FUN_080470d0");

    unsigned getBytes(unsigned n, void *buf) __asm__("FUN_08046b24");

    CValue(const CValue &v) __asm__("FUN_08047778");
    CValue(unsigned count, unsigned size) __asm__("FUN_080487c0");
    CValue(long v) __asm__("FUN_080483b4");
#ifdef CVALUE_IMPL
    CValue(int type, unsigned sub, unsigned size, const void *data) __asm__("FUN_08047728");
    CValue(int type, unsigned size, const void *data) __asm__("FUN_08048760");
    CValue(float v) __asm__("FUN_08048334");
    CValue(unsigned v) __asm__("FUN_08048434");
    CValue(unsigned short v) __asm__("FUN_08048534");
    CValue(short v) __asm__("FUN_080485b4");
    CValue(unsigned char v) __asm__("FUN_08048634");
    CValue &assign(bool v) __asm__("FUN_08046e8c");
    CValue &assign(short v) __asm__("FUN_08046f34");
    CValue &assign(unsigned v) __asm__("FUN_08046fdc");
    CValue &assign(float v) __asm__("FUN_08047014");
    CValue &operator=(const char *s) __asm__("FUN_080486f4");
#endif
    CValue(unsigned n, const void *data, int raw) __asm__("FUN_08048894");
    CValue &assignInt(int v) __asm__("FUN_08046fa4");
    CValue &assignUInt(unsigned v) __asm__("FUN_08046fdc");
    signed char charValue() __asm__("FUN_0804704c");
    bool boolValue() __asm__("FUN_08047078");
    short shortValue() __asm__("FUN_0804708e");
    unsigned short ushortValue() __asm__("FUN_080470a4");
    float floatValue() __asm__("FUN_080470e6");
    int scalar() __asm__("FUN_080479d0");
    int doSet(short type, unsigned sub, unsigned size, const void *data) __asm__("FUN_080470fc");
    void init(unsigned n) __asm__("FUN_080476a8");
    void touch() __asm__("FUN_08047c0c");

    CValueHeader *mHdr;
    int mValue;
    int m12;
};

#endif
