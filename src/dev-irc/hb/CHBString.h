#ifndef CHBSTRING_H
#define CHBSTRING_H

#pragma interface

extern char hbEmptyString[] __asm__("d_08074e50");

class CHBStringIterator {
public:
    CHBStringIterator() : m_p(hbEmptyString + 17) {}
#ifdef CHBSTRING_IMPL
    explicit CHBStringIterator(const char *p) : m_p(p) {}
    friend class CHBString;
#endif
    ~CHBStringIterator() { m_p = hbEmptyString + 17; }
    CHBStringIterator &operator=(const CHBStringIterator &it)
    {
        m_p = it.m_p;
        return *this;
    }
    int operator!=(const CHBStringIterator &it) const { return m_p != it.m_p; }
    int operator==(const CHBStringIterator &it) const { return m_p == it.m_p; }
#ifdef CHBSTRING_IMPL
    int operator*() const __asm__("FUN_08067e18");
#else
    unsigned char operator*() const __asm__("FUN_08067e18");
#endif
    void advance(const CHBStringIterator &from, int n) __asm__("FUN_08067d00");

private:
    const char *m_p;
};

class CHBString {
public:
    CHBString() : m_p(hbEmptyString) {}
    CHBString(const char *s);
    CHBString(const CHBString &s);
#ifdef CHBSTRING_IMPL
    int vformat(char *buf, int size, const char *fmt, __builtin_va_list ap) __asm__("FUN_080681ac");
#endif
    ~CHBString();
    CHBString &operator=(const CHBString &s) __asm__("FUN_08044558");
    CHBString &operator=(const char *s) __asm__("FUN_08045ee8");
    CHBString &operator+=(const CHBString &s) __asm__("FUN_0806837c");
    CHBString &operator+=(const char *s) __asm__("FUN_080683e4");
    int format(const char *fmt, ...) __asm__("FUN_080682f4");
    CHBString &append(const char *s) __asm__("FUN_08047df8");
#ifdef CHBSTRING_IMPL
    int at(int i) const __asm__("FUN_08067e9c");
#else
    char at(int i) const __asm__("FUN_08067e9c");
#endif
    bool operator==(const CHBString &s) const __asm__("FUN_08047e20");
    bool operator!=(const CHBString &s) const __asm__("FUN_0804459c");
    const char *c_str() const { return m_p + 17; }
    int length() const { return *(int *)(m_p + 12); }
    int size() const { return *(int *)(m_p + 8); }
    int bufferSize() const { return size() + 1; }
    bool isEmpty() const { return length() == 0; }
    CHBStringIterator begin() const __asm__("FUN_08067d86");
    void reserve(unsigned n)
    {
        if (*(unsigned *)(m_p + 4) < n)
            grow(1, n);
    }
    void grow(int keep, unsigned n) __asm__("FUN_08067f64");
    void release() __asm__("FUN_08067d9c");
    void assign(const char *s, unsigned size) __asm__("FUN_0806804c");

private:
    char *m_p;
};

class CHBFormatString {
public:
    CHBFormatString(const char *fmt, ...);
    ~CHBFormatString();
    const char *c_str() const __asm__("FUN_08067e8a");

private:
    char m_buf[256];
};

#endif
