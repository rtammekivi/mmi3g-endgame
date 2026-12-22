/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/gcf */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN12Ctemicscpapi4sendEP9GCFStructP17CtemicscpCallback=0x089eb9f4 */
#include "CHBTrace.h"
#include "Ctemicphonebookapi.h"

extern const CHBTraceInfo tracePhonebookApi __asm__("d_09d83590");
extern "C" {
void *hbMalloc(unsigned size) __asm__("FUN_0807e348");
void hbFree(void *block) __asm__("FUN_0807e3c4");
unsigned StarRec_PAL_strlen(const char *s) __asm__("FUN_0804cc08");
int StarRec_PAL_strcmp(const char *a, const char *b) __asm__("FUN_0804b60c");
int StarRec_PAL_sprintf(char *dst, const char *format, ...) __asm__("FUN_0804bf58");
int GCFStruct_GetListLength(GCFFV *list, unsigned *length) __asm__("FUN_0804d27c");
}
extern const char sStorageType[] __asm__("s_099ea820");
extern const char sPbStorageSm[] __asm__("s_099ea830");
extern const char sPbStorageMe[] __asm__("s_099ea840");
extern const char sPbStorageLd[] __asm__("s_099ea850");
extern const char sPbStorageMc[] __asm__("s_099ea860");
extern const char sPbStorageRc[] __asm__("s_099ea870");
extern const char sPbStorageUd1[] __asm__("s_099ea880");
extern const char sPbStorageUd2[] __asm__("s_099ea890");
extern const char sGetInformationTableNotAbleToParseForSI[] __asm__("s_099ea99c");
extern const char sAccessType[] __asm__("s_099ea9e8");
extern const char sAvailability[] __asm__("s_099ea9f4");
extern const char sTotalSize[] __asm__("s_099eaa04");
extern const char sUsedSize[] __asm__("s_099eaa10");
extern const char sOneOfTheListPointerIsZero[] __asm__("s_099eaa1c");
extern const char sGetInformationTableOneListIsNotAList[] __asm__("s_099eaa54");
extern const char sGetInformationTableNotAbleToParsePStorageListForElementsI[] __asm__("s_099eaa98");
extern const char sGetInformationTableNotAbleToParsePAccessTypeListForElementsI[] __asm__("s_099eaaf4");
extern const char sGetInformationTableNotAbleToParsePAvailAbilityListForElementsI[] __asm__("s_099eab54");
extern const char sGetInformationTableNotAbleToParsePTotalSizeListForElementsI[] __asm__("s_099eabb4");
extern const char sGetInformationTableNotAbleToParsePUsedSizeListForElementsI[] __asm__("s_099eac10");
extern const char sGetInformationTableNotAllListHaveTheSameLength[] __asm__("s_099eac6c");
extern const char sGetInformationTablePStorageListElementIsFromWrongType[] __asm__("s_099eacbc");
extern const char sGetInformationTablePStorageListElementIsNull[] __asm__("s_099ead10");
extern const char sGetInformationTablePAccessTypeListElementIsFromWrongType[] __asm__("s_099ead58");
extern const char sGetInformationTablePAccessTypeListElementIsNull[] __asm__("s_099eadb0");
extern const char sGetInformationTablePAvailAbilityListElementIsFromWrongType[] __asm__("s_099eadfc");
extern const char sGetInformationTablePAvailAbilityListElementIsNull[] __asm__("s_099eae54");
extern const char sParseTelephoneInternalTablePCallIDList[] __asm__("s_099eaea0");
extern const char sGetInformationTableStorageTypeIdentifierNotKnownS[] __asm__("s_099eaee0");
extern const char sPbAccessReadOnly[] __asm__("s_099eaf30");
extern const char sPbAccessReadWrite[] __asm__("s_099eaf44");
extern const char sGetInformationTableAccessTypeIdentifierNotKnownS[] __asm__("s_099eaf5c");
extern const char sPbAvail[] __asm__("s_099eafac");
extern const char sPbNotAvail[] __asm__("s_099eafb8");
extern const char sGetInformationTableAvailAbilityTypeIdentifierNotKnownS[] __asm__("s_099eafc8");
extern const char sIndex[] __asm__("s_099eb3e8");
extern const char sGetTelephonebookEntriesNotAbleToParseForSI[] __asm__("s_099eb3f0");
extern const char sName[] __asm__("s_099eb440");
extern const char sTag[] __asm__("d_099eb448");
extern const char sMotherTag[] __asm__("s_099eb44c");
extern const char sNumber[] __asm__("s_099eb458");
extern const char sCategory[] __asm__("s_099eb460");
extern const char sGetTelephonebookEntriesNotAbleToParsePIndexListForElementsI[] __asm__("s_099eb46c");
extern const char sGetTelephonebookEntriesNotAbleToParsePNameListForElementsI[] __asm__("s_099eb4c8");
extern const char sGetTelephonebookEntriesNotAbleToParsePTagListForElementsI[] __asm__("s_099eb524");
extern const char sGetTelephonebookEntriesNotAbleToParsePMotherTagListForElementsI[] __asm__("s_099eb580");
extern const char sGetTelephonebookEntriesNotAbleToParsePNumberListForElementsI[] __asm__("s_099eb5e0");
extern const char sGetTelephonebookEntriesNotAbleToParsePCategoryListForElementsI[] __asm__("s_099eb640");
extern const char sGetTelephonebookEntriesNotAllListHaveTheSameLength[] __asm__("s_099eb6a0");
extern const char sGetTelephonebookEntriesPCategoryListElementIsFromWrongType[] __asm__("s_099eb6f4");
extern const char sGetTelephonebookEntriesPCategoryListElementIsNull[] __asm__("s_099eb74c");
extern const char sPbCatUndefined[] __asm__("s_099eb798");
extern const char sPbCatSim[] __asm__("s_099eb7ac");
extern const char sPbCatPostOfficeBox[] __asm__("s_099eb7b8");
extern const char sPbCatExtendedAddress[] __asm__("s_099eb7d0");
extern const char sPbCatStreet[] __asm__("s_099eb7e8");
extern const char sPbCatLocality[] __asm__("s_099eb7f8");
extern const char sPbCatRegion[] __asm__("s_099eb808");
extern const char sPbCatPostalCode[] __asm__("s_099eb818");
extern const char sPbCatCountry[] __asm__("s_099eb82c");
extern const char sPbCatHomePostOfficeBox[] __asm__("s_099eb83c");
extern const char sPbCatHomeExtendedAddress[] __asm__("s_099eb858");
extern const char sPbCatHomeStreet[] __asm__("s_099eb878");
extern const char sPbCatHomeLocality[] __asm__("s_099eb88c");
extern const char sPbCatHomeRegion[] __asm__("s_099eb8a4");
extern const char sPbCatHomePostalCode[] __asm__("s_099eb8b8");
extern const char sPbCatHomeCountry[] __asm__("s_099eb8d0");
extern const char sPbCatWorkPostOfficeBox[] __asm__("s_099eb8e4");
extern const char sPbCatWorkExtendedAddress[] __asm__("s_099eb900");
extern const char sPbCatWorkStreet[] __asm__("s_099eb920");
extern const char sPbCatWorkLocality[] __asm__("s_099eb934");
extern const char sPbCatWorkRegion[] __asm__("s_099eb94c");
extern const char sPbCatWorkPostalCode[] __asm__("s_099eb960");
extern const char sPbCatWorkCountry[] __asm__("s_099eb978");
extern const char sPbCatOrganisationName[] __asm__("s_099eb98c");
extern const char sPbCatNone[] __asm__("s_099eb9a8");
extern const char sPbCatHome[] __asm__("s_099eb9b4");
extern const char sPbCatWork[] __asm__("s_099eb9c0");
extern const char sPbCatCell[] __asm__("s_099eb9cc");
extern const char sPbCatCar[] __asm__("s_099eb9d8");
extern const char sPbCatPager[] __asm__("s_099eb9e4");
extern const char sPbCatFax[] __asm__("s_099eb9f4");
extern const char sPbCatPref[] __asm__("s_099eba00");
extern const char sPbCatCellCar[] __asm__("s_099eba0c");
extern const char sPbCatCellPref[] __asm__("s_099eba1c");
extern const char sPbCatCarPref[] __asm__("s_099eba30");
extern const char sPbCatCellCarPref[] __asm__("s_099eba40");
extern const char sPbCatPagerPref[] __asm__("s_099eba58");
extern const char sPbCatFaxPref[] __asm__("s_099eba6c");
extern const char sPbCatHomeCell[] __asm__("s_099eba7c");
extern const char sPbCatHomeCar[] __asm__("s_099eba90");
extern const char sPbCatHomeCellCar[] __asm__("s_099ebaa0");
extern const char sPbCatHomeFax[] __asm__("s_099ebab8");
extern const char sPbCatHomePager[] __asm__("s_099ebac8");
extern const char sPbCatHomePref[] __asm__("s_099ebadc");
extern const char sPbCatHomeCellPref[] __asm__("s_099ebaf0");
extern const char sPbCatHomeCellCarPref[] __asm__("s_099ebb08");
extern const char sPbCatHomeCarPref[] __asm__("s_099ebb24");
extern const char sPbCatHomePagerPref[] __asm__("s_099ebb3c");
extern const char sPbCatHomeFaxPref[] __asm__("s_099ebb54");
extern const char sPbCatWorkCell[] __asm__("s_099ebb6c");
extern const char sPbCatWorkCar[] __asm__("s_099ebb80");
extern const char sPbCatWorkCellCar[] __asm__("s_099ebb90");
extern const char sPbCatWorkPager[] __asm__("s_099ebba8");
extern const char sPbCatWorkFax[] __asm__("s_099ebbbc");
extern const char sPbCatWorkPref[] __asm__("s_099ebbcc");
extern const char sPbCatWorkCellPref[] __asm__("s_099ebbe0");
extern const char sPbCatWorkCarPref[] __asm__("s_099ebbf8");
extern const char sPbCatWorkCellCarPref[] __asm__("s_099ebc10");
extern const char sPbCatWorkPagerPref[] __asm__("s_099ebc2c");
extern const char sPbCatWorkFaxPref[] __asm__("s_099ebc44");
extern const char sGetTelephonebookEntriesStorageTypeIdentifierNotKnownS[] __asm__("s_099ebc5c");

