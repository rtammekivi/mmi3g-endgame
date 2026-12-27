/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 */
#include "CNavDataQueue.h"
#include "CNavStringList.h"
#include "CSNCNavLocationInputImpl.h"

extern const CHBTraceInfo traceSDS_PrepareList __asm__("d_09a76448");
extern const CHBTraceInfo traceSDS_TranslateList __asm__("d_09a76424");
extern const CHBTraceInfo traceSDS_GetListInfo __asm__("d_09a76430");
extern const CHBTraceInfo traceSDS_ReleaseList __asm__("d_09a7643c");
extern const char textSDS_PrepareList[] __asm__("s_09410374");
extern const char textSDS_GetListInfo[] __asm__("s_0941032c");
extern const char textSDS_ReleaseList[] __asm__("s_0941033c");
extern const char textSDS_TranslateList[] __asm__("s_094102f4");
extern const char textTranslateStoreError[] __asm__("s_09410308");
extern const char textReleaseStoreError[] __asm__("s_0941034c");

SSDSTextEntry *firstTextEntry(SSDSTexts *texts) __asm__("FUN_08e59f14");
SSDSTextEntry *nextTextEntry(SSDSTextEntry *entry, SSDSTexts *texts) __asm__("FUN_08e59f38");

enum {
    ACR_SDS_PREPARELIST = 4901,
    ACR_SDS_RELEASELIST = 4903,
    ACR_SDS_GETLISTINFO = 4906,
    ACR_SDS_TRANSLATELIST = 4908
};

enum {
    REQUEST_SDS_PREPARELIST = 0x80000009,
    REQUEST_SDS_RELEASELIST = 0x8000000a,
    REQUEST_SDS_GETLISTINFO = 0x8000000b,
    REQUEST_SDS_TRANSLATELIST = 0x8000000c
};

void CSNCNavLocationInputImpl::requestSDS_GetListInfo(const CHBMessageAddress &client, const CNavLocationObject &location,
                                                      const CHBString &list, const CHBString &language)
{
    int statFlag;
    CHBTrace trace(&traceSDS_GetListInfo);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textSDS_GetListInfo);
    SLILocationRequest unused;
    resetData();
    if (!location.write(m_data) || (statFlag = location.statFlag()) >= 0) {
        int size = sizeof(SSDSListInfoRequest) - 4;
        size += m_data.length();
        statFlag = 0;
        SSDSListInfoRequest *message = (SSDSListInfoRequest *)toNavCoreQueue()->reserve(size);
        if (message) {
            message->m_auftragsnummer = auftragsnummer;
            message->m_auftragstyp = ACR_SDS_GETLISTINFO;
            copyNavText(message->m_name, list, LI_NAME_SIZE);
            copyNavText(message->m_language, language, LI_NAME_SIZE);
            statFlag = storeData(&message->m_length, size, name);
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_SDS_GETLISTINFO, name);
}

void CSNCNavLocationInputImpl::requestSDS_ReleaseList(const CHBMessageAddress &client, const CHBString &list)
{
    CHBTrace trace(&traceSDS_ReleaseList);
    CHBString name(textSDS_ReleaseList);
    SLIRequest message;
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    int statFlag = 0;
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_SDS_RELEASELIST;
    copyNavText(message.m_name, list, LI_NAME_SIZE);
    if (locationInputRingSpeicher.storeData(&message, 264))
        trace.info(textReleaseStoreError);
    else
        statFlag = 1;
    finishRequest(client, auftragsnummer, statFlag, REQUEST_SDS_RELEASELIST, name);
}

void CSNCNavLocationInputImpl::requestSDS_PrepareList(const CHBMessageAddress &client, const CNavLocationObject &location,
                                                      const CHBString &list)
{
    int statFlag;
    CHBTrace trace(&traceSDS_PrepareList);
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    CHBString name(textSDS_PrepareList);
    SLILocationRequest unused;
    resetData();
    if (!location.write(m_data) || (statFlag = location.statFlag()) >= 0) {
        int size = sizeof(SSDSPrepareListRequest) - 4;
        size += m_data.length();
        statFlag = 0;
        SSDSPrepareListRequest *message = (SSDSPrepareListRequest *)toNavCoreQueue()->reserve(size);
        if (message) {
            message->m_auftragsnummer = auftragsnummer;
            message->m_auftragstyp = ACR_SDS_PREPARELIST;
            copyNavText(message->m_name, list, LI_NAME_SIZE);
            statFlag = storeData(&message->m_length, size, name);
        }
    }
    finishRequest(client, auftragsnummer, statFlag, REQUEST_SDS_PREPARELIST, name);
}

void CSNCNavLocationInputImpl::requestSDS_TranslateList(const CHBMessageAddress &client, const CNavStringList &texts, const CHBString &source,
                                                        const CHBString &target, const CHBString &list)
{
    CHBTrace trace(&traceSDS_TranslateList);
    CHBString name(textSDS_TranslateList);
    SLIRequest message;
    SSDSTexts *items = &message.m_translate.m_texts;
    int auftragsnummer = locationInputRingSpeicher.nextAuftragsnummer();
    int statFlag;
    message.m_auftragsnummer = auftragsnummer;
    message.m_auftragstyp = ACR_SDS_TRANSLATELIST;
    items->m_4 = 0;
    int count = items->m_count = texts.count();
    if (count > 0) {
        statFlag = 1;
        SSDSTextEntry *entry = firstTextEntry(items);
        for (int i = 0; i < count; i++) {
            int offset = (char *)entry - (char *)items;
            if (statFlag >= 0)
                offset += 4;
            else
                statFlag = 0;
            SSDSText *text = (SSDSText *)((char *)items + offset);
            const CHBString &entryText = texts.at(i);
            copyNavText(text->m_text, entryText, sizeof(items->m_entries));
            entry = nextTextEntry(entry, items);
        }
    }
    copyNavText(message.m_translate.m_source, source, LI_TEXT_SIZE);
    copyNavText(message.m_translate.m_target, target, LI_TEXT_SIZE);
    copyNavText(message.m_translate.m_name, list, LI_TEXT_SIZE);
    statFlag = 0;
    if (locationInputRingSpeicher.storeData(&message, sizeof(SSDSTranslateListRequest)))
        trace.info(textTranslateStoreError);
    else
        statFlag = 1;
    finishRequest(client, auftragsnummer, statFlag, REQUEST_SDS_TRANSLATELIST, name);
}
