/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphonebookapi.h"

extern const CHBTraceInfo tracePhonebookApi __asm__("d_09d83590");
extern const char *const phonebookCtrlMessages[] __asm__("d_09a5d1b4");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *block) __asm__("FUN_0807e3c4");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_0804cc08");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int StarRec_PAL_sprintf(char *dst, const char *format, ...) __asm__("FUN_0804bf58");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessages[] __asm__("s_099ea5b0");
extern const char sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormalRegMessage[] __asm__("s_099ea604");
extern const char sGetProperties[] __asm__("s_099ea810");
extern const char sStorageType[] __asm__("s_099ea820");
extern const char sPbStorageSm[] __asm__("s_099ea830");
extern const char sPbStorageMe[] __asm__("s_099ea840");
extern const char sPbStorageLd[] __asm__("s_099ea850");
extern const char sPbStorageMc[] __asm__("s_099ea860");
extern const char sPbStorageRc[] __asm__("s_099ea870");
extern const char sPbStorageUd1[] __asm__("s_099ea880");
extern const char sPbStorageUd2[] __asm__("s_099ea890");
extern const char sOnGetTelephoneBookPropertiesTelephoneIsNotKnownAndWillBeIgnored[] __asm__("s_099ea8a0");
extern const char sOnGetTelephoneBookPropertiesNotAbleToFreeGCFStruct[] __asm__("s_099ea904");
extern const char sOnGetTelephoneBookPropertiesGetNotGcfStruct[] __asm__("s_099ea954");
extern const char sGetPhonebook[] __asm__("s_099eb1ec");
extern const char sOnGetTelephoneBookEntriesNotAbleToAppendStorageI[] __asm__("s_099eb1fc");
extern const char sOnGetTelephoneBookEntriesNotAbleToAppendStorageType[] __asm__("s_099eb24c");
extern const char sStartIndex[] __asm__("s_099eb2a0");
extern const char sOnGetTelephoneBookEntriesNotAbleToAppendStartindex[] __asm__("s_099eb2ac");
extern const char sEndIndex[] __asm__("s_099eb2fc");
extern const char sOnGetTelephoneBookEntriesNotAbleToAppendEndindex[] __asm__("s_099eb308");
extern const char sOnGetTelephoneBookEntriesNotAbleToFreeGCFStruct[] __asm__("s_099eb358");
extern const char sOnGetTelephoneBookEntriesGetNotGcfStruct[] __asm__("s_099eb3a4");
extern const char sSetEventDestination[] __asm__("s_099ebe24");
extern const char sDestination[] __asm__("s_099ebe3c");
extern const char sGetStorageTypes[] __asm__("s_099ebe74");
extern const char sDownload[] __asm__("s_099ebe88");
extern const char sOnGetTelephoneBookTypesExecuteSSSCallFailed[] __asm__("s_099ec020");
extern const char sOnGetTelephoneBookTypesNotAbleToFreeGCFStruct[] __asm__("s_099ec068");
extern const char sOnGetTelephoneBookTypesGetNotGcfStruct[] __asm__("s_099ec0b4");
extern const char sOnDownloadTelephoneBooksTelephoneIsNotKnownAndWillBeIgnored[] __asm__("s_099ec444");
extern const char sOnDownloadTelephoneBooksNotAbleToFreeGCFStruct[] __asm__("s_099ec4a4");
extern const char sOnDownloadTelephoneBooksGetNotGcfStruct[] __asm__("s_099ec4f0");

char **Ctemicphonebookapi::ctrlStrings()
{
    int i = 0;
    CHBTrace trace(&tracePhonebookApi);
    if (!m_connection)
        return 0;
    if (!m_ctrlStrings) {
        m_ctrlStrings = (char **)hbMalloc(12);
        if (!m_ctrlStrings) {
            trace.error(sGetSSSRegistrationMsgNoMemoryForRegistrationMessages);
            return 0;
        }
        for (i = 0; phonebookCtrlMessages[i]; i++) {
            m_ctrlStrings[i] = (char *)hbMalloc(StarRec_PAL_strlen(name()) + StarRec_PAL_strlen(phonebookCtrlMessages[i]));
            if (m_ctrlStrings[i])
                StarRec_PAL_sprintf(m_ctrlStrings[i], phonebookCtrlMessages[i], name());
            else
                trace.error(sGetSSSRegistrationMsgNoMemoryForRegistrationMessagesNormalRegMessage);
        }
        m_ctrlStrings[i] = 0;
    }
    return m_ctrlStrings;
}

