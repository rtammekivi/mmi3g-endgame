#ifndef CCDMDATABASEFILES_H
#define CCDMDATABASEFILES_H

#include "cdmMutex.h"

class CCdmDatabaseFiles {
public:
    enum { MAX_FILES = 32 };

    enum EKind {
        KIND_NONE,
        KIND_SINGLE,
        KIND_MULTIPLE,
        KIND_IMAGE
    };

    enum {
        REGION_SIZE = 4,
        REGION_OFFSET = 8,
        NAME_SIZE = 300
    };

    struct SFile {
        int m_file;
        int m_changeTime;
        long long m_size;
        int m_region;
        char m_name[NAME_SIZE];
        int m_failTime;
    };

    CCdmDatabaseFiles();

    void reset(int isForced) __asm__("FUN_08e939c4");
    int isOpen() __asm__("FUN_08e93960");
    void closeFiles() __asm__("FUN_08e93830");
    int readIniFile(const char *iniFile) __asm__("FUN_08e93ab8");
    int openFiles() __asm__("FUN_08e94368");
    int areFilesReadable() __asm__("FUN_08e94574");
    int checkReadability() __asm__("FUN_08e94860");
    int check(int index) __asm__("FUN_08e94740");
    int read(long long offset, int start, void *buffer, int length, int index) __asm__("FUN_08e948e0");
    const char *getIniFile() __asm__("FUN_08e93f58");
    void setIniFile(const char *iniFile) __asm__("FUN_08e93590");
    int getImageType() __asm__("FUN_08e93de0");
    int getImageModes() __asm__("FUN_08e93ea8");
    int getImageContainer() __asm__("FUN_08e93e00");
    const char *getName(long index) __asm__("FUN_08e93658");
    int getSize(long index) __asm__("FUN_08e9368e");
    int addPath(const char *path) __asm__("FUN_08e93cf4");
    int setDatabaseName(const char *name) __asm__("FUN_08e94638");
    int isDiskFailure() __asm__("FUN_08e94628") __attribute__((const));
    int checkConsistency() __asm__("FUN_08e93f6c");
    void addDirectoryFiles(const char *directory) __asm__("FUN_08e9417c");
    void removeFile(int index) __asm__("FUN_08e94284");
    int fileExists(int file) __asm__("FUN_08e935cc");
    void updateSize(SFile *file) __asm__("FUN_08e93628");

    int getCount() const { return m_count; }
    int getKind() const { return m_kind; }

    int m_isReset;
    SCdmMutex m_mutex;
    int m_isDevice;
    int m_count;
    int m_current;
    int m_kind;
    SFile m_files[MAX_FILES];
    const char *m_iniFile;
};

#endif
