/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZN9SNavOrderC1EiRK17CHBMessageAddress=0x08e46c10 _ZN9SNavOrderD1Ev=0x08e46c2c */
#include "CSNCWPNavigationImpl.h"

extern const CHBTraceInfo traceForwardRequest __asm__("d_09a76cfc");
extern const CHBTraceInfo traceStoreDataInRingspeicher __asm__("d_09a76d08");
extern const CHBTraceInfo traceCapabilities __asm__("d_09a76d14");
extern const char textProgrammingError[] __asm__("s_094183f8");
extern const char textFile[] __asm__("s_094183b0");
extern const char textFull[] __asm__("s_09418560");
extern const char textCapabilities[] __asm__("s_0941857c");

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum { ACR_WP_GETCAPABILITIES = 4028 };
enum { REQUEST_CAPABILITIES = 0x80000008 };
enum { ERROR_BUSY = 6 };

int CWPNavigationFromMMI::storeDataInRingspeicher(const void *data, unsigned size)
{
    int isStored = 0;
    if (ringSpeicherMMI.isInitAndStoreIsOk(0)) {
        if (ringSpeicherMMI.storeData(data, size)) {
            CHBTrace trace(&traceStoreDataInRingspeicher);
            trace.info(textProgrammingError);
            hbAssertFailed(118, textFile);
        } else {
            isStored = 1;
        }
    }
    return isStored;
}

void CWPNavigationFromMMI::forwardRequest(const CHBMessageAddress &client, int auftragsnummer, const void *message, unsigned size,
                                          unsigned request, const CHBString &name)
{
    if (name.size() != -1) {
        if (storeDataInRingspeicher(message, size)) {
            SNavOrder order(auftragsnummer, client);
            m_auftragVector.append(order);
        } else {
            CHBTrace trace(&traceForwardRequest);
            trace.info(textFull, name.c_str());
            m_impl->reportError(client, request, ERROR_BUSY, 1);
        }
    }
}

void CWPNavigationFromMMI::requestCapabilities(const CHBMessageAddress &client, const unsigned short &kind)
{
    CHBTrace trace(&traceCapabilities);
    SWPMMIRequest message;
    int auftragsnummer = ringSpeicherMMI.nextAuftragsnummer();
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_WP_GETCAPABILITIES;
    message.m_client = client.m_address;
    message.m_capabilities.m_kind = kind;
    unsigned size = messageSize(&message, message.m_capabilities);
    CHBString name(textCapabilities);
    forwardRequest(client, auftragsnummer, &message, size, REQUEST_CAPABILITIES, name);
}
