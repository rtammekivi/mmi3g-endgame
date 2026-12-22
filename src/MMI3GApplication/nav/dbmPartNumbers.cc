/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

struct SNavRoot {
    int m_values[5];
    int m_partNumber;
};

enum { MAX_PART_NUMBERS = 16 };

int getStandardPartNumber() __asm__("FUN_08ead72c");
int getPartNumber() __asm__("FUN_08ead768");
int getMountedPartNumber() __asm__("FUN_08ead7ac");
int getRequestedPartNumber() __asm__("FUN_08ead800");
int selectPartNumber(int chunk) __asm__("FUN_08ead574");
int isChunkComplete(int chunk) __asm__("FUN_08ead660");
void requestPartNumber(int number) __asm__("FUN_08ead818");
void unlockPartNumber() __asm__("FUN_08ead894");
int lockPartNumber() __asm__("FUN_08ead8e4");
void releasePartNumber() __asm__("FUN_08ead938");
int loadUnstrippedChunk(int chunk, int layers, int options) __asm__("FUN_08ead9b0");
int waitForStandardPartNumber(int number) __asm__("FUN_08eadad4");
int mountPartNumber(int number) __asm__("FUN_08eadb20");
int mountMajorRoads(int number) __asm__("FUN_08eadbf0");

const char *getChunkName(int chunk) __asm__("FUN_08eb5ba4");
int checkChunk(int chunk) __asm__("FUN_08eb5bf4");
int getPartNumbers(int chunk, int *numbers, int size, int *count) __asm__("FUN_08f4a9a8");
int hasPartNumber(int chunk, int number) __asm__("FUN_08f4a8fc");
int getDiscCount() __asm__("FUN_08f4aa88");
int isDiscAccepted() __asm__("FUN_08eb1740");
int readPartNumber(int *number) __asm__("FUN_08eb1940");
int readStandardPartNumber(int *number) __asm__("FUN_08eb1928");
int openRoot(SNavRoot *root) __asm__("FUN_08eb1788");
int mountRoot(SNavRoot *root) __asm__("FUN_08eb1d88");
int mountRootWithKind(SNavRoot *root, int kind) __asm__("FUN_08eb1da4");
int isDiscSet() __asm__("FUN_08eb3b9c");
int getLoadedLayers(int page, int chunk, int part) __asm__("FUN_08ebd3ec");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int waitForDisc(const char *name) __asm__("FUN_08ec1580");
int loadPage(int page, int chunk, int part, int layers, int options) __asm__("FUN_08ec1724");
int reloadDisc(const char *name) __asm__("FUN_08ec02b8");

extern short isMultiDisc __asm__("d_09a5bdec");
extern int partNumberLocks __asm__("d_09a5bdf0");
extern int requestedPartNumber __asm__("d_09a5bdf4");

