#ifndef CCDMMULTIDATABASEACCESS_H
#define CCDMMULTIDATABASEACCESS_H

#include "CCdmDatabaseFiles.h"
#include "cdmDriver.h"
#include "cdmFileHandle.h"
#include "cdmLock.h"
#include "cdmTools.h"

extern "C" void *memset(void *target, int value, unsigned int size);

struct SCdmDatabaseState {
    enum { NO_MEDIUM = 1, READY = 4 };

    SCdmDatabaseState() { memset(this, 0, sizeof(*this)); }
    void reset() __asm__("FUN_08e916a2");
    int getChanges() const { return m_changes; }

    int m_state;
    int m_medium;
    int m_8;
    int m_changes;
    int m_isCanceled;
    char m_label[516];
    SCdmLock m_lock;
};

class CCdmMultiDatabaseAccess {
public:
    CCdmMultiDatabaseAccess();

    int init(int isForced) __asm__("FUN_08e919ac");
    int getHandleType(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e917e4");
    int rewind(SCdmDriver *driver, SCdmDirectoryIterator *iterator) __asm__("FUN_08e91838");
    int openRoot(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e91908");
    int getInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
        int *attributes) __asm__("FUN_08e91b4c");
    int getNext(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file) __asm__("FUN_08e91c78");
    int getParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent) __asm__("FUN_08e91d88");
    int read(SCdmDriver *driver, const SCdmFileHandle *file, void *buffer, long long offset, int length)
        __asm__("FUN_08e91e04");
    void getState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e91fb4");

    CCdmDatabaseFiles *getFiles() { return &m_files; }

    friend SCdmDriver *getMultiDatabaseDriver();

private:
    int isReady() const { return m_isReady; }

    int m_isReady;
    int m_count;
    int m_imageType;
    int m_imageModes;
    SCdmDatabaseState m_state;
    CCdmDatabaseFiles m_files;
};

CCdmMultiDatabaseAccess *getMultiDatabaseAccess() __asm__("FUN_08e91710");

const SCdmDriverProperties *getMultiDatabaseProperties(SCdmDriver *driver) __asm__("FUN_08e9176c");
void updateMultiDatabase(SCdmDriver *driver) __asm__("FUN_08e92168");
int openMultiDatabaseRoot(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e9197c");
int getMultiDatabaseHandleType(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e918d8");
int getMultiDatabaseInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes) __asm__("FUN_08e91c28");
int getMultiDatabaseParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
    __asm__("FUN_08e91dcc");
int rewindMultiDatabase(SCdmDriver *driver, SCdmDirectoryIterator *iterator) __asm__("FUN_08e918a8");
int getNextMultiDatabase(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file)
    __asm__("FUN_08e91d50");
int readMultiDatabase(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
    __asm__("FUN_08e91f30");
void ejectMultiDatabase(SCdmDriver *driver, const SCdmFileHandle *root) __asm__("FUN_08e917b4");
void cancelMultiDatabase(SCdmDriver *driver) __asm__("FUN_08e91744");
void getMultiDatabaseState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e92190");
int checkMultiDatabaseReadability(SCdmDriver *driver) __asm__("FUN_08e91f94");
int searchCdmFile(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name, int mode)
    __asm__("FUN_08e9ba24");
SCdmDriver *getMultiDatabaseDriver() __asm__("FUN_08e91a98");

#endif
