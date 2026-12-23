#ifndef CHBSTRING_H
#define CHBSTRING_H

#pragma interface

extern char hbEmptyString[] __asm__("d_0807f608");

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
    void advance(const CHBStringIterator &from, int n) __asm__("FUN_0804fc5c");
    CHBStringIterator &operator++()
    {
        advance(*this, 1);
        return *this;
    }

private:
    const char *m_p;
};

class CHBString {
public:
    CHBString() : m_p(hbEmptyString) {}
    CHBString(const char *s);
    CHBString(const CHBString &s);
    CHBString(const CHBStringIterator &from, const CHBStringIterator &to);
#if defined(CHBSTRING_IMPL) || defined(CHBSTRING_CAPACITY_CTOR)
    explicit CHBString(unsigned size);
#endif
#ifdef CHBSTRING_IMPL
    CHBStringIterator find(CHBStringIterator from, const CHBString &s, int dir) const __asm__("FUN_0804fd60");
    int vformat(char *buf, int size, const char *fmt, __builtin_va_list ap) __asm__("FUN_08050170");
    explicit CHBString(const unsigned *text);
    void unshare();
#endif
    ~CHBString();
    CHBString &operator=(const CHBString &s) __asm__("FUN_080457b0");
    CHBString &operator=(const char *s) __asm__("FUN_080457f4");
    CHBString &operator+=(const CHBString &s) __asm__("FUN_080503c0");
    CHBString &operator+=(const char *s) __asm__("FUN_08050428");
    int format(const char *fmt, ...) __asm__("FUN_080502b8");
    CHBString &append(const CHBString &s) __asm__("FUN_08045830");
    CHBString &append(const char *s) __asm__("FUN_08045858");
    CHBString left(int n) const;
    CHBString left(const CHBStringIterator &to) const __asm__("FUN_080505c8");
    CHBString mid(const CHBStringIterator &from) const __asm__("FUN_08050518");
    bool operator==(const CHBString &s) const __asm__("FUN_08049104");
    const char *c_str() const { return m_p + 17; }
    int length() const { return *(int *)(m_p + 12); }
    int size() const { return *(int *)(m_p + 8); }
    bool isEmpty() const { return length() == 0; }
    bool isNull() const { return m_p == hbEmptyString; }
    CHBStringIterator end() const __asm__("FUN_0804575c");
    CHBStringIterator find(const CHBString &s) const __asm__("FUN_0804572c");
    void reserve(unsigned n)
    {
        if (*(unsigned *)(m_p + 4) < n)
            grow(1, n);
    }
    void grow(int keep, unsigned n) __asm__("FUN_0804fe9c");
    void truncate(int n) __asm__("FUN_08050340");
    void release() __asm__("FUN_0804fce4");
    void assign(const char *s, unsigned size) __asm__("FUN_0804ff84");

private:
    char *m_p;
};

class CHBFormatString {
public:
    CHBFormatString(const char *fmt, ...);
    ~CHBFormatString();
    const char *c_str() const __asm__("FUN_0804932a");

private:
    char m_buf[256];
};

CHBString operator+(const CHBString &a, const CHBString &b) __asm__("FUN_08045778");

#endif
