/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavDataQueue.h"
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceLI_SelectionCriteria __asm__("d_09a764a8");
extern const CHBTraceInfo traceLI_LocationDescriptionTransform __asm__("d_09a7649c");
extern const CHBTraceInfo traceLI_ValueCountGet __asm__("d_09a76490");
extern const CHBTraceInfo traceLI_ValueSpellGet __asm__("d_09a76478");
extern const CHBTraceInfo traceLI_ValueDetailGet __asm__("d_09a7646c");
extern const CHBTraceInfo traceLI_SelectionCriteriaDescription __asm__("d_09a764b4");
extern const char textLI_SelectionCriteria[] __asm__("s_09410454");
extern const char textLI_LocationDescriptionTransform[] __asm__("s_09410434");
extern const char textLI_ValueCountGet[] __asm__("s_09410420");
extern const char textLI_ValueSpellGet[] __asm__("s_094103bc");
extern const char textLI_ValueDetailGet[] __asm__("s_094103a8");
extern const char textLI_SelectionCriteriaDescription[] __asm__("s_0941046c");
extern const char textStoreError[] __asm__("s_0940fe38");

enum {
    ACR_LI_VALUECOUNTGET = 35,
    ACR_LI_VALUESPELLGET = 39,
    ACR_LI_LOCATIONDESCRIPTIONTRANSFORM = 43,
    ACR_LI_VALUEDETAILGET = 46,
    ACR_LI_SELECTIONCRITERIA = 49,
    ACR_LI_SELECTIONCRITERIADESCRIPTION = 51
};

enum {
    REQUEST_LI_SELECTIONCRITERIADESCRIPTION = 0x80000000,
    REQUEST_LI_SELECTIONCRITERIA = 0x80000001,
    REQUEST_LI_LOCATIONDESCRIPTIONTRANSFORM = 0x80000002,
    REQUEST_LI_VALUECOUNTGET = 0x80000003,
    REQUEST_LI_VALUESPELLGET = 0x80000005,
    REQUEST_LI_VALUEDETAILGET = 0x80000006
};

void CSNCNavLocationInputImpl::requestLI_ValueDetailGet(const CHBMessageAddress &client, const CNavLocationObject &location)
{
    int statFlag = 0;
    CHBTrace trace(&traceLI_ValueDetailGet);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_ValueDetailGet);
    SLILocationRequest unused;
    resetData();
    if (location.write(m_data)) {
        statFlag = location.statFlag();
        if (statFlag > 0) {
            int size = m_data.length() + sizeof(SLIPlainRequest) - 4;
            statFlag = 0;
            SLIPlainRequest *message = (SLIPlainRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_VALUEDETAILGET;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_VALUEDETAILGET, name);
}

void CSNCNavLocationInputImpl::requestLI_ValueSpellGet(const CHBMessageAddress &client, const CNavLocationObject &location)
{
    int statFlag = 0;
    CHBTrace trace(&traceLI_ValueSpellGet);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_ValueSpellGet);
    SLILocationRequest unused;
    resetData();
    if (location.write(m_data)) {
        statFlag = location.statFlag();
        if (statFlag > 0) {
            int size = m_data.length() + sizeof(SLIPlainRequest) - 4;
            statFlag = 0;
            SLIPlainRequest *message = (SLIPlainRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_VALUESPELLGET;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_VALUESPELLGET, name);
}

void CSNCNavLocationInputImpl::requestLI_ValueCountGet(const CHBMessageAddress &client, const CNavLocationObject &location,
                                                       const int &mode)
{
    int statFlag = 0;
    CHBTrace trace(&traceLI_ValueCountGet);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_ValueCountGet);
    SLILocationRequest unused;
    resetData();
    if (location.write(m_data)) {
        statFlag = location.statFlag();
        int isValid = 0;
        if (statFlag == 0)
            isValid = 1;
        else if (statFlag > 0)
            isValid = 1;
        if (isValid) {
            int size = m_data.length() + sizeof(SLIValueCountRequest) - 4;
            statFlag = 0;
            SLIValueCountRequest *message = (SLIValueCountRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_VALUECOUNTGET;
                message->m_mode = mode;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_VALUECOUNTGET, name);
}

void CSNCNavLocationInputImpl::requestLI_LocationDescriptionTransform(const CHBMessageAddress &client,
                                                                      const CNavLocationObject &location)
{
    int statFlag = 0;
    CHBTrace trace(&traceLI_LocationDescriptionTransform);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_LocationDescriptionTransform);
    SLILocationRequest unused;
    resetData();
    if (location.write(m_data)) {
        statFlag = location.statFlag();
        if (statFlag > 0) {
            int size = m_data.length() + sizeof(SLIPlainRequest) - 4;
            statFlag = 0;
            SLIPlainRequest *message = (SLIPlainRequest *)toNavCoreQueue()->reserve(size);
            if (message) {
                message->m_auftragsnummer = auftragsnummer;
                message->m_auftragstyp = ACR_LI_LOCATIONDESCRIPTIONTRANSFORM;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_LOCATIONDESCRIPTIONTRANSFORM, name);
}

void CSNCNavLocationInputImpl::requestLI_SelectionCriteria(const CHBMessageAddress &client, const CNavLocationObject &location)
{
    int statFlag = 0;
    CHBTrace trace(&traceLI_SelectionCriteria);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_SelectionCriteria);
    SLILocationRequest unused;
    resetData();
    if (location.write(m_data)) {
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
                message->m_auftragstyp = ACR_LI_SELECTIONCRITERIA;
                statFlag = storeData(&message->m_length, size, name);
            }
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_SELECTIONCRITERIA, name);
}

void CSNCNavLocationInputImpl::requestLI_SelectionCriteriaDescription(const CHBMessageAddress &client,
                                                                      const unsigned short &criterion)
{
    CHBTrace trace(&traceLI_SelectionCriteriaDescription);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textLI_SelectionCriteriaDescription);
    int statFlag = 0;
    SLIRequest message;
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_LI_SELECTIONCRITERIADESCRIPTION;
    message.m_criterion = criterion;
    if (locationInputRingSpeicher.storeData(&message, 12))
        trace.info(textStoreError, name.c_str());
    else
        statFlag = 1;
    finishRequest(client, auftragsnummer, statFlag, REQUEST_LI_SELECTIONCRITERIADESCRIPTION, name);
}
