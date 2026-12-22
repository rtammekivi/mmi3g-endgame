#ifndef CDMDRIVER_H
#define CDMDRIVER_H

enum ECdmError {
    CDM_OK = 0,
    CDM_FAILED = -1,
    CDM_INTERNAL_ERROR = -20,
    CDM_INVALID_HANDLE = -21,
    CDM_INVALID_PARAMETER = -22,
    CDM_MEDIUM_CHANGED = -101,
    CDM_NO_ENTRY = -102,
    CDM_JOB_CANCELED = -105
};

enum ECdmHandleType {
    CDM_HANDLE_INVALID,
    CDM_HANDLE_DIRECTORY,
    CDM_HANDLE_FILE
};

struct SCdmDriver;

struct SCdmFileHandle {
    SCdmDriver *m_driver;
    int m_medium;
    int m_entry;
    int m_first;
    int m_second;
};

struct SCdmDirectoryIterator {
    SCdmDriver *m_driver;
    SCdmFileHandle m_directory;
    int m_18;
    int m_position;
};

struct SCdmDriverState {
    int m_state;
    int m_medium;
    int m_isChecked;
};

struct SCdmDriverData {
    void *m_extension;
    SCdmDriver *m_lower;
    int m_8;
    int m_entries;
};

struct SCdmDriver {
    void (*m_eject)(SCdmDriver *driver);
    void (*m_update)(SCdmDriver *driver);
    int (*m_openRoot)(SCdmDriver *driver, SCdmFileHandle *root);
    int (*m_openFile)(SCdmDriver *driver, SCdmFileHandle *file);
    void *m_10;
    int (*m_getHandleType)(SCdmDriver *driver, const SCdmFileHandle *file);
    int (*m_getInfo)(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
        int *attributes);
    int (*m_1c)(SCdmDriver *driver);
    int (*m_getParent)(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent);
    int (*m_rewind)(SCdmDriver *driver, SCdmDirectoryIterator *iterator);
    int (*m_getNext)(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file);
    int (*m_read)(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, int length);
    int (*m_cancel)(SCdmDriver *driver);
    int (*m_34)(SCdmDriver *driver);
    int (*m_getState)(SCdmDriver *driver, SCdmDriverState *state);
    int (*m_3c)(SCdmDriver *driver);
    SCdmDriverData m_data;
};

void clearCdmFileHandle(SCdmFileHandle *file, SCdmDriver *driver) __asm__("FUN_08e9936c");
int copyCdmText(char *text, const char *source, int size, int length) __asm__("FUN_08e9a324");

#endif
