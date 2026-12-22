#ifndef CHBDMSBASESTREAM_H
#define CHBDMSBASESTREAM_H

#pragma interface

#include "CHBBinaryData.h"
#include "CHBDmsStream.h"

class CHBDmsBaseStream : public CHBDmsInputStream, public CHBDmsOutputStream {
public:
    CHBDmsBaseStream(unsigned capacity, unsigned increment);
    virtual ~CHBDmsBaseStream();
    virtual int read(char &value);
    virtual int read(unsigned char &value);
    virtual int read(CHBString &value);
    virtual int read(short &value);
    virtual int read(unsigned short &value);
    virtual int read(int &value);
    virtual int read(unsigned &value);
    virtual int read(int length, CHBString &value);
    virtual int read(long long &value);
    virtual int read(unsigned long long &value);
    virtual int read(float &value);
    virtual int read(double &value);
    virtual int read(int size, char **data) __asm__("FUN_0832b7fc");
    virtual int read(CHBDmsStreamable *&object);
    virtual int size() const;
    virtual int atEnd() const;
    virtual int write(char value);
    virtual int write(unsigned char value) __asm__("FUN_0832b8a0");
    virtual int write(short value);
    virtual int write(unsigned short value);
    virtual int write(int value);
    virtual int write(unsigned value);
    virtual int write(long long value);
    virtual int write(unsigned long long value);
    virtual int write(float value) __asm__("FUN_0832b9e8");
    virtual int write(double value) __asm__("FUN_0832ba14");
    virtual int write(int size, const void *data) __asm__("FUN_0832ba44");
    virtual int write(const CHBString &value) __asm__("FUN_0832ba9c");
    virtual int write(const CHBDmsStreamable *object, int isShared = 0);
    virtual int readObject(CHBDmsStreamable *&object);
    virtual int writeObject(const CHBDmsStreamable *object) __asm__("FUN_0832bb84");
    unsigned length() const __asm__("FUN_0832b698");
    const char *data() const __asm__("FUN_0832bb1c");
    int peek(char &value, int &position) const __asm__("FUN_0832bbd8");
    int peek(short &value, int &position) const __asm__("FUN_0832bc1c");
    int stringLength(int &length, int isWide) const __asm__("FUN_0832bc70");
    int readString(CHBString &value, int length) __asm__("FUN_0832bd14");

private:
    int m_size;
    CHBBinaryBuilder m_builder;
    int m_position;
    CHBString m_name;
};

int writeStreamable(CHBDmsOutputStream *stream, const CHBDmsStreamable *object) __asm__("FUN_08334360");

#endif
