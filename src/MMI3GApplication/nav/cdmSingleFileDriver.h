#ifndef CDMSINGLEFILEDRIVER_H
#define CDMSINGLEFILEDRIVER_H

#include "cdmDriver.h"

struct SCdmSingleFile {
    const SCdmDriverProperties *(*m_getProperties)(SCdmDriver *driver);
    void (*m_update)(SCdmDriver *driver);
    int (*m_read)(SCdmDriver *driver, int medium, long long offset, void *buffer, unsigned int length);
    void (*m_eject)(SCdmDriver *driver);
    void (*m_cancel)(SCdmDriver *driver);
    void (*m_getState)(SCdmDriver *driver, SCdmDriverState *state);
    int (*m_checkReadability)(SCdmDriver *driver);
    int (*m_getMedium)(SCdmDriver *driver);
    int m_changeTicks;
    int m_medium;
    int m_28;
    int m_modes;
    int m_30;
    int m_start;
};

int openSingleFileRoot(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e9b4d4");
int resetSingleFile(SCdmDriver *driver, SCdmFileHandle *root) __asm__("FUN_08e9b5e0");
int getSingleFileHandleType(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e9b634");
int getSingleFileInfo(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
    int *attributes) __asm__("FUN_08e9b66c");
int getSingleFileParent(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent)
    __asm__("FUN_08e9b6f0");
int rewindSingleFile(SCdmDriver *driver, SCdmDirectoryIterator *iterator) __asm__("FUN_08e9b72c");
int getNextSingleFile(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file)
    __asm__("FUN_08e9b758");
int readSingleFile(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length)
    __asm__("FUN_08e9b7b0");
void ejectSingleFile(SCdmDriver *driver, const SCdmFileHandle *file) __asm__("FUN_08e9b8c8");
void initSingleFileDriver(SCdmDriver *driver, SCdmSingleFile *file) __asm__("FUN_08e9b91c");

#endif
