/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CHBEZPlusDNSC1Ej=0x083c3eb8 _ZN12CHBEZPlusDNSD0Ev=0x083c4004 _ZN12CHBEZPlusDNSD1Ev=0x083c3f74 _ZN15CBrowserDnsSlotC1Ev=0x083c3ea0 _ZN20CBrowserResolveEventC1ERKjRK9CHBString=0x083a585c _ZN20CBrowserResolveEventD1Ev=0x083a5878 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1EPKcj=0x08078018 _ZN9CHBStringD1Ev=0x08077774 _ZTV12CHBEZPlusDNS=0x094f3cf0 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _Znaj=0x0807e760 */
#define CHBSTRING_SIZED_CTOR
#include "CHBEZPlusDNS.h"

extern const char s_file[] __asm__("s_094f3d58");
extern const char s_create[] __asm__("s_094f3d38");
extern const char s_destroy[] __asm__("s_094f3d6c");
extern const char s_initialize[] __asm__("s_094f3d80");
extern const char s_cancel[] __asm__("s_094f3d94");
extern const char s_resolving[] __asm__("s_094f3db8");
extern const char s_complete[] __asm__("s_094f3dd8");
extern const char s_fault[] __asm__("s_094f3df8");
extern const char s_address[] __asm__("s_094f3e14");
extern const char s_resolve[] __asm__("s_094f3eb0");

extern const CHBTraceInfo traceDns __asm__("d_09cd9bac");
extern const CHBTraceInfo traceDnsResult __asm__("d_09cd9ba0");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
void *clearMemory(void *target, int value, unsigned size) __asm__("FUN_0804b7cc");

extern CHBEZPlusDNS *dnsInstance __asm__("d_09cd9bb8");

class CBrowserResolveEvent {
public:
    CBrowserResolveEvent(const unsigned &ticket, const CHBString &host);
    ~CBrowserResolveEvent();
    void post() __asm__("FUN_083c4654");

private:
    int m_ticket;
    CHBString m_host;
};

CHBEZPlusDNS::CHBEZPlusDNS(unsigned slots) : m_slots(0), m_count(slots)
{
    CHBTrace trace(&traceDns);
    trace.info(s_create, slots);
    if (dnsInstance)
        hbAssertFailed(56, s_file);
    dnsInstance = this;
    m_slots = new CBrowserDnsSlot[slots];
}

CHBEZPlusDNS::~CHBEZPlusDNS()
{
    CHBTrace trace(&traceDns);
    trace.info(s_destroy);
    delete[] m_slots;
    dnsInstance = 0;
}

void CHBEZPlusDNS::initialize()
{
    CHBTrace trace(&traceDns);
    trace.info(s_initialize);
    for (unsigned i = 0; i < m_count; i++) {
        m_slots[i].m_state = 0;
        m_slots[i].m_address = 0;
    }
}

void CHBEZPlusDNS::cancelRequest(int ticket)
{
    CHBTrace trace(&traceDns);
    trace.info(s_cancel, ticket);
    m_slots[ticket].m_state = 0;
    m_slots[ticket].m_address = 0;
}

int CHBEZPlusDNS::isResolved(int ticket)
{
    CHBTrace trace(&traceDnsResult);
    switch (m_slots[ticket].m_state) {
    case 1:
        trace.info(s_resolving);
        return -3;
    case 2:
        trace.info(s_complete);
        return 0;
    default:
        trace.info(s_fault);
        return -1;
    }
}

int CHBEZPlusDNS::getAddressV4(int ticket, unsigned *address, int, int *lifetime)
{
    CHBTrace trace(&traceDnsResult);
    if (!address) {
        hbAssertFailed(171, s_file);
    } else if (!lifetime) {
        hbAssertFailed(171, s_file);
    } else {
        switch (m_slots[ticket].m_state) {
        case 1:
            return -3;
        case 2:
            *address = m_slots[ticket].m_address;
            *lifetime = -1;
            trace.info(s_address, ticket, *address);
            if (m_slots[ticket].m_address)
                return 0;
            return -1;
        default:
            return -1;
        }
    }
    return -1;
}

int getHostAddress(CHBEZPlusDNS *dns, int ticket, CBrowserAddress *address, int count, int *lifetime)
    __asm__("FUN_083c44b0");

int getHostAddress(CHBEZPlusDNS *dns, int ticket, CBrowserAddress *address, int count, int *lifetime)
{
    int result = -1;
    if (!lifetime) {
        hbAssertFailed(350, s_file);
    } else if (!address) {
        hbAssertFailed(350, s_file);
    } else if (!dns) {
        hbAssertFailed(350, s_file);
    } else {
        clearMemory(address, 0, sizeof(CBrowserAddress));
        unsigned value;
        result = dns->getAddressV4(ticket, &value, count, lifetime);
        address->m_length = 4;
        unsigned char *byte = address->m_bytes;
        *byte++ = value >> 24;
        *byte++ = value >> 16;
        *byte++ = value >> 8;
        *byte++ = value;
    }
    return result;
}

int CHBEZPlusDNS::requestResolve(const char *host, int length)
{
    CHBTrace trace(&traceDns);
    trace.info(s_resolve, host);
    unsigned ticket;
    for (ticket = 0; ticket < m_count; ticket++) {
        if (!m_slots[ticket].m_state)
            break;
    }
    if (ticket == m_count)
        return -2;
    m_slots[ticket].m_name = CHBString(host, length);
    m_slots[ticket].m_state = 1;
    CBrowserResolveEvent event(ticket, CHBString(host));
    event.post();
    return ticket;
}
