#ifndef CDMNAVCDDRIVER_H
#define CDMNAVCDDRIVER_H

#include "cdmDriver.h"

enum {
    NAV_CD_FILE_COUNT = 32
};

struct SNavCdData {
    int m_disc;
    int m_medium;
    SCdmDriver *m_drivers[NAV_CD_FILE_COUNT];
    SCdmFileHandle m_files[NAV_CD_FILE_COUNT];
    char m_label[64];
    bool m_isValid;
};

struct SCdmDbInfoIterator;

const SCdmDriverProperties *getNavCdDriverProperties(SCdmDriver *driver) __asm__("FUN_08e984f0");
void updateNavCdDriver(SCdmDriver *driver) __asm__("FUN_08e98516");
int getNavCdHandleType(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e983f4");
int getNavCdLowerFile(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *lowerFile)
    __asm__("FUN_08e98464");
int openNavCdRoot(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e98538");
int getNavCdFileInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes) __asm__("FUN_08e985b4");
int getNavCdFileOffset(SCdmDriver *driver, const SCdmFileHandle *file, int *offset) __asm__("FUN_08e986bc");
int getNavCdPhysicalFileName(SCdmDriver *driver, const SCdmFileHandle *file, char *name, int size)
    __asm__("FUN_08e98750");
int searchNavCd(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
    __asm__("FUN_08e987e0");
int getNavCdParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent) __asm__("FUN_08e988f0");
int rewindNavCd(SCdmDriver *driver, SCdmDirectoryIterator *iterator) __asm__("FUN_08e9894c");
int readNavCd(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
    __asm__("FUN_08e989b4");
void ejectNavCd(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e989f8");
void cancelNavCd(SCdmDriver *driver) __asm__("FUN_08e98a88");
void getNavCdState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e98aa8");
int checkNavCdReadability(SCdmDriver *driver) __asm__("FUN_08e98ac8");
int getNextNavCd(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file) __asm__("FUN_08e98af0");
void clearNavCd(SCdmDriver *driver) __asm__("FUN_08e98cd0");
void initNavCdDriver(SCdmDriver *driver, SNavCdData *data, SCdmDriver *lower, int disc) __asm__("FUN_08e98d30");
void loadNavCd(SCdmDriver *driver) __asm__("FUN_08e98de8");
int rewindNavCdInfo(SCdmDriver *driver, SCdmDbInfoIterator *iterator) __asm__("FUN_08e98ff0");
int getNextNavCdInfo(SCdmDriver *driver, SCdmDbInfoIterator *iterator, char *text, int size) __asm__("FUN_08e99010");

#endif
