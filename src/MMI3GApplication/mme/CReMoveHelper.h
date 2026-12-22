#ifndef CREMOVEHELPER_H
#define CREMOVEHELPER_H

#pragma interface

#include "CHBTrace.h"
#include "CHBString.h"

class CGMmeFolder;

class CGMmeFolderList {
public:
    CGMmeFolderList();
    ~CGMmeFolderList();
    int count() const { return m_count; }
    CGMmeFolder *&last() __asm__("FUN_0805f418");
    void removeLast() __asm__("FUN_0805f304");
    void append(const CGMmeFolder *const &folder) __asm__("FUN_0805f580");
    void remove(const CGMmeFolder *const &folder) __asm__("FUN_0807bf28");
    void resize(int count, CGMmeFolder *const &fill) __asm__("FUN_080774b0");
    void clear() { resize(0, 0); }

private:
    int m_count;
    int m_capacity;
    CGMmeFolder **m_folders;
    CGMmeFolder *m_default;
};

enum EFolderDeleteMode {
    FOLDER_DELETE_EMPTY = 0,
    FOLDER_DELETE_ALL = 1,
    FOLDER_DELETE_CONTENTS = 2,
    FOLDER_DELETE_EMPTY_FOLDERS = 3
};

enum EFolderState {
    FOLDER_CREATED = 0,
    FOLDER_SEARCHING = 1,
    FOLDER_SEARCHED = 3,
    FOLDER_DELETED = 4,
    FOLDER_KEPT = 5,
    FOLDER_FAILED = 6
};

enum EFolderResult {
    FOLDER_RESULT_CONTINUE = 1,
    FOLDER_RESULT_DELETED = 3,
    FOLDER_RESULT_KEPT = 4,
    FOLDER_RESULT_WATCHDOG = 5,
    FOLDER_RESULT_ERROR = 6
};

class CGMmeFolder {
public:
    CGMmeFolder(const CHBString &path, unsigned level, CGMmeFolderList *folders, int deleteMode);
    virtual ~CGMmeFolder();
    int process() __asm__("FUN_083ef8c0");
    void childNotDeleted() __asm__("FUN_083eefac");
    const CHBString &path() const { return m_path; }
    static void statistics(int *deleted, int *kept, int *created) __asm__("FUN_083ef00c");
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

private:
    int searchForSubDir() __asm__("FUN_083ef244");
    int deleteMySelf() __asm__("FUN_083ef114");
    const char *stateName(int state) __asm__("FUN_083ef0ac") __attribute__((const));

    static int sDeletedFolders __asm__("d_09a3776c");
    static int sDeletedFiles __asm__("d_09a37768");
    static int sKeptFiles __asm__("d_09a37764");
    static int sKeptFolders __asm__("d_09a37760");
    static unsigned sMaxLevel __asm__("d_09a3775c");
    static int sCreatedFolders __asm__("d_09a37758");

    CHBString m_path;
    unsigned m_level;
    CGMmeFolderList *m_folders;
    int m_state;
    int m_deleteMode;
    unsigned m_keptSubFolders;
    int m_keptFiles;
    int m_directoryOffset;
};

enum EDeleteFolderResult {
    DELETE_FOLDER_OK = 0,
    DELETE_FOLDER_CONTINUE = 1,
    DELETE_FOLDER_ABORTED = 2,
    DELETE_FOLDER_FAILED = 3,
    DELETE_FOLDER_NOT_EMPTY = 4,
    DELETE_FOLDER_DOES_NOT_EXIST = 5
};

class CReMoveHelper {
public:
    CReMoveHelper();
    virtual ~CReMoveHelper();
    int removeFile(const CHBString &path) __asm__("FUN_083ec4d4");
    int createDirectory(const CHBString &path) __asm__("FUN_083ec568");
    int ensureDirectory(const CHBString &path) __asm__("FUN_083ec62c");
    int checkAndCreateDirectoryTree(const CHBString &tree) __asm__("FUN_083ec688");
    int renameFile(const CHBString &from, const CHBString &to) __asm__("FUN_083ec7d4");
    int deleteFolder(const CHBString &path, int deleteMode) __asm__("FUN_083ecad8");
    int deleteFolderContinue(unsigned long long maxTime, int maxLoops) __asm__("FUN_083ecc50");
    int deleteFolderAbort() __asm__("FUN_083ec914");

private:
    CHBString m_basePath;
    CGMmeFolderList m_folders;
};

struct CFileStatus {
    char m_0[44];
    unsigned m_mode;
    char m_48[24];
};

extern "C" int *__get_errno_ptr();
#define errno (*__get_errno_ptr())

int fileStatus(const char *path, CFileStatus *status) __asm__("FUN_0804c55c");
int removeDirectory(const char *path) __asm__("FUN_08049ef8");
int makeDirectory(const char *path, int mode) __asm__("FUN_0804d110");
int removeFile(const char *path) __asm__("FUN_08049c04");
int renameFile(const char *from, const char *to) __asm__("FUN_0804a534");
unsigned long long hbClockTime(unsigned long long *time) __asm__("FUN_080807f0");
unsigned long long hbElapsed(unsigned long long start) __asm__("FUN_08096730");

#endif
