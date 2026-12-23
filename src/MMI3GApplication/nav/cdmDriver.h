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

struct SCdmDriverProperties {
    int m_bufferAlignment;
    int m_offsetAlignment;
    int m_lengthAlignment;
};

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
    int m_lowerPosition;
    int m_values[4];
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
    const SCdmDriverProperties *(*m_getProperties)(SCdmDriver *driver);
    void (*m_update)(SCdmDriver *driver);
    int (*m_openRoot)(SCdmDriver *driver, SCdmFileHandle *root);
    int (*m_openFile)(SCdmDriver *driver, SCdmFileHandle *file);
    int (*m_reset)(SCdmDriver *driver);
    int (*m_getHandleType)(SCdmDriver *driver, const SCdmFileHandle *file);
    int (*m_getInfo)(SCdmDriver *driver, const SCdmFileHandle *file, int *type, char *name, int size, int *length,
        int *attributes);
    int (*m_search)(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file, const char *name,
        int mode);
    int (*m_getParent)(SCdmDriver *driver, const SCdmFileHandle *file, SCdmFileHandle *parent);
    int (*m_rewind)(SCdmDriver *driver, SCdmDirectoryIterator *iterator);
    int (*m_getNext)(SCdmDriver *driver, SCdmDirectoryIterator *iterator, SCdmFileHandle *file);
    int (*m_read)(SCdmDriver *driver, const SCdmFileHandle *file, long long offset, void *buffer, unsigned int length);
    void (*m_eject)(SCdmDriver *driver, const SCdmFileHandle *root);
    void (*m_cancel)(SCdmDriver *driver);
    void (*m_getState)(SCdmDriver *driver, SCdmDriverState *state);
    int (*m_checkReadability)(SCdmDriver *driver);
    SCdmDriverData m_data;
};

#endif
