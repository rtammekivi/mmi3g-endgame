/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphonebookapi.h"

extern const CHBTraceInfo tracePhonebookApi __asm__("d_09d83590");
void delayMs(int ms) __asm__("FUN_08080784");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *block) __asm__("FUN_0807e3c4");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_0804cc08");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int StarRec_PAL_sprintf(char *dst, const char *format, ...) __asm__("FUN_0804bf58");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sGetProperties[] __asm__("s_099ea810");
extern const char sStorageType[] __asm__("s_099ea820");
extern const char sPbStorageSm[] __asm__("s_099ea830");
extern const char sPbStorageMe[] __asm__("s_099ea840");
extern const char sPbStorageLd[] __asm__("s_099ea850");
extern const char sPbStorageMc[] __asm__("s_099ea860");
extern const char sPbStorageRc[] __asm__("s_099ea870");
extern const char sPbStorageUd1[] __asm__("s_099ea880");
extern const char sPbStorageUd2[] __asm__("s_099ea890");
extern const char sRespGetTelephoneBookPropertiesWasCalled[] __asm__("s_099eb01c");
extern const char sRespGetTelephoneBookPropertiesErrorDetected[] __asm__("s_099eb05c");
extern const char sRespGetTelephoneBookPropertiesTelephonebookHasNotUsefulProperties[] __asm__("s_099eb0a4");
extern const char sRespGetTelephoneBookPropertiesGcfparIsNull[] __asm__("s_099eb104");
extern const char sRespGetTelephoneBookPropertiesCallbackDoesNotWorkedCorrect[] __asm__("s_099eb14c");
extern const char sRespGetTelephoneBookPropertiesCallbackIsNull[] __asm__("s_099eb1a4");
extern const char sGetPhonebook[] __asm__("s_099eb1ec");
extern const char sRespGetTelephoneBookEntriesWasCalled[] __asm__("s_099ebcb0");
extern const char sRespGetTelephoneBookEntriesTelephonebookHasNotUsefulEntries[] __asm__("s_099ebcf0");
extern const char sRespGetTelephoneBookEntriesGcfparIsNull[] __asm__("s_099ebd48");
extern const char sRespGetTelephoneBookEntriesCallbackDoesNotWorkedCorrect[] __asm__("s_099ebd8c");
extern const char sRespGetTelephoneBookEntriesCallbackIsNull[] __asm__("s_099ebde0");
extern const char sSetEventDestination[] __asm__("s_099ebe24");
extern const char sMapGCFMessageToApiS[] __asm__("s_099ebe48");
extern const char sGetStorageTypes[] __asm__("s_099ebe74");
extern const char sDownload[] __asm__("s_099ebe88");
extern const char sPbAvailability[] __asm__("s_099ebe94");
extern const char sMapGCFMessageToApiTheMessageWasNotProceededS[] __asm__("s_099ebea4");
extern const char sRespGetTelephoneBookTypesErrorDetected[] __asm__("s_099ec0f4");
extern const char sRespGetTelephoneBookTypesNotAbleToParseForSI[] __asm__("s_099ec138");
extern const char sRespGetTelephoneBookTypesListTypeIsWrong[] __asm__("s_099ec188");
extern const char sRespGetTelephoneBookTypesNotAbleToParsePStorageListForElementsI[] __asm__("s_099ec1cc");
extern const char sRespGetTelephoneBookTypesResultIsNull[] __asm__("s_099ec22c");
extern const char sRespGetTelephoneBookTypesPStorageListElementIsFromWrongType[] __asm__("s_099ec26c");
extern const char sRespGetTelephoneBookTypesPStorageListElementIsNull[] __asm__("s_099ec2c4");
extern const char sRespGetTelephoneBookTypesStorageTypeIdentifierNotKnownS[] __asm__("s_099ec314");
extern const char sRespGetTelephoneBookTypesGcfparIsNull[] __asm__("s_099ec36c");
extern const char sRespGetTelephoneBookTypesCallbackDoesNotWorkedCorrect[] __asm__("s_099ec3ac");
extern const char sRespGetTelephoneBookTypesCallbackIsNull[] __asm__("s_099ec400");

