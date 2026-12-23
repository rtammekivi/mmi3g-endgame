/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CHBProcessC1Ev=0x0804c32c _ZN10CHBChannelC1Ev=0x0804c964 _ZN16CHBThreadAddressC1Eti=0x0804c9a4 */
#include "CHBTrace.h"

extern "C" int strcmp(const char *a, const char *b);
void hbAssertFailed(int line, const char *file) __asm__("FUN_0805b30c");

extern const char componentInfoFile[] __asm__("s_08076804");

struct CHBAddressValue {
    int m_process;
    int m_thread;
};

extern const CHBAddressValue unknownProcess __asm__("d_08076764");
extern const CHBAddressValue unknownChannel __asm__("d_080767fc");

class CHBProcess : public CHBAddressValue {
public:
    CHBProcess();
};

CHBProcess::CHBProcess() : CHBAddressValue(unknownProcess)
{
}

class CHBChannel : public CHBAddressValue {
public:
    CHBChannel();
};

CHBChannel::CHBChannel() : CHBAddressValue(unknownChannel)
{
}

extern "C" void *memset(void *to, int value, unsigned size);

class CHBThreadAddress {
public:
    CHBThreadAddress(const char *text);
    CHBThreadAddress(unsigned short thread, int process);

private:
    int m_process;
    union {
        int m_4;
        unsigned short m_thread;
    };
};

CHBThreadAddress::CHBThreadAddress(unsigned short thread, int process)
{
    memset(this, 0, sizeof(*this));
    m_thread = thread;
    m_process = process;
    if (thread == 0x7fff)
        m_process = -1;
}

class CHBNameOrder {
public:
    int compare(const char *const &a, const char *const &b) const __asm__("FUN_0804ca98");
};

int CHBNameOrder::compare(const char *const &a, const char *const &b) const
{
    int order;
    if (a && b) {
        order = strcmp(a, b);
    } else {
        hbAssertFailed(199, componentInfoFile);
        order = a > b ? -1 : b > a;
    }
    return order;
}
