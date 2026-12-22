/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1Ej=0x08079034 _ZN9CHBStringD1Ev=0x08077774 _ZN16CHBThreadAddressC1Eti=0x08073d1c */
#pragma interface
#define CHBSTRING_CAPACITY_CTOR
#include "CHBString.h"

const char *hbComponentName(unsigned threadId) __asm__("FUN_0806b2c4");
const char *hbThreadName(unsigned threadId, const char *fallback) __asm__("FUN_0806b324");
extern const char unknownName[] __asm__("s_093d505c");
extern const char senderFormat[] __asm__("s_093d5060");

struct CHBThreadAddress {
    CHBThreadAddress(unsigned short thread, int process);

    int m_process;
    unsigned short m_thread;
};

class CHBComponentRegistry {
public:
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_0806d94c");
};

class CHBMessage {
public:
    CHBString sender(const CHBComponentRegistry &registry) const __asm__("FUN_08073a44");

private:
    int m_0[6];
    unsigned short m_thread;
    int m_28[2];
    unsigned m_sender;
};

CHBString CHBMessage::sender(const CHBComponentRegistry &registry) const
{
    CHBString text(256);
    const char *process = hbComponentName(m_thread);
    if (!*process)
        process = unknownName;
    const char *thread = hbThreadName(m_thread, unknownName);
    const char *name = registry.name(CHBThreadAddress(m_sender, m_sender >> 16));
    text.format(senderFormat, name ? name : unknownName, thread, process);
    return text;
}
