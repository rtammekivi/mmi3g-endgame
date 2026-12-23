/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: atoi=0x0804c9d8 memcpy=0x08049910 strlen=0x0804cc08 strnicmp=0x0804c2bc */
#include "cdmDbInfo.h"
#include "cdmFileHandle.h"
#include "cdmMutex.h"
#include "cdmPosix.h"
#include "cdmTools.h"
#include "cdmTrace.h"

extern "C" int atoi(const char *text);

int isCdmBusy() __asm__("FUN_08e90300");
const char *getDiscName(int disc) __asm__("FUN_08e99180");
int getCdmLabel(const SCdmFileHandle *file, char *text, int size) __asm__("FUN_08e8c1a8");
int getNavCdTitle(int disc, char *text, int size) __asm__("FUN_08e99644");
int getDbCountOfCdSet(int disc, int *count) __asm__("FUN_08e996e4");
int getDbPartNumberOfCdSet(int disc, int *number) __asm__("FUN_08e998d8");
int isCurrentCdInStandardSet() __asm__("FUN_08e99aa8");
const char *getEmptyLabel() __asm__("FUN_08e99dcc");
int getNavCdLabel(int disc, char *text, int size) __asm__("FUN_08e99de0");
const char *getStandardNavCdLabel() __asm__("FUN_08e99ea8");

extern bool isCountCacheReady __asm__("d_09a5bc44");
extern SCdmMutex countMutex __asm__("d_09d1f660");
extern SCdmFileHandle countStandardRoot __asm__("d_09d1f668");
extern SCdmFileHandle countCurrentRoot __asm__("d_09d1f67c");
extern int standardCount __asm__("d_09d1f690");
extern int currentCount __asm__("d_09d1f694");
extern bool isNumberCacheReady __asm__("d_09a5bc45");
extern SCdmMutex numberMutex __asm__("d_09d1f698");
extern SCdmFileHandle numberStandardRoot __asm__("d_09d1f6a0");
extern SCdmFileHandle numberCurrentRoot __asm__("d_09d1f6b4");
extern int standardNumber __asm__("d_09d1f6c8");
extern int currentNumber __asm__("d_09d1f6cc");
extern char standardLabel[64] __asm__("d_09d1f730");
extern const CNavTraceChannel cdmWarning __asm__("d_09a5bbf4");

extern const char cdtitleText[] __asm__("s_0987d36c");
extern const char noTitleInDbinfoFoundText[] __asm__("s_0987d378");
extern const char cdmGetNavCdDbText[] __asm__("s_0987d3a8");
extern const char cdmGetTotalNumberOfText[] __asm__("s_0987d3e4");
extern const char dbPartNumberText[] __asm__("s_0987d490");
extern const char noTotalDbPartNumberText[] __asm__("s_0987d4a0");
extern const char totalDbPartNumberFoundText[] __asm__("s_0987d4dc");
extern const char cdmGetNavCdDbText2[] __asm__("s_0987d508");
extern const char noDbPartNumberFoundText[] __asm__("s_0987d5b8");
extern const char dbPartNumberFoundDiscText[] __asm__("s_0987d5ec");
extern const char labelOfStandardAndCurrentText[] __asm__("s_0987d610");
extern const char dbPartNumberOfStandardText[] __asm__("s_0987d648");
extern const char totalNumberDbsOfStandardText[] __asm__("s_0987d688");
extern const char currentCdIsPartOfText[] __asm__("s_0987d6cc");
extern const char cdmGetNavCdLabelText[] __asm__("s_0987d810");
extern const char getFilenameFailedForDiscText[] __asm__("s_0987d840");
extern const char emptyText[] __asm__("s_0987d80c");

int getNavCdTitle(int disc, char *text, int size)
{
    if (!isCdmBusy())
        return CDM_FAILED;
    if (CDM_UNLIKELY(text && size))
        *text = 0;
    SCdmDbInfoIterator iterator;
    initDbInfoIterator(&iterator, disc, cdtitleText);
    setDbInfoFlags(&iterator, 7);
    int result = getNextDbInfo(&iterator, text, size);
    if (result == 0)
        return CDM_OK;
    CDM_TRACE(cdmInfo, noTitleInDbinfoFoundText, result);
    return getNavCdLabel(disc, text, size);
}

