#ifndef CDMNAVDBDRIVER_H
#define CDMNAVDBDRIVER_H

#include "cdmDriver.h"

struct SCdmDbInfoIterator;

struct SNavDbEntry {
    int m_index;
    SCdmDriver m_driver;
    SCdmFileHandle m_file;
};

enum {
    NAV_DB_COUNT = 64
};

extern SNavDbEntry navDbEntries[NAV_DB_COUNT] __asm__("d_09d1dc10");

SNavDbEntry *getNavDbEntry(SCdmDriver *driver) __asm__("FUN_08e96f4c");
int getNavDbDriverFileCount(SCdmDriver *driver) __asm__("FUN_08e96fa4");
SNavDbEntry *findUsedNavDbEntry(SNavDbEntry *entry) __asm__("FUN_08e97010");
int getDiscMask(int disc) __asm__("FUN_08e97054");
void setNavDbEntryDiscs(SNavDbEntry *entry, int discs) __asm__("FUN_08e97098");
const SCdmDriverProperties *getNavDbDriverProperties(SCdmDriver *driver) __asm__("FUN_08e970d8");
void updateNavDbDriver(SCdmDriver *driver) __asm__("FUN_08e970fe");
int openNavDbRoot(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e97120");
int getNavDbHandleType(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e971a8");
int getNavDbFileInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes) __asm__("FUN_08e97224");
int getNavDbParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent) __asm__("FUN_08e9738c");
int rewindNavDb(SCdmDriver *driver, SCdmDirectoryIterator *iterator) __asm__("FUN_08e973e8");
int getNextNavDb(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file) __asm__("FUN_08e97460");
int readNavDb(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
    __asm__("FUN_08e97528");
int getNavDbDriverFileRegion(SCdmDriver *driver, const SCdmFileHandle *file, int *start, int *size)
    __asm__("FUN_08e975fc");
int getPhysicalDatabaseFileName(SCdmDriver *driver, const SCdmFileHandle *file, char *name, int size)
    __asm__("FUN_08e976a0");
void ejectNavDb(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e97794");
void cancelNavDb(SCdmDriver *driver) __asm__("FUN_08e97844");
void getNavDbState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e97864");
int checkNavDbReadability(SCdmDriver *driver) __asm__("FUN_08e97884");
int searchNavDb(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
    __asm__("FUN_08e978ac");
void initNavDbDrivers(SCdmDriver *lower) __asm__("FUN_08e97af0");
int copyNavDbEntry(int target, int source) __asm__("FUN_08e97c08");
SCdmDriver *getFirstNavDbDriver() __asm__("FUN_08e97d1c");
SCdmDriver *getNextNavDbDriver(SCdmDriver *driver) __asm__("FUN_08e97d44");
int loadNavDb(const SCdmFileHandle *file, int disc, int *index) __asm__("FUN_08e97d84");
int isNavDbCurrent(SCdmDriver *driver) __asm__("FUN_08e97f98");
int isNavDbOnDisc(SCdmDriver *driver, int disc) __asm__("FUN_08e97ff8");
void addNavDbDisc(int disc, int oldDisc) __asm__("FUN_08e9805c");
void removeNavDbDisc(int disc) __asm__("FUN_08e980f0");
void countNavDbsOnDisc(int disc) __asm__("FUN_08e98168");
int getHandleSecond(const SCdmFileHandle *file) __asm__("FUN_08e981c8");
int rewindNavDbInfo(SCdmDriver *driver, SCdmDbInfoIterator *iterator) __asm__("FUN_08e98208");
int getNextNavDbInfo(SCdmDriver *driver, SCdmDbInfoIterator *iterator, char *text, int size) __asm__("FUN_08e98228");
int getNavDbHeaderLabel(SCdmDriver *driver, char *text, int size) __asm__("FUN_08e9829c");
int getNavDbInfoLabel(SCdmDriver *driver, char *text, int size) __asm__("FUN_08e98324");

#endif