void Ctemicphonebookapi::respGetTelephoneBookProperties(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                                        CtemicscpCallback *cookie)
{
    CtemicphonebookProperties *properties = 0;
    int count = 0;
    int rc;
    CHBTrace trace(&tracePhonebookApi);
    trace.info(sRespGetTelephoneBookPropertiesWasCalled);
    if (gcf) {
        rc = getErrorCode(gcf);
        if (rc != 1) {
            trace.error(sRespGetTelephoneBookPropertiesErrorDetected);
        } else {
            properties = getInformationTable(gcf, &count);
            if (!properties) {
                trace.error(sRespGetTelephoneBookPropertiesTelephonebookHasNotUsefulProperties);
                rc = 5;
            }
        }
    } else {
        trace.error(sRespGetTelephoneBookPropertiesGcfparIsNull);
        rc = 5;
    }
    if (listener) {
        if (listener->respGetTelephoneBookProperties(rc, count, properties, cookie))
            trace.error(sRespGetTelephoneBookPropertiesCallbackDoesNotWorkedCorrect);
    } else {
        trace.error(sRespGetTelephoneBookPropertiesCallbackIsNull);
    }
    if (properties)
        hbFree(properties);
}

void Ctemicphonebookapi::respGetTelephoneBookEntries(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                                     CtemicscpCallback *cookie)
{
    CtemicphonebookEntry *entries = 0;
    int count = 0;
    int received = 0;
    int rc;
    CHBTrace trace(&tracePhonebookApi);
    trace.info(sRespGetTelephoneBookEntriesWasCalled);
    if (gcf) {
        rc = getErrorCode(gcf);
        if (rc != 1) {
            trace.error(sRespGetTelephoneBookPropertiesErrorDetected);
        } else {
            entries = getTelephoneBookEntries(gcf, &received, &count);
            if (!entries && received) {
                trace.error(sRespGetTelephoneBookEntriesTelephonebookHasNotUsefulEntries);
                rc = 5;
            }
        }
    } else {
        trace.error(sRespGetTelephoneBookEntriesGcfparIsNull);
        rc = 5;
    }
    if (listener) {
        if (listener->respGetTelephoneBookEntries(rc, count, entries, cookie))
            trace.error(sRespGetTelephoneBookEntriesCallbackDoesNotWorkedCorrect);
    } else {
        trace.error(sRespGetTelephoneBookEntriesCallbackIsNull);
    }
    if (entries)
        hbFree(entries);
}

void Ctemicphonebookapi::mapGCFMessageToApi(CtemicscpapiListener *api, const CHBString &name, GCFStruct *gcf,
                                            CtemicscpCallback *cookie)
{
    CtemicphonebookapiListener *listener = 0;
    CHBTrace trace(&tracePhonebookApi);
    trace.info(sMapGCFMessageToApiS, name.c_str());
    if (api)
        listener = (CtemicphonebookapiListener *)api->listener();
    if (((listener == 0) | (gcf == 0)) == 0 && m_connection) {
    if (gcf->type == 2 && gcf->dest->name &&
        StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetProperties).c_str()) == 0)
        respGetTelephoneBookProperties(listener, gcf, cookie);
    else if (gcf->type == 2 && gcf->dest->name &&
        StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetPhonebook).c_str()) == 0)
        respGetTelephoneBookEntries(listener, gcf, cookie);
    else if (gcf->type == 2 && gcf->dest->name &&
        StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sSetEventDestination).c_str()) == 0) {
        if (getErrorCode(gcf) != 1) {
            delayMs(1000);
            setEventDestination();
        }
    } else if (gcf->type == 2 && gcf->dest->name &&
        StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sGetStorageTypes).c_str()) == 0)
        respGetTelephoneBookTypes(listener, gcf, cookie);
    else if (gcf->type == 2 && gcf->dest->name &&
        StarRec_PAL_strcmp(gcf->dest->name, (CHBString(*m_connection) += sDownload).c_str()) == 0)
        respDownloadTelephoneBooks(listener, gcf, cookie);
    else if (gcf->type == 4) {
        if (StarRec_PAL_strcmp(sPbAvailability, gcf->name) == 0)
            eventAvailability(listener, gcf);
    } else if (gcf->type != 5) {
        trace.error(sMapGCFMessageToApiTheMessageWasNotProceededS, name.c_str());
    }
    }
}

