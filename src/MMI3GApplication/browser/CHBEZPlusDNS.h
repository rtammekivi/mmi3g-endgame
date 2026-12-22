#ifndef CHBEZPLUSDNS_H
#define CHBEZPLUSDNS_H

#pragma interface

#include "CHBString.h"
#include "CHBTrace.h"

struct CBrowserAddress {
    int m_length;
    unsigned char m_bytes[16];
};

struct CBrowserDnsSlot {
    CBrowserDnsSlot() __asm__("FUN_083c3ea0");

    int m_state;
    CHBString m_name;
    unsigned m_address;
};

class CHBEZPlusDNS {
public:
    CHBEZPlusDNS(unsigned slots);
    virtual ~CHBEZPlusDNS();
    void initialize() __asm__("FUN_083c409c");
    void cancelRequest(int ticket) __asm__("FUN_083c4110");
    int isResolved(int ticket) __asm__("FUN_083c416c");
    int getAddressV4(int ticket, unsigned *address, int count, int *lifetime) __asm__("FUN_083c41f8");
    int requestResolve(const char *host, int length) __asm__("FUN_083c4674");

private:
    CBrowserDnsSlot *m_slots;
    unsigned m_count;
};

#endif