int getDbCountOfCdSet(int disc, int *count)
{
    if (!isCdmBusy())
        return CDM_FAILED;
    if (!isCountCacheReady) {
        createCdmMutex(&countMutex);
        acquireCdmMutex(&countMutex);
        if (!isCountCacheReady) {
            clearCdmFileHandle(&countStandardRoot, 0);
            clearCdmFileHandle(&countCurrentRoot, 0);
            standardCount = -1;
            currentCount = -1;
            isCountCacheReady = true;
        }
        releaseCdmMutex(&countMutex);
    }
    if (!count) {
        CDM_TRACE(cdmError, cdmGetNavCdDbText);
        return CDM_INVALID_HANDLE;
    }
    SCdmFileHandle root;
    int result = getCdmRoot(&root, disc);
    if (result) {
        short error = result;
        if (error)
            CDM_TRACE(cdmFileError, cdmGetTotalNumberOfText, error, 0xaf, disc);
        return result;
    }
    if (isSameCdmFile(&countStandardRoot, &root)) {
        *count = standardCount;
        return CDM_OK;
    }
    if (isSameCdmFile(&countCurrentRoot, &root)) {
        *count = currentCount;
        return CDM_OK;
    }
    SCdmDbInfoIterator iterator;
    char number[10];
    initDbInfoIterator(&iterator, disc, dbPartNumberText);
    setDbInfoFlags(&iterator, 7);
    result = getNextDbInfo(&iterator, number, sizeof(number));
    if (result) {
        CDM_TRACE(cdmDebug, noTotalDbPartNumberText, getDiscName(disc));
        *count = 0;
    } else {
        for (int i = 0; i < 10; i++) {
            if (number[i] == '/') {
                if (i + 1 < 10)
                    *count = atoi(&number[i + 1]);
                break;
            }
        }
        CDM_TRACE(cdmDebug, totalDbPartNumberFoundText, *count, getDiscName(disc));
    }
    if (disc == 1) {
        memcpy(&countStandardRoot, &root, sizeof(root));
        standardCount = *count;
    } else {
        memcpy(&countCurrentRoot, &root, sizeof(root));
        currentCount = *count;
    }
    return result;
}

int getDbPartNumberOfCdSet(int disc, int *number)
{
    if (!isCdmBusy())
        return CDM_FAILED;
    if (!isNumberCacheReady) {
        createCdmMutex(&numberMutex);
        acquireCdmMutex(&numberMutex);
        if (!isNumberCacheReady) {
            clearCdmFileHandle(&numberStandardRoot, 0);
            clearCdmFileHandle(&numberCurrentRoot, 0);
            standardNumber = -1;
            currentNumber = -1;
            isNumberCacheReady = true;
        }
        releaseCdmMutex(&numberMutex);
    }
    if (!number) {
        CDM_TRACE(cdmError, cdmGetNavCdDbText);
        return CDM_INVALID_HANDLE;
    }
    SCdmFileHandle root;
    int result = getCdmRoot(&root, disc);
    if (result) {
        short error = result;
        if (error)
            CDM_TRACE(cdmFileError, cdmGetNavCdDbText2, error, 0x121, disc);
        return result;
    }
    if (isSameCdmFile(&numberStandardRoot, &root)) {
        *number = standardNumber;
        return CDM_OK;
    }
    if (isSameCdmFile(&numberCurrentRoot, &root)) {
        *number = currentNumber;
        return CDM_OK;
    }
    SCdmDbInfoIterator iterator;
    char text[10];
    initDbInfoIterator(&iterator, disc, dbPartNumberText);
    setDbInfoFlags(&iterator, 7);
    if (getNextDbInfo(&iterator, text, sizeof(text))) {
        CDM_TRACE(cdmDebug, noDbPartNumberFoundText, getDiscName(disc));
        *number = 0;
    } else {
        *number = atoi(text);
        CDM_TRACE(cdmDebug, dbPartNumberFoundDiscText, *number, getDiscName(disc));
    }
    if (disc == 1) {
        memcpy(&numberStandardRoot, &root, sizeof(root));
        standardNumber = *number;
    } else {
        memcpy(&numberCurrentRoot, &root, sizeof(root));
        currentNumber = *number;
    }
    return CDM_OK;
}

int isCurrentCdInStandardSet()
{
    char standard[64];
    char current[64];
    int standardValue = 0;
    int currentValue = 0;
    if (!isCdmBusy())
        return 0;
    getNavCdLabel(1, standard, sizeof(standard));
    getNavCdLabel(0, current, sizeof(current));
    cutExtension(standard);
    cutExtension(current);
    unsigned int length = strlen(standard);
    if (length != strlen(current)) {
        CDM_TRACE(cdmInfo, labelOfStandardAndCurrentText, standard, current);
        return 0;
    }
    if (strnicmp(standard, current, length)) {
        CDM_TRACE(cdmInfo, labelOfStandardAndCurrentText, standard, current);
        return 0;
    }
    getDbPartNumberOfCdSet(1, &standardValue);
    getDbPartNumberOfCdSet(0, &currentValue);
    if (standardValue == currentValue) {
        CDM_TRACE(cdmInfo, dbPartNumberOfStandardText, standardValue, standardValue);
        return 0;
    }
    getDbCountOfCdSet(1, &standardValue);
    getDbCountOfCdSet(0, &currentValue);
    if (standardValue != currentValue) {
        CDM_TRACE(cdmInfo, totalNumberDbsOfStandardText, standardValue, currentValue);
        return 0;
    }
    CDM_TRACE(cdmInfo, currentCdIsPartOfText);
    return 1;
}

int getNavCdLabel(int disc, char *text, int size)
{
    if (CDM_UNLIKELY(text && size))
        *text = 0;
    SCdmFileHandle root;
    int result = getCdmRoot(&root, disc);
    if (result) {
        CDM_TRACE(cdmWarning, cdmGetNavCdLabelText, getDiscName(disc));
        return result;
    }
    result = getCdmLabel(&root, text, size);
    if (result) {
        CDM_TRACE(cdmWarning, getFilenameFailedForDiscText, getDiscName(disc));
        return result;
    }
    return CDM_OK;
}

const char *getStandardNavCdLabel()
{
    const char *label = getEmptyLabel();
    if (*label)
        return label;
    if (getNavCdLabel(1, standardLabel, sizeof(standardLabel)))
        return emptyText;
    return standardLabel;
}