extern const char selectDbPartNumberForText[] __asm__("s_09887050");
extern const char dbPartNumberErrorInText[] __asm__("s_0988707c");
extern const char dbPartNumberSelectedForText[] __asm__("s_09887100");
extern const char dbPartNumberErrorInText2[] __asm__("s_09887134");
extern const char dbPartNumberErrorInText3[] __asm__("s_098871b4");
extern const char checkEachDbPartNumberText[] __asm__("s_09887234");
extern const char cdsOfSetCountLessText[] __asm__("s_09887264");
extern const char cdsOfSetCountFeText[] __asm__("s_09887288");
extern const char eachCdOfSetIsText[] __asm__("s_098872bc");
extern const char dbPartNumberOfStandardText[] __asm__("s_098872ec");
extern const char dbPartNumberCounterRequestText[] __asm__("s_0988737c");
extern const char ignoreDbPartNumberRequestText[] __asm__("s_09887414");
extern const char setDbPartNumberRequestText[] __asm__("s_09887438");
extern const char counterLockDbPartNumberText[] __asm__("s_09887458");
extern const char acdbmLoadUnstrippedFeSetText[] __asm__("s_098874e4");
extern const char acdbmLoadUnstrippedFeText[] __asm__("s_09887520");
extern const char acdbmLoadUnstrippedFeWaitText[] __asm__("s_0988753c");
extern const char acdbmLoadUnstrippedFeErrorText[] __asm__("s_09887570");
extern const char acdbmLoadUnstrippedFeFeText[] __asm__("s_09887608");
extern const char acdbmWaitForStandardDbText[] __asm__("s_09887638");
extern const char dbmMountNavcdOfSameText[] __asm__("s_09887660");
extern const char dbmGetRootHandleOfText[] __asm__("s_09887698");
extern const char dbmMountNavcdOfSameText2[] __asm__("s_09887730");
extern const char dbmMountNavcdOfSameText3[] __asm__("s_098877c8");
extern const char dbmMountNavcdOfSameText4[] __asm__("s_09887800");
extern const char dbmMountNavcdOfSameText5[] __asm__("s_0988789c");
extern const char dbmMountNavcdOfSameText6[] __asm__("s_098878e0");
extern const char dbmMountNavcdOfSameText7[] __asm__("s_09887984");
extern const char dbmMountNavcdOfSameText8[] __asm__("s_098879c8");

int selectPartNumber(int chunk)
{
    int numbers[MAX_PART_NUMBERS];
    int count;
    int number = 0;
    navTrace(navInfo, selectDbPartNumberForText, getChunkName(chunk), chunk);
    if (__builtin_expect(!isXacLoaded || chunk < 0, 0) || xacHeader->m_chunkCount <= chunk) {
        navTrace(xacTraceChannel, dbPartNumberErrorInText, -1, 143);
        return 0;
    }
    if (!getPartNumbers(chunk, numbers, MAX_PART_NUMBERS, &count)) {
        if (count > 0) {
            number = numbers[0];
            XAC_INFO(dbPartNumberSelectedForText, number, getChunkName(chunk), chunk);
        } else {
            navTrace(xacTraceChannel, dbPartNumberErrorInText2, -1, 167);
        }
    } else {
        navTrace(xacTraceChannel, dbPartNumberErrorInText3, -1, 173);
    }
    return number;
}

int isChunkComplete(int chunk)
{
    int numbers[MAX_PART_NUMBERS];
    int count;
    int result = -1;
    navTrace(*(const CNavTraceChannel *)0, checkEachDbPartNumberText, getChunkName(chunk), chunk);
    if (checkChunk(chunk) < 0)
        return -1;
    int discs = getDiscCount();
    if (discs <= 0) {
        navTrace(*(const CNavTraceChannel *)0, cdsOfSetCountLessText, discs);
        return -1;
    }
    if (!getPartNumbers(chunk, numbers, MAX_PART_NUMBERS, &count)) {
        do {
            navTrace(*(const CNavTraceChannel *)0, cdsOfSetCountFeText, discs, chunk, count);
        } while (0);
        if (count == discs) {
            result = 0;
            navTrace(navInfo, eachCdOfSetIsText, getChunkName(chunk), chunk);
        } else {
            result = 1;
        }
    }
    return result;
}

int getStandardPartNumber()
{
    int number = -1;
    if (!isDiscAccepted())
        return number;
    if (readPartNumber(&number))
        number = -1;
    return number;
}

int getPartNumber()
{
    if (!isMultiDisc)
        return 0;
    int number = getStandardPartNumber();
    if (number < 0) {
        if (readStandardPartNumber(&number))
            number = 0;
    }
    return number;
}

int getMountedPartNumber()
{
    int number = -1;
    if (!isMultiDisc)
        return 0;
    if (readStandardPartNumber(&number)) {
        navTrace(xacTraceChannel, dbPartNumberOfStandardText, -1, 308);
        number = -1;
    }
    return number;
}