CtemicphonebookProperties *Ctemicphonebookapi::getInformationTable(GCFStruct *gcf, int *count)
{
    GCFFV *storages = 0;
    GCFFV *accesses = 0;
    GCFFV *availabilities = 0;
    GCFFV *totalSizes = 0;
    GCFFV *usedSizes = 0;
    unsigned storageCount = 0;
    unsigned accessCount = 0;
    unsigned availabilityCount = 0;
    unsigned totalSizeCount = 0;
    unsigned usedSizeCount = 0;
    int rc;
    CHBTrace trace(&tracePhonebookApi);
    if (((gcf == 0) | (count == 0)) != 0)
        return 0;
    rc = GCFStruct_GetNextFV4Name(gcf->params, sStorageType, &storages);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParseForSI, sStorageType, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sAccessType, &accesses);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParseForSI, sAccessType, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sAvailability, &availabilities);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParseForSI, sAvailability, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sTotalSize, &totalSizes);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParseForSI, sTotalSize, rc);
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sUsedSize, &usedSizes);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParseForSI, sUsedSize, rc);
        return 0;
    }
    if (!storages || !accesses || !availabilities || !totalSizes || !usedSizes) {
        trace.error(sOneOfTheListPointerIsZero);
        return 0;
    }
    if (storages->valueType != 5 || accesses->valueType != 5 || availabilities->valueType != 5 || totalSizes->valueType != 5 || usedSizes->valueType != 5) {
        trace.error(sGetInformationTableOneListIsNotAList);
        return 0;
    }
    rc = GCFStruct_GetListLength(storages, &storageCount);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParsePStorageListForElementsI, rc);
        return 0;
    }
    rc = GCFStruct_GetListLength(accesses, &accessCount);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParsePAccessTypeListForElementsI, rc);
        return 0;
    }
    rc = GCFStruct_GetListLength(availabilities, &availabilityCount);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParsePAvailAbilityListForElementsI, rc);
        return 0;
    }
    rc = GCFStruct_GetListLength(totalSizes, &totalSizeCount);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParsePTotalSizeListForElementsI, rc);
        return 0;
    }
    rc = GCFStruct_GetListLength(usedSizes, &usedSizeCount);
    if (rc) {
        trace.error(sGetInformationTableNotAbleToParsePUsedSizeListForElementsI, rc);
        return 0;
    }
    if (storageCount != accessCount || storageCount != availabilityCount || storageCount != totalSizeCount || storageCount != usedSizeCount) {
        trace.error(sGetInformationTableNotAllListHaveTheSameLength);
        return 0;
    }
    if (!storageCount)
        return 0;
    *count = storageCount;
    CtemicphonebookProperties *properties =
        (CtemicphonebookProperties *)hbMalloc(storageCount * sizeof(CtemicphonebookProperties));
    if (!properties)
        return 0;
    GCFFV *fv;
    unsigned i;
    fv = (GCFFV *)storages->value;
    i = 0;
    trace.info(sParseTelephoneInternalTablePCallIDList);
    for (; fv && i < storageCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            trace.error(sGetInformationTablePStorageListElementIsFromWrongType);
            hbFree(properties);
            return 0;
        }
        if (!fv->value) {
            trace.error(sGetInformationTablePStorageListElementIsNull);
            hbFree(properties);
            return 0;
        }
            if (StarRec_PAL_strcmp(sPbStorageSm, fv->value) == 0)
                properties[i].storage = 0;
            else if (StarRec_PAL_strcmp(sPbStorageMe, fv->value) == 0)
                properties[i].storage = 1;
            else if (StarRec_PAL_strcmp(sPbStorageLd, fv->value) == 0)
                properties[i].storage = 2;
            else if (StarRec_PAL_strcmp(sPbStorageMc, fv->value) == 0)
                properties[i].storage = 3;
            else if (StarRec_PAL_strcmp(sPbStorageRc, fv->value) == 0)
                properties[i].storage = 4;
            else if (StarRec_PAL_strcmp(sPbStorageUd1, fv->value) == 0)
                properties[i].storage = 5;
            else if (StarRec_PAL_strcmp(sPbStorageUd2, fv->value) == 0)
                properties[i].storage = 6;
            else {
                trace.error(sGetInformationTableStorageTypeIdentifierNotKnownS, fv->value);
                hbFree(properties);
                return 0;
            }
    }
    for (fv = (GCFFV *)accesses->value, i = 0; fv && i < storageCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            trace.error(sGetInformationTablePAccessTypeListElementIsFromWrongType);
            hbFree(properties);
            return 0;
        }
        if (!fv->value) {
            trace.error(sGetInformationTablePAccessTypeListElementIsNull);
            hbFree(properties);
            return 0;
        }
            if (StarRec_PAL_strcmp(sPbAccessReadOnly, fv->value) == 0)
                properties[i].access = 0;
            else if (StarRec_PAL_strcmp(sPbAccessReadWrite, fv->value) == 0)
                properties[i].access = 1;
            else {
                trace.error(sGetInformationTableAccessTypeIdentifierNotKnownS, fv->value);
                hbFree(properties);
                return 0;
            }
    }
    for (fv = (GCFFV *)availabilities->value, i = 0; fv && i < storageCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            trace.error(sGetInformationTablePAvailAbilityListElementIsFromWrongType);
            hbFree(properties);
            return 0;
        }
        if (!fv->value) {
            trace.error(sGetInformationTablePAvailAbilityListElementIsNull);
            hbFree(properties);
            return 0;
        }
            if (StarRec_PAL_strcmp(sPbAvail, fv->value) == 0)
                properties[i].availability = 0;
            else if (StarRec_PAL_strcmp(sPbNotAvail, fv->value) == 0)
                properties[i].availability = 1;
            else {
                trace.error(sGetInformationTableAvailAbilityTypeIdentifierNotKnownS, fv->value);
                hbFree(properties);
                return 0;
            }
    }
    for (fv = (GCFFV *)totalSizes->value, i = 0; fv && i < storageCount; fv = fv->next, i++) {
        if (fv->valueType != 3) {
            hbFree(properties);
            return 0;
        }
        properties[i].totalSize = (int)fv->value;
    }
    for (fv = (GCFFV *)usedSizes->value, i = 0; fv && i < storageCount; fv = fv->next, i++) {
        if (fv->valueType != 3) {
            hbFree(properties);
            return 0;
        }
        properties[i].usedSize = (int)fv->value;
    }
    return properties;
}