void Ctemicphonebookapi::respGetTelephoneBookTypes(CtemicphonebookapiListener *listener, GCFStruct *gcf,
                                                   CtemicscpCallback *cookie)
{
    int *types = 0;
    GCFFV *list = 0;
    unsigned count = 0;
    int rc;
    int err;
    CHBTrace trace(&tracePhonebookApi);
    trace.info(sRespGetTelephoneBookPropertiesWasCalled);
    if (gcf) {
        rc = getErrorCode(gcf);
        if (rc != 1) {
            trace.error(sRespGetTelephoneBookTypesErrorDetected);
        } else {
            err = GCFStruct_GetNextFV4Name(gcf->params, sStorageType, &list);
            if (err) {
                trace.error(sRespGetTelephoneBookTypesNotAbleToParseForSI, sStorageType, err);
                rc = 5;
            } else if (list->valueType != 5) {
                trace.error(sRespGetTelephoneBookTypesListTypeIsWrong);
                rc = 5;
            } else {
                err = GCFStruct_GetListLength(list, &count);
                if (err) {
                    trace.error(sRespGetTelephoneBookTypesNotAbleToParsePStorageListForElementsI, err);
                    rc = 5;
                } else if ((int)count > 0) {
                    types = (int *)hbMalloc(count * sizeof(int));
                    if (!types) {
                        trace.error(sRespGetTelephoneBookTypesResultIsNull);
                        rc = 5;
                    } else {
                        GCFFV *fv = (GCFFV *)list->value;
                        unsigned i = 0;
                        while (fv && ((i < count) & (rc == 1))) {
                            if (fv->valueType != 1) {
                                trace.error(sRespGetTelephoneBookTypesPStorageListElementIsFromWrongType);
                                rc = 5;
                                hbFree(types);
                                types = 0;
                            } else {
                                if (!fv->value) {
                                    trace.error(sRespGetTelephoneBookTypesPStorageListElementIsNull);
                                    rc = 5;
                                    hbFree(types);
                                    types = 0;
                                }
                                else if (StarRec_PAL_strcmp(sPbStorageSm, fv->value) == 0)
                                    types[i] = 0;
                                else if (StarRec_PAL_strcmp(sPbStorageMe, fv->value) == 0)
                                    types[i] = 1;
                                else if (StarRec_PAL_strcmp(sPbStorageLd, fv->value) == 0)
                                    types[i] = 2;
                                else if (StarRec_PAL_strcmp(sPbStorageMc, fv->value) == 0)
                                    types[i] = 3;
                                else if (StarRec_PAL_strcmp(sPbStorageRc, fv->value) == 0)
                                    types[i] = 4;
                                else if (StarRec_PAL_strcmp(sPbStorageUd1, fv->value) == 0)
                                    types[i] = 5;
                                else if (StarRec_PAL_strcmp(sPbStorageUd2, fv->value) == 0)
                                    types[i] = 6;
                                else {
                                    trace.error(sRespGetTelephoneBookTypesStorageTypeIdentifierNotKnownS, fv->value);
                                    rc = 5;
                                    hbFree(types);
                                    types = 0;
                                }
                                fv = fv->next;
                                i++;
                            }
                        }
                    }
                }
            }
        }
    } else {
        trace.error(sRespGetTelephoneBookTypesGcfparIsNull);
        rc = 5;
    }
    unsigned length;
    if (rc == 1) {
        length = count;
    } else {
        length = 0;
        if (types)
            hbFree(types);
        types = 0;
    }
    if (listener) {
        if (listener->respGetTelephoneBookTypes(rc, length, types, cookie))
            trace.error(sRespGetTelephoneBookTypesCallbackDoesNotWorkedCorrect);
    } else {
        trace.error(sRespGetTelephoneBookTypesCallbackIsNull);
    }
    if (types)
        hbFree(types);
}