void requestPartNumber(int number)
{
    int current = getRequestedPartNumber();
    if (current > 0) {
        if (current != number)
            XAC_TRACE(dbPartNumberCounterRequestText, -1, 340, partNumberLocks, current, number);
        else
            navTrace(*(const CNavTraceChannel *)0, ignoreDbPartNumberRequestText, number);
        return;
    }
    navTrace(*(const CNavTraceChannel *)0, setDbPartNumberRequestText, number);
    requestedPartNumber = number;
}

void unlockPartNumber()
{
    requestedPartNumber = 0;
    if (partNumberLocks) {
        XAC_TRACE(counterLockDbPartNumberText, -1, 363, partNumberLocks);
        partNumberLocks = 0;
    }
}

int lockPartNumber()
{
    if (!isMultiDisc)
        return 0;
    int number = getRequestedPartNumber();
    if (number <= 0) {
        number = getPartNumber();
        requestPartNumber(number);
    }
    partNumberLocks++;
    return number;
}

void releasePartNumber()
{
    if (isMultiDisc) {
        if (!--partNumberLocks)
            unlockPartNumber();
    }
}

int loadUnstrippedChunk(int chunk, int layers, int options)
{
    layers &= ~getLoadedLayers(-1, chunk, 1);
    if (!layers)
        return 0;
    if (isDiscSet()) {
        int number = getPartNumber();
        if (hasPartNumber(chunk, number) > 0)
            number = selectPartNumber(chunk);
        navTrace(navInfo, acdbmLoadUnstrippedFeSetText, number);
        requestPartNumber(number);
    }
    lockPartNumber();
    int error = waitForDisc(acdbmLoadUnstrippedFeText);
    if (error) {
        if (getLoadError(0))
            navTrace(navInfo, acdbmLoadUnstrippedFeWaitText);
        else
            navTrace(xacTraceChannel, acdbmLoadUnstrippedFeErrorText, error, 495);
    } else {
        error = loadPage(-1, chunk, 1, layers, options);
    }
    releasePartNumber();
    if (error)
        navTrace(navInfo, acdbmLoadUnstrippedFeFeText, chunk, error);
    return error;
}

int waitForStandardPartNumber(int number)
{
    int result = 0;
    if (isDiscSet()) {
        if (getMountedPartNumber() != number)
            result = reloadDisc(acdbmWaitForStandardDbText);
    }
    return result;
}

int mountPartNumber(int number)
{
    SNavRoot root;
    navTrace(navInfo, dbmMountNavcdOfSameText, number);
    int error = openRoot(&root);
    if (error) {
        XAC_TRACE(dbmGetRootHandleOfText, -1, 562, error);
        return (short)error;
    }
    if (readPartNumber(&root.m_partNumber)) {
        root.m_partNumber = -1;
        XAC_TRACE(dbmMountNavcdOfSameText2, -1, 574, root.m_partNumber);
    }
    navTrace(navInfo, dbmMountNavcdOfSameText3, root.m_partNumber, number);
    if (root.m_partNumber < 0 || (number && number != root.m_partNumber)) {
        XAC_TRACE(dbmMountNavcdOfSameText4, -1, 581, root.m_partNumber, number);
        return -1;
    }
    return mountRoot(&root);
}

int mountMajorRoads(int number)
{
    SNavRoot root;
    navTrace(navInfo, dbmMountNavcdOfSameText5, number);
    int error = openRoot(&root);
    if (error) {
        XAC_TRACE(dbmGetRootHandleOfText, -1, 615, error);
        return (short)error;
    }
    if (readPartNumber(&root.m_partNumber)) {
        root.m_partNumber = -1;
        XAC_TRACE(dbmMountNavcdOfSameText6, -1, 627, root.m_partNumber);
    }
    navTrace(navInfo, dbmMountNavcdOfSameText7, root.m_partNumber, number);
    if (root.m_partNumber < 0 || (number && number != root.m_partNumber)) {
        XAC_TRACE(dbmMountNavcdOfSameText8, -1, 634, root.m_partNumber, number);
        return -1;
    }
    return mountRootWithKind(&root, 1);
}
