/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

class CAmpAttributeA {
public:
    int set(int value) __asm__("FUN_0809d1c0");
};

class CAmpAttributeB {
public:
    int set(int value) __asm__("FUN_0809e690");
};

class CAmpAttributeC {
public:
    int set(int value) __asm__("FUN_0809d088");
};

class CAmpAttributeD {
public:
    int set(int value) __asm__("FUN_0809b988");
};

class CAmpBits {
public:
    bool test(int index) const __asm__("FUN_0809b520");
    void set(int index) __asm__("FUN_0809b566");
};

class CAmpLC {
public:
    int setAttribute08382410(int value) __asm__("FUN_08382410");
    int setAttribute08382468(int value) __asm__("FUN_08382468");
    int setAttribute08382730(int value) __asm__("FUN_08382730");
    int setAttribute08382788(int value) __asm__("FUN_08382788");
    int setAttribute083827e0(int value) __asm__("FUN_083827e0");
    int setAttribute08382838(int value) __asm__("FUN_08382838");
    int setAttribute083828e8(int value) __asm__("FUN_083828e8");
    int setAttribute08382a64(int value) __asm__("FUN_08382a64");
    int setAttribute08382abc(int value) __asm__("FUN_08382abc");
    int setAttribute08382c44(int value) __asm__("FUN_08382c44");
    int setAttribute08382c9c(int value) __asm__("FUN_08382c9c");

private:
    template <class T> T *at(int offset) { return (T *)((char *)this + offset); }
};

int CAmpLC::setAttribute08382410(int value)
{
    int result = at<CAmpAttributeA>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382468(int value)
{
    int result = at<CAmpAttributeA>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382730(int value)
{
    int result = at<CAmpAttributeC>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382788(int value)
{
    int result = at<CAmpAttributeB>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute083827e0(int value)
{
    int result = at<CAmpAttributeB>(428)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382838(int value)
{
    int result = at<CAmpAttributeA>(448)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(1) && result)
        bits->set(1);
    return result;
}

int CAmpLC::setAttribute083828e8(int value)
{
    int result = at<CAmpAttributeD>(432)->set(value);
    CAmpBits *bits = at<CAmpBits>(332);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382a64(int value)
{
    int result = at<CAmpAttributeB>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382abc(int value)
{
    int result = at<CAmpAttributeB>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382c44(int value)
{
    int result = at<CAmpAttributeC>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}

int CAmpLC::setAttribute08382c9c(int value)
{
    int result = at<CAmpAttributeB>(424)->set(value);
    CAmpBits *bits = at<CAmpBits>(376);
    if (!bits->test(0) && result)
        bits->set(0);
    return result;
}
