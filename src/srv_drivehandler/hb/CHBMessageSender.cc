/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9CHBStringC1Ej=0x08050494 _ZN16CHBThreadAddressC1Eti=0x0804c9a4 */
#pragma interface
#define CHBSTRING_CAPACITY_CTOR
#include "CHBString.h"

const char *hbComponentName(unsigned threadId) __asm__("FUN_08046900");
const char *hbThreadName(unsigned threadId, const char *fallback) __asm__("FUN_08046960");
extern const char unknownName[] __asm__("s_080767c4");
extern const char senderFormat[] __asm__("s_080767c8");

struct CHBThreadAddress {
    CHBThreadAddress(unsigned short thread, int process);

    int m_process;
    unsigned short m_thread;
};

class CHBComponentRegistry {
public:
    const char *name(const CHBThreadAddress &address) const __asm__("FUN_08049268");
};

class CHBMessage {
public:
    CHBString sender(const CHBComponentRegistry &registry) const __asm__("FUN_0804c6cc");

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
