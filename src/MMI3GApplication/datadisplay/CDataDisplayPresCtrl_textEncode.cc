/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringC1EPKcj=0x08078018 _ZN7CDDTextC1Ev=0x088bc664 memset=0x0804b7cc */
#include "CHBTrace.h"

extern char hbEmptyString[] __asm__("d_09a31390");

class CHBStringIterator {
public:
    ~CHBStringIterator() { m_p = hbEmptyString + 17; }
    int operator*() const __asm__("FUN_080778b4");
    CHBStringIterator operator++(int) __asm__("FUN_08146e94");

private:
    const char *m_p;
};

class CHBString {
public:
    CHBString() : m_p(hbEmptyString) {}
    CHBString(const CHBString &s);
    CHBString(const char *s, unsigned int n);
    const char *c_str() const { return m_p + 17; }
    unsigned int size() const { return *(unsigned int *)(m_p + 8); }
    CHBStringIterator begin() const __asm__("FUN_080776f6");

private:
    char *m_p;
};

class CDDText {
public:
    CDDText();

    CHBString m_text;
};

extern "C" void *memset(void *s, int c, unsigned int n);

extern const unsigned short ddCharTable[] __asm__("d_096989c8");
extern const CHBTraceInfo traceTrimString __asm__("d_09d00f14");
extern const char strTrim[] __asm__("s_096996d0");

void ddEncodeText(const CHBString &s, unsigned short *buf, unsigned int n) __asm__("FUN_088bc158");
CHBString ddTrimString(const CHBString &s, unsigned int max) __asm__("FUN_088bd528");

CDDText::CDDText()
{
}

void ddEncodeText(const CHBString &s, unsigned short *buf, unsigned int n)
{
    if (buf != 0) {
        CHBStringIterator it = s.begin();
        memset(buf, 0, n * 2);
        for (unsigned int i = 0; i < n; i++) {
            unsigned int c = *it;
            if (c == 0)
                break;
            if (c > 0x233) {
                buf[i] = 0xfffe;
                break;
            }
            buf[i] = ddCharTable[c];
            it++;
        }
    }
}

CHBString ddTrimString(const CHBString &s, unsigned int max)
{
    CHBTrace trace(&traceTrimString);
    if (s.size() + 1 <= max)
        return s;
    trace.info(strTrim, max);
    return CHBString(s.c_str(), max);
}
