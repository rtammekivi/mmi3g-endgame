/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN17CHBMessageAddressD1Ev=0x08defd54 __movstrSI12_i4=0x0804d180 */
#include "CNavDataQueue.h"
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceLI_TryBestMatch __asm__("d_09a76460");
extern const CHBTraceInfo traceLI_ValueListGet __asm__("d_09a76484");
extern const CHBTraceInfo traceLI_TryBestMatchPlus __asm__("d_09a76454");
extern const char textLI_TryBestMatch[] __asm__("s_09410398");
extern const char textLI_ValueListGet[] __asm__("s_094103d0");
extern const char textLI_TryBestMatchPlus[] __asm__("s_09410384");
extern const char textLimit[] __asm__("s_094103e0");

enum {
    ACR_LI_VALUELISTGET = 32,
    ACR_LI_TRYBESTMATCH = 54,
    ACR_LI_TRYBESTMATCHPLUS = 5550
};

enum {
    REQUEST_LI_VALUELISTGET = 0x80000004,
    REQUEST_LI_TRYBESTMATCH = 0x80000007,
    REQUEST_LI_TRYBESTMATCHPLUS = 0x8000000d
};

enum { MAX_VALUES = 64 };

void CSNCNavLocationInputImpl::requestLI_TryBestMatchPlus(const CHBMessageAddress &client, const int &mode, const int &limit,
                                                          const int &radius, const unsigned char &isExact,
                                                          const unsigned char &isSorted, const int &filter,
                                                          const CNavLocationObject &location)
{
    CHBTrace trace(&traceLI_TryBestMatchPlus);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_TryBestMatchPlus);
    int statFlag = 0;
    resetData();
    if (location.write(m_data)) {
        SLILocationRequest unused;
        statFlag = location.statFlag();
        int isValid = 0;
        if (statFlag == 0)
            isValid = 1;
        else if (statFlag > 0)
            isValid = 1;
        if (isValid) {
            int size = m_data.length() + sizeof(SLIBestMatchPlusRequest) - 4;
            statFlag = 0;
            SLIBestMatchPlusRequest *message = (SLIBestMatchPlusRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_TRYBESTMATCHPLUS;
                message->m_mode = mode;
                message->m_limit = limit;
                message->m_radius = radius;
                message->m_isExact = isExact;
                message->m_isSorted = isSorted;
                message->m_filter = filter;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_TRYBESTMATCHPLUS, name);
}

void CSNCNavLocationInputImpl::requestLI_TryBestMatch(const CHBMessageAddress &client, const unsigned char &option,
                                                      const CNavLocationObject &location)
{
    int statFlag = 0;
    CHBTrace trace(&traceLI_TryBestMatch);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_TryBestMatch);
    resetData();
    if (location.write(m_data)) {
        SLILocationRequest unused;
        statFlag = location.statFlag();
        int isValid = 0;
        if (statFlag == 0)
            isValid = 1;
        else if (statFlag > 0)
            isValid = 1;
        if (isValid) {
            int size = m_data.length() + sizeof(SLIPlainRequest) - 4;
            statFlag = 0;
            SLIPlainRequest *message = (SLIPlainRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_TRYBESTMATCH;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    CHBMessageAddress order(client);
    if (statFlag > 0)
        order.m_instance = option;
    finishRequest(order, auftragsnummer, statFlag, REQUEST_LI_TRYBESTMATCH, name);
}

void CSNCNavLocationInputImpl::requestLI_ValueListGet(const CHBMessageAddress &client, const CNavLocationObject &location,
                                                      const int &limit, const unsigned char &option, const unsigned char &filter)
{
    CHBTrace trace(&traceLI_ValueListGet);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_ValueListGet);
    resetData();
    int isForward = ((option >> 6) & 1) ^ 1;
    int count = limit;
    if (count > MAX_VALUES) {
        count = MAX_VALUES;
        trace.info(textLimit, limit);
    }
    int statFlag = 0;
    if (location.write(m_data)) {
        SLILocationRequest unused;
        statFlag = location.statFlag();
        if (statFlag > 0) {
            int size = m_data.length() + sizeof(SLIValueListRequest) - 4;
            statFlag = 0;
            SLIValueListRequest *message = (SLIValueListRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_VALUELISTGET;
                message->m_option = option;
                message->m_isForward = isForward;
                message->m_filter = filter;
                message->m_limit = count;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    CHBMessageAddress order(client);
    if (statFlag > 0)
        order.m_instance = option;
    finishRequest(order, auftragsnummer, statFlag, REQUEST_LI_VALUELISTGET, name);
}
