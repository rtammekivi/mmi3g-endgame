#ifndef CHBXIMSTREAMS_H
#define CHBXIMSTREAMS_H

#pragma interface

class CHBBitmapStream {
public:
    CHBBitmapStream();
    virtual ~CHBBitmapStream();
};

class CHBColorStream : public CHBBitmapStream {
public:
    CHBColorStream();
    virtual ~CHBColorStream();
    virtual void skip(unsigned count) = 0;
    virtual void read(unsigned *out, unsigned count) = 0;
};

class CHBAlphaStream : public CHBBitmapStream {
public:
    CHBAlphaStream();
    virtual ~CHBAlphaStream();
    virtual void skip(unsigned count) = 0;
    virtual void read(unsigned *out, unsigned count, unsigned opaque) = 0;
};

class CHBMaskedAlphaStream : public CHBAlphaStream {
public:
    CHBMaskedAlphaStream(CHBAlphaStream *mask);
    virtual ~CHBMaskedAlphaStream();
    virtual void skip(unsigned count) __asm__("FUN_09244074");
    virtual void read(unsigned *out, unsigned count, unsigned opaque) __asm__("FUN_09244058");

    CHBAlphaStream *m_mask;
};

class CHBMaskOnlyAlphaStream : public CHBMaskedAlphaStream {
public:
    CHBMaskOnlyAlphaStream(CHBAlphaStream *mask);
    virtual ~CHBMaskOnlyAlphaStream();
    virtual void read(unsigned *out, unsigned count, unsigned opaque) __asm__("FUN_09245410");
};

class CHBNibbleAlphaStream : public CHBMaskedAlphaStream {
public:
    CHBNibbleAlphaStream(CHBAlphaStream *mask);
    virtual ~CHBNibbleAlphaStream();

    bool hasPending() const { return m_pending >= 0; }

    int m_pending;
};

enum { XIM_RUN_NONE = 0, XIM_RUN_REPEATED = 1, XIM_RUN_LITERAL = 2 };

template <class T>
class CHBXimRun {
public:
    CHBXimRun(const T *data) : m_state(XIM_RUN_NONE), m_count(0), m_value(0), m_next(data), m_data(data) {}
    int next();
    void skip(unsigned count);
    unsigned take() __asm__("FUN_09243e38");
    unsigned count()
    {
        next();
        return m_count;
    }
    T value() const { return m_value; }
    const T *data() const { return m_data; }

    int m_state;
    unsigned m_count;
    T m_value;
    const T *m_next;
    const T *m_data;

private:
    void set(int state, unsigned count, T value)
    {
        m_state = state;
        m_count = count;
        m_value = value;
    }
};

template <class T>
class CHBXimColorStream : public CHBColorStream {
public:
    CHBXimColorStream(const T *data);
    virtual ~CHBXimColorStream();
    virtual void skip(unsigned count);
    virtual void read(unsigned *out, unsigned count);

    CHBXimRun<T> m_run;
};

class CHBXimAlphaStream : public CHBMaskedAlphaStream {
public:
    CHBXimAlphaStream(const unsigned char *data, CHBAlphaStream *mask);
    virtual ~CHBXimAlphaStream();
    virtual void skip(unsigned count);
    virtual void read(unsigned *out, unsigned count, unsigned opaque) __asm__("FUN_09243994");

    CHBXimRun<unsigned char> m_run;
};

class CHBXimNibbleAlphaStream : public CHBNibbleAlphaStream {
public:
    CHBXimNibbleAlphaStream(const unsigned char *data, CHBAlphaStream *mask);
    virtual ~CHBXimNibbleAlphaStream();
    virtual void skip(unsigned count) __asm__("FUN_09243e88");
    virtual void read(unsigned *out, unsigned count, unsigned opaque) __asm__("FUN_09243d18");

    CHBXimRun<unsigned char> m_run;

private:
    unsigned fill(unsigned *out, unsigned count, unsigned opaque, unsigned bytes, unsigned packed) __asm__("FUN_09243a90");
    unsigned unpack(unsigned *out, unsigned count, unsigned opaque, unsigned bytes, const unsigned char *data)
        __asm__("FUN_09243b2c");
};

#endif