int Ctemicphonebookapi::onGetTelephoneBookProperties(CtemicscpCallback *cookie, unsigned count, const int *storages)
{
    int ok = 1;
    CHBString cmd;
    int rc = 0;
    GCFFV *list = 0;
    CHBTrace trace(&tracePhonebookApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sGetProperties);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        rc = GCFStruct_InitListFV(&list, sStorageType);
        if (rc) {
            ok = 0;
        } else {
            for (unsigned i = 0; ((rc == 0) & (i < count)) && storages; i++) {
                switch (storages[i]) {
                case 0:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageSm);
                    break;
                case 1:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageMe);
                    break;
                case 2:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageLd);
                    break;
                case 3:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageMc);
                    break;
                case 4:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageRc);
                    break;
                case 5:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageUd1);
                    break;
                case 6:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageUd2);
                    break;
                default:
                    trace.error(sOnGetTelephoneBookPropertiesTelephoneIsNotKnownAndWillBeIgnored, storages[i]);
                    break;
                }
            }
            if (rc == 0 && GCFStruct_AppendFV(gcf, list) == 0) {
                if (!Ctemicscpapi::send(gcf, cookie))
                    ok = 0;
            }
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnGetTelephoneBookPropertiesNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        trace.error(sOnGetTelephoneBookPropertiesGetNotGcfStruct);
        ok = 0;
    }
    return ok;
}

int Ctemicphonebookapi::onGetTelephoneBookEntries(CtemicscpCallback *cookie, int storage, int start, int end)
{
    int ok = 1;
    int rc = 0;
    CHBString cmd;
    CHBTrace trace(&tracePhonebookApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sGetPhonebook);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        switch (storage) {
        case 0:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageSm);
            break;
        case 1:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageMe);
            break;
        case 2:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageLd);
            break;
        case 3:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageMc);
            break;
        case 4:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageRc);
            break;
        case 5:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageUd1);
            break;
        case 6:
            rc = GCFStruct_AppendIdentFV(gcf, sStorageType, sPbStorageUd2);
            break;
        default:
            trace.error(sOnGetTelephoneBookEntriesNotAbleToAppendStorageI, storage);
            ok = 0;
            break;
        }
        if (rc) {
            trace.error(sOnGetTelephoneBookEntriesNotAbleToAppendStorageType);
            ok = 0;
        }
        if (GCFStruct_AppendIntFV(gcf, sStartIndex, start)) {
            trace.error(sOnGetTelephoneBookEntriesNotAbleToAppendStartindex);
            ok = 0;
        }
        if (GCFStruct_AppendIntFV(gcf, sEndIndex, end)) {
            trace.error(sOnGetTelephoneBookEntriesNotAbleToAppendEndindex);
            ok = 0;
        }
        if (!Ctemicscpapi::send(gcf, cookie))
            ok = 0;
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnGetTelephoneBookEntriesNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        trace.error(sOnGetTelephoneBookEntriesGetNotGcfStruct);
        ok = 0;
    }
    return ok;
}

int Ctemicphonebookapi::onGetTelephoneBookTypes(CtemicscpCallback *)
{
    int ok = 1;
    CHBString cmd;
    CHBTrace trace(&tracePhonebookApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sGetStorageTypes);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (!Ctemicscpapi::send(gcf, 0)) {
            trace.error(sOnGetTelephoneBookTypesExecuteSSSCallFailed);
            ok = 0;
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnGetTelephoneBookTypesNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        trace.error(sOnGetTelephoneBookTypesGetNotGcfStruct);
        ok = 0;
    }
    return ok;
}

int Ctemicphonebookapi::onDownloadTelephoneBooks(CtemicscpCallback *cookie, unsigned count, const int *storages)
{
    int ok = 1;
    CHBString cmd;
    int rc = 0;
    GCFFV *list = 0;
    CHBTrace trace(&tracePhonebookApi);
    if (!m_connection)
        return 0;
    cmd = (CHBString(*m_connection) += sDownload);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        rc = GCFStruct_InitListFV(&list, sStorageType);
        if (rc) {
            ok = 0;
        } else {
            for (unsigned i = 0; ((rc == 0) & (i < count)) && storages; i++) {
                switch (storages[i]) {
                case 0:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageSm);
                    break;
                case 1:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageMe);
                    break;
                case 2:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageLd);
                    break;
                case 3:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageMc);
                    break;
                case 4:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageRc);
                    break;
                case 5:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageUd1);
                    break;
                case 6:
                    rc = GCFStruct_AppendIdentListFV(list, sPbStorageUd2);
                    break;
                default:
                    trace.error(sOnDownloadTelephoneBooksTelephoneIsNotKnownAndWillBeIgnored, storages[i]);
                    break;
                }
            }
            if (rc == 0 && GCFStruct_AppendFV(gcf, list) == 0) {
                if (!Ctemicscpapi::send(gcf, cookie))
                    ok = 0;
            }
        }
        if (GCFStruct_FreeGCFStruct(gcf)) {
            trace.error(sOnDownloadTelephoneBooksNotAbleToFreeGCFStruct);
            ok = 0;
        }
    } else {
        trace.error(sOnDownloadTelephoneBooksGetNotGcfStruct);
        ok = 0;
    }
    return ok;
}

void Ctemicphonebookapi::setEventDestination()
{
    CHBString cmd;
    CHBTrace trace(&tracePhonebookApi);
    if (!m_connection)
        return;
    cmd = (CHBString(*m_connection) += sSetEventDestination);
    GCFStruct *gcf = createGCFStruct(cmd.c_str());
    if (gcf) {
        if (GCFStruct_AppendStringFV(gcf, sDestination, name()) == 0)
            Ctemicscpapi::send(gcf, 0);
        GCFStruct_FreeGCFStruct(gcf);
    }
}
