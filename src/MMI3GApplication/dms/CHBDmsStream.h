#ifndef CHBDMSSTREAM_H
#define CHBDMSSTREAM_H

#pragma interface

#include "CHBString.h"

class CHBDmsStreamable {
public:
    virtual ~CHBDmsStreamable();
    virtual int isEqual(const CHBDmsStreamable &other) const;
    virtual void retain();
    virtual void release();
    virtual CHBDmsStreamable *clone() const;
    virtual unsigned typeId() const;
};

class CHBDmsInputStream {
public:
    virtual ~CHBDmsInputStream();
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
    virtual int read(int size, char **data);
    virtual int read(CHBDmsStreamable *&object);
    virtual int size() const;
    virtual int atEnd() const;
};

class CHBDmsOutputStream {
public:
    virtual ~CHBDmsOutputStream();
    virtual int write(char value);
    virtual int write(unsigned char value);
    virtual int write(short value);
    virtual int write(unsigned short value);
    virtual int write(int value);
    virtual int write(unsigned value);
    virtual int write(long long value);
    virtual int write(unsigned long long value);
    virtual int write(float value);
    virtual int write(double value);
    virtual int write(int size, const void *data);
    virtual int write(const CHBString &value);
    virtual int write(const CHBDmsStreamable *object, int isShared = 0);
};

#endif
