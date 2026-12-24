#ifndef CHBSTRING_H
#define CHBSTRING_H

#pragma interface

#ifdef CHBSTRING_INLINE_COMPARE_ASSIGN
extern "C" int strcmp(const char *a, const char *b);
#endif

extern char hbEmptyString[] __asm__("d_09a31390");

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
#ifdef CHBSTRING_ITERATOR_BRANCH_COMPARE
    int operator!=(const CHBStringIterator &it) const
    {
        if (m_p == it.m_p)
            return 0;
        return 1;
    }
#else
    int operator!=(const CHBStringIterator &it) const { return m_p != it.m_p; }
#endif
    int operator==(const CHBStringIterator &it) const { return m_p == it.m_p; }
#ifdef CHBSTRING_IMPL
    int operator*() const __asm__("FUN_080778b4");
#else
    unsigned char operator*() const __asm__("FUN_080778b4");
#endif
    int operator-(const CHBStringIterator &it) const __asm__("FUN_08077994");
    CHBStringIterator operator+(int n) const __asm__("FUN_083be230");
    CHBStringIterator operator++(int) __asm__("FUN_08146e94");
#ifdef CHBSTRING_ITERATOR_DECREMENT
    CHBStringIterator operator--(int) __asm__("FUN_08305cf8");
#endif
    void advance(const CHBStringIterator &from, int n) __asm__("FUN_08077670");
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
#ifdef CHBSTRING_SIZED_CTOR
    CHBString(const char *s, unsigned size);
#endif
#if defined(CHBSTRING_IMPL) || defined(CHBSTRING_CAPACITY_CTOR)
    explicit CHBString(unsigned size);
#endif
#if defined(CHBSTRING_IMPL) || defined(CHBSTRING_UNICODE_CTOR)
    explicit CHBString(const unsigned *text);
#endif
#ifdef CHBSTRING_IMPL
    CHBStringIterator find(CHBStringIterator from, const CHBString &s, int dir) const __asm__("FUN_08077788");
    int vformat(char *buf, int size, const char *fmt, __builtin_va_list ap) __asm__("FUN_08078504");
    int format(char *buf, int size, const char *fmt, ...) __asm__("FUN_0807864c");
    void assign(const unsigned *first, const unsigned *last) __asm__("FUN_08078194");
    void assign(const unsigned *text, unsigned n) __asm__("FUN_08077b00");
    void assign(const unsigned short *text, unsigned n) __asm__("FUN_08077de8");
    CHBString &arg(const CHBString &s) __asm__("FUN_08078f1c");
    void swap(CHBString &s) __asm__("FUN_08078128");
    void unshare();
    void truncate(const CHBStringIterator &at) __asm__("FUN_08078750");
    CHBString &erase(CHBStringIterator &at, unsigned n) __asm__("FUN_08078860");
    CHBString &append(const char *s, unsigned n) __asm__("FUN_080789ec");
    CHBString &replaceAll(const CHBString &from, const CHBString &to) __asm__("FUN_08078e7c");
#endif
    ~CHBString();
#ifdef CHBSTRING_INLINE_COMPARE_ASSIGN
    CHBString &operator=(const CHBString &s)
    {
        if (m_p != s.m_p) {
            release();
            m_p = s.m_p;
            grow(0, *(unsigned *)(s.m_p + 4));
        }
        return *this;
    }
#else
    CHBString &operator=(const CHBString &s) __asm__("FUN_080641d0");
#endif
    CHBString &operator=(const char *s) __asm__("FUN_0806a1b8");
    CHBString &operator+=(const CHBString &s) __asm__("FUN_08078a84");
    CHBString &operator+=(const char *s) __asm__("FUN_08078aec");
    int format(const char *fmt, ...) __asm__("FUN_080786c8");
    CHBString &append(const CHBString &s) __asm__("FUN_0806a1f4");
    CHBString &append(const char *s) __asm__("FUN_0806a21c");
    CHBString left(int n) const __asm__("FUN_080793a8");
    CHBString mid(int n) const __asm__("FUN_0807923c");
    CHBString left(const CHBStringIterator &to) const __asm__("FUN_080792ec");
    CHBString mid(const CHBStringIterator &from) const __asm__("FUN_0807918c");
    CHBString mid(const CHBStringIterator &from, int n) const __asm__("FUN_080790b8");
#ifdef CHBSTRING_IMPL
    int at(int i) const __asm__("FUN_08077918");
#elif defined CHBSTRING_UNSIGNED_AT
    unsigned char at(int i) const __asm__("FUN_08077918");
#else
    char at(int i) const __asm__("FUN_08077918");
#endif
    int charAt(int i) const __asm__("FUN_08077918");
#ifdef CHBSTRING_INLINE_COMPARE_ASSIGN
    int operator==(const CHBString &s) const
    {
        const char *text = m_p;
        const char *other = s.m_p;
        return *(int *)(text + 12) == *(int *)(other + 12) && (text == other || strcmp(text + 17, other + 17) == 0);
    }
#else
    bool operator==(const CHBString &s) const __asm__("FUN_0806d7e8");
#endif
    bool operator!=(const CHBString &s) const __asm__("FUN_0813706c");
    const char *c_str() const { return m_p + 17; }
    int length() const { return *(int *)(m_p + 12); }
    int size() const { return *(int *)(m_p + 8); }
    bool isEmpty() const { return length() == 0; }
    bool isNull() const { return m_p == hbEmptyString; }
    CHBStringIterator begin() const __asm__("FUN_080776f6");
    CHBStringIterator end() const __asm__("FUN_0806a164");
    CHBStringIterator find(const CHBString &s) const __asm__("FUN_0806a134");
    CHBStringIterator find(const CHBString &s, const CHBStringIterator &from) const __asm__("FUN_08077884");
    CHBStringIterator findLast(const CHBString &s) const __asm__("FUN_0806d7a4");
    CHBString &replace(CHBStringIterator &at, unsigned n, const CHBString &s) __asm__("FUN_08078ccc");
    CHBString &insert(CHBStringIterator &at, const CHBString &s) __asm__("FUN_0807893c");
    void reserve(unsigned n)
    {
        if (*(unsigned *)(m_p + 4) < n)
            grow(1, n);
    }
    void grow(int keep, unsigned n) __asm__("FUN_08077a18");
    CHBString &trim() __asm__("FUN_08078b58");
    CHBString &erase(const CHBStringIterator &at, unsigned n) __asm__("FUN_08078860");
    void truncate(int n) __asm__("FUN_080787e0");
    void release() __asm__("FUN_0807770c");
    void assign(const char *s, unsigned size) __asm__("FUN_08077f14");

private:
    char *m_p;
};

class CHBFormatString {
public:
    CHBFormatString(const char *fmt, ...);
    ~CHBFormatString();
    const char *c_str() const __asm__("FUN_0806da0e");

private:
    char m_buf[256];
};

CHBString operator+(const CHBString &a, const CHBString &b) __asm__("FUN_0806a180");

#endif
