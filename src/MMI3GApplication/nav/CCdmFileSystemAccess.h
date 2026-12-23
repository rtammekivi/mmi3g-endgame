#ifndef CCDMFILESYSTEMACCESS_H
#define CCDMFILESYSTEMACCESS_H

#include "CCdmDatabaseFiles.h"
#include "cdmLock.h"
#include "cdmSingleFileDriver.h"

struct SCdmFileSystemState {
    SCdmLock m_lock;
    int m_insertState;
    int m_readState;
    int m_changes;
    int m_1c;
    int m_isCanceled;
};

class CCdmFileSystemAccess : public CCdmDatabaseFiles {
public:
    void cancel(SCdmDriver *driver) __asm__("FUN_08e9bba8");
    int getMedium(SCdmDriver *driver) __asm__("FUN_08e9bbf4");
    const SCdmDriverProperties *getProperties(SCdmDriver *driver) __asm__("FUN_08e9bc30");
    int read(SCdmDriver *driver, int medium, long long offset, void *buffer, int length) __asm__("FUN_08e9bd58");
    void setFileName(const char *name, int modes) __asm__("FUN_08e9bfb0");
    void initDriver(SCdmDriver *driver, SCdmSingleFile *file, const char *name, int modes, int start)
        __asm__("FUN_08e9c090");
    int openDatabase(const char *name) __asm__("FUN_08e9c3a4");
    void getState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e9c54c");
};

SCdmFileSystemState *getFileSystemState() __asm__("FUN_08e9bb50");
CCdmFileSystemAccess *getFileSystemAccess() __asm__("FUN_08e9bc98");
void cancelFileSystem(SCdmDriver *driver) __asm__("FUN_08e9bcf4");
int getFileSystemMedium(SCdmDriver *driver) __asm__("FUN_08e9bccc");
void ejectFileSystem(SCdmDriver *driver) __asm__("FUN_08e9bd1c");
const SCdmDriverProperties *getFileSystemProperties(SCdmDriver *driver) __asm__("FUN_08e9bd30");
int readFileSystem(SCdmDriver *driver, int medium, long long offset, void *buffer, unsigned int length)
    __asm__("FUN_08e9bf34");
int checkFileSystemReadability(SCdmDriver *driver) __asm__("FUN_08e9bf90");
void selectDatabaseName(const char *name, int modes) __asm__("FUN_08e9c060");
void getFileSystemDriverState(SCdmDriver *driver, SCdmDriverState *state) __asm__("FUN_08e9c714");
void updateFileSystem(SCdmDriver *driver) __asm__("FUN_08e9c760");

#endif
