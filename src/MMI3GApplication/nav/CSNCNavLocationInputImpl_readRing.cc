/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CHBMessageAddressC1Ev=0x08defd08 _ZN17CHBMessageAddressD1Ev=0x08defd54 */
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a7640c");
extern const char textFile[] __asm__("s_0940fe18");
extern const char textVectorError[] __asm__("s_0941048c");
extern const char textValueList[] __asm__("s_094104bc");
extern const char textValueCount[] __asm__("s_094104e0");
extern const char textValueSpell[] __asm__("s_09410504");
extern const char textValueSpell2[] __asm__("s_09410528");
extern const char textTransform[] __asm__("s_0941054c");
extern const char textValueDetail[] __asm__("s_09410580");
extern const char textCriteria[] __asm__("s_094105a4");
extern const char textCriteriaDescription[] __asm__("s_094105cc");
extern const char textBestMatch[] __asm__("s_09410600");
extern const char textBestMatchPlus[] __asm__("s_09410624");
extern const char textNavDestination[] __asm__("s_0941064c");
extern const char textValueListStatus[] __asm__("s_09410674");
extern const char textPrepareList[] __asm__("s_094106a0");
extern const char textReleaseList[] __asm__("s_094106c4");
extern const char textError[] __asm__("s_094106e8");
extern const char textUnknown[] __asm__("s_094106fc");

enum {
    ACR_ERROR = -1,
    ACR_LI_VALUELISTGETRESULT = 33,
    ACR_LI_VALUECOUNTGETRESULT = 36,
    ACR_LI_VALUESPELLGETRESULT = 40,
    ACR_LI_VALUESPELLGETRESULT2 = 41,
    ACR_LI_LOCATIONDESCRIPTIONTRANSFORMRESULT = 44,
    ACR_LI_VALUEDETAILGETRESULT = 47,
    ACR_LI_SELECTIONCRITERIARESULT = 50,
    ACR_LI_SELECTIONCRITERIADESCRIPTIONRESULT = 52,
    ACR_LI_TRYBESTMATCH_RESULT = 55,
    ACR_LI_GETNAVDESTINATIONRESULT = 58,
    ACR_SDS_PREPARELIST_RESULT = 4902,
    ACR_SDS_RELEASELIST_RESULT = 4904,
    ACR_SDS_GETLISTINFO_RESULT = 4907,
    ACR_SDS_TRANSLATELIST_RESULT = 4909,
    ACR_LI_TRYBESTMATCHPLUS_RESULT = 5552,
    ACR_LI_VALUELISTGETSTATUS_RESULT = 5553
};

void CSNCNavLocationInputImpl::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = locationInputRingSpeicher.peekData(&size, 0);
    if (locationInputRingSpeicher.isReadOk() && message) {
        int auftragstyp = message->m_auftragstyp;
        int auftragsnummer = message->m_auftragsnummer;
        CHBMessageAddress client;
        if (auftragstyp != ACR_LI_VALUELISTGETSTATUS_RESULT) {
            if (!auftragsnummer) {
                hbAssertFailed(764, textFile);
                trace.info(textVectorError, auftragsnummer);
                return;
            }
            if (!m_auftragVector.take(client, auftragsnummer)) {
                if (auftragstyp != ACR_ERROR)
                    hbAssertFailed(770, textFile);
                trace.info(textVectorError, auftragsnummer);
                return;
            }
        }
        switch (auftragstyp) {
        case ACR_LI_VALUELISTGETRESULT:
            trace.info(textValueList);
            readLI_ValueListGet(message, client);
            break;
        case ACR_LI_VALUECOUNTGETRESULT:
            trace.info(textValueCount);
            readLI_ValueCountGet(message, client);
            break;
        case ACR_LI_VALUESPELLGETRESULT:
            trace.info(textValueSpell);
            readLI_ValueSpellGet(message, client);
            break;
        case ACR_LI_VALUESPELLGETRESULT2:
            trace.info(textValueSpell2);
            readLI_ValueSpellGet(message, client);
            break;
        case ACR_LI_LOCATIONDESCRIPTIONTRANSFORMRESULT:
            trace.info(textTransform);
            readLI_LocationDescriptionTransform(message, client);
            break;
        case ACR_LI_VALUEDETAILGETRESULT:
            trace.info(textValueDetail);
            readLI_ValueDetailGet(message, client);
            break;
        case ACR_LI_SELECTIONCRITERIARESULT:
            trace.info(textCriteria);
            readLI_SelectionCriteria(message, client);
            break;
        case ACR_LI_SELECTIONCRITERIADESCRIPTIONRESULT:
            trace.info(textCriteriaDescription);
            readLI_SelectionCriteriaDescription(message, client);
            break;
        case ACR_LI_TRYBESTMATCH_RESULT:
            trace.info(textBestMatch);
            readLI_TryBestMatch(message, client);
            break;
        case ACR_LI_TRYBESTMATCHPLUS_RESULT:
            trace.info(textBestMatchPlus);
            readLI_TryBestMatchPlus(message, client);
            break;
        case ACR_LI_GETNAVDESTINATIONRESULT:
            trace.info(textNavDestination);
            readLI_GetNavDestination(message, client);
            break;
        case ACR_LI_VALUELISTGETSTATUS_RESULT:
            trace.info(textValueListStatus);
            readLI_ValueListGetStatus(message);
            break;
        case ACR_SDS_PREPARELIST_RESULT:
            trace.info(textPrepareList);
            readSDS_PrepareList(message, client);
            break;
        case ACR_SDS_RELEASELIST_RESULT:
            trace.info(textReleaseList);
            readSDS_ReleaseList(message, client);
            break;
        case ACR_SDS_GETLISTINFO_RESULT:
            trace.info(textReleaseList);
            readSDS_GetListInfo(message, client);
            break;
        case ACR_SDS_TRANSLATELIST_RESULT:
            trace.info(textReleaseList);
            readSDS_TranslateList(message, client);
            break;
        case ACR_ERROR:
            trace.info(textError);
            readLI_Error(message, client);
            break;
        default:
            trace.info(textUnknown, auftragstyp, auftragsnummer);
            break;
        }
    }
}