CtemicphonebookEntry *Ctemicphonebookapi::getTelephoneBookEntries(GCFStruct *gcf, int *failed, int *count)
{
    GCFFV *indexes = 0;
    GCFFV *names = 0;
    GCFFV *tags = 0;
    GCFFV *motherTags = 0;
    GCFFV *numbers = 0;
    GCFFV *categories = 0;
    unsigned indexCount = 0;
    unsigned nameCount = 0;
    unsigned tagCount = 0;
    unsigned motherTagCount = 0;
    unsigned numberCount = 0;
    unsigned categoryCount = 0;
    int rc;
    CHBTrace trace(&tracePhonebookApi);
    if (!failed)
        return 0;
    if (((gcf == 0) | (count == 0)) != 0) {
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sIndex, &indexes);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParseForSI, sIndex, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sName, &names);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParseForSI, sName, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sTag, &tags);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParseForSI, sTag, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sMotherTag, &motherTags);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParseForSI, sMotherTag, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sNumber, &numbers);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParseForSI, sNumber, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetNextFV4Name(gcf->params, sCategory, &categories);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParseForSI, sCategory, rc);
        *failed = 1;
        return 0;
    }
    if (!indexes || !names || !tags || !motherTags || !numbers || !categories) {
        trace.error(sOneOfTheListPointerIsZero);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetListLength(indexes, &indexCount);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParsePIndexListForElementsI, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetListLength(names, &nameCount);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParsePNameListForElementsI, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetListLength(tags, &tagCount);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParsePTagListForElementsI, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetListLength(motherTags, &motherTagCount);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParsePMotherTagListForElementsI, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetListLength(numbers, &numberCount);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParsePNumberListForElementsI, rc);
        *failed = 1;
        return 0;
    }
    rc = GCFStruct_GetListLength(categories, &categoryCount);
    if (rc) {
        trace.error(sGetTelephonebookEntriesNotAbleToParsePCategoryListForElementsI, rc);
        *failed = 1;
        return 0;
    }
    if (indexCount != nameCount || indexCount != tagCount || indexCount != motherTagCount || indexCount != numberCount || indexCount != categoryCount) {
        trace.error(sGetTelephonebookEntriesNotAllListHaveTheSameLength);
        *failed = 1;
        return 0;
    }
    if (!indexCount) {
        *failed = 0;
        return 0;
    }
    *count = indexCount;
    CtemicphonebookEntry *entries = (CtemicphonebookEntry *)hbMalloc(indexCount * sizeof(CtemicphonebookEntry));
    if (!entries) {
        *failed = 1;
        return 0;
    }
    GCFFV *fv;
    unsigned i;
    for (fv = (GCFFV *)categories->value, i = 0; fv && i < categoryCount; fv = fv->next, i++) {
        if (fv->valueType != 1) {
            trace.error(sGetTelephonebookEntriesPCategoryListElementIsFromWrongType);
            hbFree(entries);
            *failed = 1;
            return 0;
        }
        if (!fv->value) {
            trace.error(sGetTelephonebookEntriesPCategoryListElementIsNull);
            hbFree(entries);
            *failed = 1;
            return 0;
        }
            if (StarRec_PAL_strcmp(sPbCatUndefined, fv->value) == 0)
                entries[i].category = 0;
            else if (StarRec_PAL_strcmp(sPbCatSim, fv->value) == 0)
                entries[i].category = 1;
            else if (StarRec_PAL_strcmp(sPbCatPostOfficeBox, fv->value) == 0)
                entries[i].category = 2;
            else if (StarRec_PAL_strcmp(sPbCatExtendedAddress, fv->value) == 0)
                entries[i].category = 3;
            else if (StarRec_PAL_strcmp(sPbCatStreet, fv->value) == 0)
                entries[i].category = 4;
            else if (StarRec_PAL_strcmp(sPbCatLocality, fv->value) == 0)
                entries[i].category = 5;
            else if (StarRec_PAL_strcmp(sPbCatRegion, fv->value) == 0)
                entries[i].category = 6;
            else if (StarRec_PAL_strcmp(sPbCatPostalCode, fv->value) == 0)
                entries[i].category = 7;
            else if (StarRec_PAL_strcmp(sPbCatCountry, fv->value) == 0)
                entries[i].category = 8;
            else if (StarRec_PAL_strcmp(sPbCatHomePostOfficeBox, fv->value) == 0)
                entries[i].category = 9;
            else if (StarRec_PAL_strcmp(sPbCatHomeExtendedAddress, fv->value) == 0)
                entries[i].category = 10;
            else if (StarRec_PAL_strcmp(sPbCatHomeStreet, fv->value) == 0)
                entries[i].category = 11;
            else if (StarRec_PAL_strcmp(sPbCatHomeLocality, fv->value) == 0)
                entries[i].category = 12;
            else if (StarRec_PAL_strcmp(sPbCatHomeRegion, fv->value) == 0)
                entries[i].category = 13;
            else if (StarRec_PAL_strcmp(sPbCatHomePostalCode, fv->value) == 0)
                entries[i].category = 14;
            else if (StarRec_PAL_strcmp(sPbCatHomeCountry, fv->value) == 0)
                entries[i].category = 15;
            else if (StarRec_PAL_strcmp(sPbCatWorkPostOfficeBox, fv->value) == 0)
                entries[i].category = 16;
            else if (StarRec_PAL_strcmp(sPbCatWorkExtendedAddress, fv->value) == 0)
                entries[i].category = 17;
            else if (StarRec_PAL_strcmp(sPbCatWorkStreet, fv->value) == 0)
                entries[i].category = 18;
            else if (StarRec_PAL_strcmp(sPbCatWorkLocality, fv->value) == 0)
                entries[i].category = 19;
            else if (StarRec_PAL_strcmp(sPbCatWorkRegion, fv->value) == 0)
                entries[i].category = 20;
            else if (StarRec_PAL_strcmp(sPbCatWorkPostalCode, fv->value) == 0)
                entries[i].category = 21;
            else if (StarRec_PAL_strcmp(sPbCatWorkCountry, fv->value) == 0)
                entries[i].category = 22;
            else if (StarRec_PAL_strcmp(sPbCatOrganisationName, fv->value) == 0)
                entries[i].category = 23;
            else if (StarRec_PAL_strcmp(sPbCatNone, fv->value) == 0)
                entries[i].category = 24;
            else if (StarRec_PAL_strcmp(sPbCatHome, fv->value) == 0)
                entries[i].category = 25;
            else if (StarRec_PAL_strcmp(sPbCatWork, fv->value) == 0)
                entries[i].category = 26;
            else if (StarRec_PAL_strcmp(sPbCatCell, fv->value) == 0)
                entries[i].category = 27;
            else if (StarRec_PAL_strcmp(sPbCatCar, fv->value) == 0)
                entries[i].category = 28;
            else if (StarRec_PAL_strcmp(sPbCatPager, fv->value) == 0)
                entries[i].category = 29;
            else if (StarRec_PAL_strcmp(sPbCatFax, fv->value) == 0)
                entries[i].category = 30;
            else if (StarRec_PAL_strcmp(sPbCatPref, fv->value) == 0)
                entries[i].category = 31;
            else if (StarRec_PAL_strcmp(sPbCatCellCar, fv->value) == 0)
                entries[i].category = 32;
            else if (StarRec_PAL_strcmp(sPbCatCellPref, fv->value) == 0)
                entries[i].category = 33;
            else if (StarRec_PAL_strcmp(sPbCatCarPref, fv->value) == 0)
                entries[i].category = 34;
            else if (StarRec_PAL_strcmp(sPbCatCellCarPref, fv->value) == 0)
                entries[i].category = 35;
            else if (StarRec_PAL_strcmp(sPbCatPagerPref, fv->value) == 0)
                entries[i].category = 36;
            else if (StarRec_PAL_strcmp(sPbCatFaxPref, fv->value) == 0)
                entries[i].category = 37;
            else if (StarRec_PAL_strcmp(sPbCatHomeCell, fv->value) == 0)
                entries[i].category = 38;
            else if (StarRec_PAL_strcmp(sPbCatHomeCar, fv->value) == 0)
                entries[i].category = 39;
            else if (StarRec_PAL_strcmp(sPbCatHomeCellCar, fv->value) == 0)
                entries[i].category = 40;
            else if (StarRec_PAL_strcmp(sPbCatHomeFax, fv->value) == 0)
                entries[i].category = 41;
            else if (StarRec_PAL_strcmp(sPbCatHomePager, fv->value) == 0)
                entries[i].category = 42;
            else if (StarRec_PAL_strcmp(sPbCatHomePref, fv->value) == 0)
                entries[i].category = 43;
            else if (StarRec_PAL_strcmp(sPbCatHomeCellPref, fv->value) == 0)
                entries[i].category = 44;
            else if (StarRec_PAL_strcmp(sPbCatHomeCellCarPref, fv->value) == 0)
                entries[i].category = 45;
            else if (StarRec_PAL_strcmp(sPbCatHomeCarPref, fv->value) == 0)
                entries[i].category = 46;
            else if (StarRec_PAL_strcmp(sPbCatHomePagerPref, fv->value) == 0)
                entries[i].category = 47;
            else if (StarRec_PAL_strcmp(sPbCatHomeFaxPref, fv->value) == 0)
                entries[i].category = 48;
            else if (StarRec_PAL_strcmp(sPbCatWorkCell, fv->value) == 0)
                entries[i].category = 49;
            else if (StarRec_PAL_strcmp(sPbCatWorkCar, fv->value) == 0)
                entries[i].category = 50;
            else if (StarRec_PAL_strcmp(sPbCatWorkCellCar, fv->value) == 0)
                entries[i].category = 51;
            else if (StarRec_PAL_strcmp(sPbCatWorkPager, fv->value) == 0)
                entries[i].category = 52;
            else if (StarRec_PAL_strcmp(sPbCatWorkPager, fv->value) == 0)
                entries[i].category = 52;
            else if (StarRec_PAL_strcmp(sPbCatWorkFax, fv->value) == 0)
                entries[i].category = 53;
            else if (StarRec_PAL_strcmp(sPbCatWorkPref, fv->value) == 0)
                entries[i].category = 54;
            else if (StarRec_PAL_strcmp(sPbCatWorkCellPref, fv->value) == 0)
                entries[i].category = 55;
            else if (StarRec_PAL_strcmp(sPbCatWorkCarPref, fv->value) == 0)
                entries[i].category = 56;
            else if (StarRec_PAL_strcmp(sPbCatWorkCellCarPref, fv->value) == 0)
                entries[i].category = 57;
            else if (StarRec_PAL_strcmp(sPbCatWorkPagerPref, fv->value) == 0)
                entries[i].category = 58;
            else if (StarRec_PAL_strcmp(sPbCatWorkFaxPref, fv->value) == 0)
                entries[i].category = 59;
            else {
                trace.error(sGetTelephonebookEntriesStorageTypeIdentifierNotKnownS, fv->value);
                entries[i].category = 0;
            }
    }
    for (fv = (GCFFV *)indexes->value, i = 0; fv && i < categoryCount; fv = fv->next, i++) {
        if (fv->valueType != 3) {
            hbFree(entries);
            *failed = 1;
            return 0;
        }
        entries[i].index = (int)fv->value;
    }
    for (fv = (GCFFV *)tags->value, i = 0; fv && i < categoryCount; fv = fv->next, i++) {
        if (fv->valueType != 3) {
            hbFree(entries);
            *failed = 1;
            return 0;
        }
        entries[i].tag = (int)fv->value;
    }
    for (fv = (GCFFV *)motherTags->value, i = 0; fv && i < categoryCount; fv = fv->next, i++) {
        if (fv->valueType != 3) {
            hbFree(entries);
            *failed = 1;
            return 0;
        }
        entries[i].motherTag = (int)fv->value;
    }
    for (fv = (GCFFV *)numbers->value, i = 0; fv && i < categoryCount; fv = fv->next, i++) {
        if (fv->valueType != 2) {
            hbFree(entries);
            *failed = 1;
            return 0;
        }
        entries[i].number = fv->value;
    }
    for (fv = (GCFFV *)names->value, i = 0; fv && i < categoryCount; fv = fv->next, i++) {
        if (fv->valueType != 2) {
            hbFree(entries);
            *failed = 1;
            return 0;
        }
        entries[i].name = fv->value;
    }
    *failed = 0;
    return entries;
}
