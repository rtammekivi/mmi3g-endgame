#ifndef CCDMDATABASEFILES_H
#define CCDMDATABASEFILES_H

struct SCdmMutex {
    void *m_values[2];
};

int createCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88e3c");
int acquireCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88f4c");
int releaseCdmMutex(SCdmMutex *mutex) __asm__("FUN_08e88ed8");

class CCdmDatabaseFiles {
public:
    enum { MAX_FILES = 32 };

    enum EKind {
        KIND_DATABASE,
        KIND_SINGLE,
        KIND_IMAGE
    };

    struct SFile {
        int m_file;
        int m_checkTime;
        long long m_size;
        char m_region[4];
        char m_name[304];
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
    int read(long long offset, int mode, void *buffer, int length, int index) __asm__("FUN_08e948e0");
    const char *getIniFile() __asm__("FUN_08e93f58");
    void setIniFile(const char *iniFile) __asm__("FUN_08e93590");
    int getImageType() __asm__("FUN_08e93de0");
    int getImageModes() __asm__("FUN_08e93ea8");
    int getImageContainer() __asm__("FUN_08e93e00");
    const char *getName(long index) __asm__("FUN_08e93658");
    int getSize(long index) __asm__("FUN_08e9368e");
    int checkConsistency() __asm__("FUN_08e93f6c");
    int addDirectoryFiles(const char *directory) __asm__("FUN_08e9417c");
    void removeFile(int index) __asm__("FUN_08e94284");
    int fileExists(int file) __asm__("FUN_08e935cc");
    void updateSize(SFile *file) __asm__("FUN_08e93628");

    int getCount() const { return m_count; }
    int getKind() const { return m_kind; }

    int m_isReset;
    SCdmMutex m_mutex;
    int m_c;
    int m_count;
    int m_current;
    int m_kind;
    SFile m_files[MAX_FILES];
    const char *m_iniFile;
};

#endif
