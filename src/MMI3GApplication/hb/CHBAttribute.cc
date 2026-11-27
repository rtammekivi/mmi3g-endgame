/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

enum { ATTRIBUTE_READY = 1 };
enum { ERROR_NOT_READY = 0xa002 };

struct CHBByteAttributeInfo {
    int m_0;
    int m_state;
    unsigned char m_max;
    char m_9[3];
    unsigned char m_min;
};

class CHBByteAttribute {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual int send();

    int set(unsigned char value) __asm__("FUN_0809d088");
    void resetError() __asm__("FUN_0809e204");
    int isPending() __asm__("FUN_0809e23c");
    void setPending(int pending) __asm__("FUN_0809e25a");
    int isRequested() __asm__("FUN_0809e27e");
    void setRequested(int requested) __asm__("FUN_0809e29c");
    int isValid() __asm__("FUN_0809e2c0");
    void setValid(int valid) __asm__("FUN_0809e2de");
    int isChanged() __asm__("FUN_0809e302");
    void setChanged(int changed) __asm__("FUN_0809e320");
    int isLocked() __asm__("FUN_0809e344");
    void setLocked(int locked) __asm__("FUN_0809e362");

private:
    enum { FLAG_PENDING = 1, FLAG_REQUESTED = 2, FLAG_VALID = 4, FLAG_CHANGED = 8, FLAG_LOCKED = 16 };

    int testFlag(unsigned char flag) const
    {
        int result = 0;
        if ((m_flags & flag) == flag)
            result = 1;
        return result;
    }
    unsigned char value() const { return m_value; }
    void setFlag(unsigned char flag, int on)
    {
        if (on == 1)
            m_flags |= flag;
        else
            m_flags &= ~flag;
    }

    int m_error;
    unsigned char m_flags;
    CHBByteAttributeInfo *m_info;
    int m_16;
    unsigned char m_value;
};

extern const CHBTraceInfo traceByteAttributeSet __asm__("d_09a6ba34");
extern const char msgOutOfRange[] __asm__("s_093d891c");

int CHBByteAttribute::set(unsigned char value)
{
    int result = 0;
    CHBTrace trace(&traceByteAttributeSet);
    if (m_info->m_state == ATTRIBUTE_READY) {
        if (m_error == ERROR_NOT_READY)
            m_error = 0;
        bool inRange = false;
        if (m_info->m_min <= value && m_info->m_max >= value)
            inRange = true;
        result = inRange;
        if (inRange) {
            int valid = isValid();
            if (this->value() != value || !valid)
                setChanged(1);
            m_value = value;
            result = send();
            setPending(0);
            setValid(1);
            m_error = 0;
        } else {
            trace.warning(msgOutOfRange, m_info->m_min, m_info->m_max, value);
        }
    } else {
        m_error = ERROR_NOT_READY;
    }
    return result;
}

void CHBByteAttribute::resetError()
{
    switch (m_error) {
    case 0:
    case 0xa000:
    case 0xa001:
    case 0xa003:
        m_error = 0;
        break;
    }
}

int CHBByteAttribute::isPending()
{
    return testFlag(FLAG_PENDING);
}

void CHBByteAttribute::setPending(int pending)
{
    setFlag(FLAG_PENDING, pending);
}

int CHBByteAttribute::isRequested()
{
    return testFlag(FLAG_REQUESTED);
}

void CHBByteAttribute::setRequested(int requested)
{
    setFlag(FLAG_REQUESTED, requested);
}

int CHBByteAttribute::isValid()
{
    return testFlag(FLAG_VALID);
}

void CHBByteAttribute::setValid(int valid)
{
    setFlag(FLAG_VALID, valid);
}

int CHBByteAttribute::isChanged()
{
    return testFlag(FLAG_CHANGED);
}

void CHBByteAttribute::setChanged(int changed)
{
    setFlag(FLAG_CHANGED, changed);
}

int CHBByteAttribute::isLocked()
{
    return testFlag(FLAG_LOCKED);
}

void CHBByteAttribute::setLocked(int locked)
{
    setFlag(FLAG_LOCKED, locked);
}
