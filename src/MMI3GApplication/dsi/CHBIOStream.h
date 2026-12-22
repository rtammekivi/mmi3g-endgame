#ifndef CHBIOSTREAM_H
#define CHBIOSTREAM_H

#pragma interface

class CHBInputStream {
public:
    virtual ~CHBInputStream();
    virtual void i2();
    virtual void i3();
    virtual void i4();
    virtual int read(void *data, int size);
};

class CHBOutputStream {
public:
    virtual ~CHBOutputStream();
    virtual void o2();
    virtual void o3();
    virtual void o4();
    virtual int write(const void *data, unsigned size);
};

class CHBIOStream : public CHBInputStream, public CHBOutputStream {
};

class CHBMemoryStream : public CHBIOStream {
public:
    CHBMemoryStream(int size);
    virtual ~CHBMemoryStream();
    const char *data() const __asm__("FUN_0807d964");
    int size() const { return m_size; }
    void rewind() { m_readPos = 0; }

private:
    char *m_data;
    int m_capacity;
    int m_size;
    int m_readPos;
};

#endif
