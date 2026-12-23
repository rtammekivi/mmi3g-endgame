/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
#include "navDatabase.h"

enum { NAV_CD = 1, FILE_NAME_SIZE = 24 };

struct SCdmIterator {
    int m_0[13];
};

int openNavCdDirectory(SCdmIterator *iterator, int disc) __asm__("FUN_08e8bfcc");
void cancelCdJob(int kind) __asm__("FUN_08e8bd20");
int getMessageState(int kind, int *phase) __asm__("FUN_08e8bcc0");
int getCdFileInfo(const char *path, int a, int b, int c, int *size, void *info) __asm__("FUN_08e8c130");
int printText(char *text, int size, const char *format, ...) __asm__("FUN_08e85840");
int navSleep(int milliseconds) __asm__("FUN_08e880d8");
int getLoadError(int error) __asm__("FUN_08ebdc9c");
int isNavCdMissing(char *state) __asm__("FUN_08eb1770");
int getNextFile(SCdmIterator *iterator, char *name, int size) __asm__("FUN_08eb180c");
int getFilePath(SCdmIterator *iterator, char *path, const char *name) __asm__("FUN_08eb1820");
void setFileFilter(SCdmIterator *iterator, const char *name) __asm__("FUN_08eb1834");
int showCdState(const char *text) __asm__("FUN_08eb235c");
const char *searchFile(const char *name) __asm__("FUN_08eb1848");
void cancelLoading() __asm__("FUN_08eb19e4");
int waitForNavCd(const char *name, int isTraced) __asm__("FUN_08eb2384");
int getFileInfo(const char *name, int disc, char *path, int *size, void *info) __asm__("FUN_08eb2454");

extern SCdmIterator fileIterator __asm__("d_09d22c88");
extern char foundFile[24] __asm__("d_09d22cbc");

extern const char searchForFileText[] __asm__("s_0988b004");
extern const char cdmGetDirectoryIteratorOfText[] __asm__("s_0988b01c");
extern const char searchForNextFileText[] __asm__("s_0988b0ac");
extern const char noFileFoundInDBText[] __asm__("s_0988b0c4");
extern const char noMoreFilesFoundText[] __asm__("s_0988b0e0");
extern const char foundInDBText[] __asm__("s_0988b0f4");
extern const char unexpectedCdJobStateText[] __asm__("s_0988b2d8");
extern const char repeatingCancelAfterSec100JobText[] __asm__("s_0988b358");
extern const char cdmJobCanceledWithinSec100Text[] __asm__("s_0988b38c");
extern const char navcdDirectoryAlreadyLoadedText[] __asm__("s_0988bb64");
extern const char openCdText[] __asm__("s_0988bbbc");
extern const char navcdDirectoryIsNowLoadedText[] __asm__("s_0988bb88");
extern const char navcdDirectoryIsNotYetText[] __asm__("s_0988bbc8");
extern const char canceledText[] __asm__("s_0988bbac");
extern const char retrieveCdText[] __asm__("s_0988bbf0");
extern const char retrievingDirectoryOfDiscFailedText[] __asm__("s_0988bbfc");
extern const char noIteratorForDiscText[] __asm__("s_0988bc88");
extern const char fileNotFoundOnDiscText[] __asm__("s_0988bd04");
extern const char getInfoFailedForOnText[] __asm__("s_0988bd88");

const char *searchFile(const char *name)
{
    if (name) {
        navTrace(navInfo, searchForFileText, name);
        int error = openNavCdDirectory(&fileIterator, NAV_CD);
        if (error) {
            if ((short)error)
                navTrace(xacTraceChannel, cdmGetDirectoryIteratorOfText, (short)error, 670);
            return 0;
        }
        setFileFilter(&fileIterator, name);
    } else {
        navTrace(*(const CNavTraceChannel *)0, searchForNextFileText);
    }
    if (getNextFile(&fileIterator, foundFile, FILE_NAME_SIZE)) {
        if (name)
            navTrace(navInfo, noFileFoundInDBText, name);
        else
            navTrace(navInfo, noMoreFilesFoundText);
        return 0;
    }
    navTrace(navInfo, foundInDBText, foundFile);
    return foundFile;
}

void cancelLoading()
{
    int count = 0;
    int isDone = 0;
    int time = 0;
    int state;
    cancelCdJob(1);
    do {
        int phase;
        navSleep(5);
        state = getMessageState(1, &phase);
        if (state) {
            if (state >= 0) {
                if (state == 4 || state == 5)
                    isDone = 1;
            }
        } else {
            XAC_TRACE(unexpectedCdJobStateText, -1, 1618, state > 0);
            isDone = 1;
        }
        if (isDone != 1 && __builtin_expect(count % 201 == 0 && count > 200, 0)) {
            navTrace(navInfo, repeatingCancelAfterSec100JobText, time, state);
            cancelCdJob(1);
        }
        count++;
        time += 5;
    } while (isDone != 1);
    navTrace(navInfo, cdmJobCanceledWithinSec100Text, count * 5, state);
}

int waitForNavCd(const char *name, int isTraced)
{
    char state[20];
    char text[32];
    int error = 0;
    if (!isNavCdMissing(state)) {
        if (isTraced)
            navTrace(navInfo, navcdDirectoryAlreadyLoadedText, name);
    } else {
        for (;;) {
            printText(text, 30, openCdText, name);
            showCdState(text);
            if (!isNavCdMissing(state)) {
                navTrace(navInfo, navcdDirectoryIsNowLoadedText, name);
                break;
            }
            navTrace(navInfo, navcdDirectoryIsNotYetText, name);
            error = getLoadError(0);
            if (error) {
                navTrace(navInfo, canceledText, name);
                break;
            }
            navSleep(100);
        }
    }
    return error;
}

int getFileInfo(const char *name, int disc, char *path, int *size, void *info)
{
    SCdmIterator iterator;
    char buffer[20];
    if (!path)
        path = buffer;
    if (disc == NAV_CD && waitForNavCd(retrieveCdText, 0)) {
        XAC_TRACE(retrievingDirectoryOfDiscFailedText, -1, 504, disc);
        return -1;
    }
    int error = openNavCdDirectory(&iterator, disc);
    if (error) {
        if ((short)error)
            XAC_TRACE(noIteratorForDiscText, (short)error, 513, disc);
        return error;
    }
    error = getFilePath(&iterator, path, name);
    if (error) {
        if ((short)error)
            XAC_TRACE(fileNotFoundOnDiscText, (short)error, 522, name, disc);
        return error;
    }
    error = getCdFileInfo(path, 0, 0, 0, size, info);
    if (error) {
        if ((short)error)
            XAC_TRACE(getInfoFailedForOnText, (short)error, 528, name, disc);
        return error;
    }
    return 0;
}
