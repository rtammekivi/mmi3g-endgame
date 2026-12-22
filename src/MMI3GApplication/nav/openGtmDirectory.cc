/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 mkdir=0x0804d110 opendir=0x0804ba88 readdir=0x08049f4c stat=0x0804c55c strcmp=0x0804bcd4 strncpy=0x0804b1ac */
#include "CNavTrace.h"

struct _dir;
extern "C" _dir *opendir(const char *path);
struct dirent {
    int m_values[5];
    char d_name[1];
};

struct stat {
    int m_values[11];
    int st_mode;
    int m_values2[6];
};

extern "C" dirent *readdir(_dir *directory);
extern "C" int stat(const char *path, struct stat *status);
extern "C" int strcmp(const char *first, const char *second);
extern "C" int *__get_errno_ptr();
extern "C" int mkdir(const char *path, int mode);
int formatText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");
extern "C" char *strncpy(char *to, const char *from, unsigned int size);

extern const CNavTraceChannel fileErrorTrace __asm__("d_09bde0c4");
extern const char s_string[] __asm__("s_09425550");
extern const char s_createFailed[] __asm__("s_09425554");
extern const char s_notWriteable[] __asm__("s_09425590");
extern const char s_noPath[] __asm__("s_094255a0");
extern const char s_createError[] __asm__("s_094255b0");
extern const char s_currentDirectory[] __asm__("s_094255d4");
extern const char s_parentDirectory[] __asm__("s_094255d8");
extern const char s_statFailed[] __asm__("s_094257e4");
extern const char s_notOpen[] __asm__("s_09425820");
extern const char s_noItem[] __asm__("s_09425854");
extern const char s_openFailed[] __asm__("s_09425784");
extern const char s_alreadyOpen[] __asm__("s_094257b8");

inline int areBoth(bool first, bool second)
{
    return first & second;
}

class CGtmDirAccess {
public:
    bool createSubDir(const char *name) __asm__("FUN_08233224");
    bool openDir() __asm__("FUN_08233558");
    const char *getFirstName() __asm__("FUN_08233828");
    const char *getNextName() __asm__("FUN_0823374c");
    bool readFirst(char *name, int size, int *hasName, int *isEnd) __asm__("FUN_082337b4");
    bool readNext(char *name, int size, int *hasName, int *isEnd) __asm__("FUN_082335cc");

private:
    _dir *m_directory;
    int m_state;
    char m_path[1024];
    char m_pattern[1024];
    char m_name[1024];
};

bool CGtmDirAccess::openDir()
{
    bool opened = false;
    if (!m_directory) {
        m_directory = opendir(m_path);
        if (m_directory) {
            opened = true;
        } else {
            navTrace(gtmFileTrace, s_openFailed, m_path, *__get_errno_ptr());
        }
    } else {
        navTrace(gtmFileTrace, s_alreadyOpen, m_path);
    }
    return opened;
}

const char *CGtmDirAccess::getFirstName()
{
    const char *name = 0;
    int hasName = 0;
    int isEnd = 0;
    m_name[0] = 0;
    if (readFirst(m_name, sizeof(m_name), &hasName, &isEnd)) {
        if (hasName)
            name = m_name;
        else
            name = getNextName();
    }
    return name;
}

const char *CGtmDirAccess::getNextName()
{
    const char *name = 0;
    int hasName = 0;
    int isEnd = 0;
    m_name[0] = 0;
    do {
        if (hasName)
            break;
    } while (readNext(m_name, sizeof(m_name), &hasName, &isEnd));
    if (hasName && m_name[0])
        name = m_name;
    return name;
}

bool CGtmDirAccess::createSubDir(const char *name)
{
    bool isCreated = false;
    if (m_state && (name && *name)) {
        char path[1024];
        int length = formatText(path, sizeof(path) - 1, s_string, m_path);
        if (length && path[length - 1] != '/')
            path[length++] = '/';
        strncpy(path + length, name, sizeof(path) - length);
        if (!mkdir(path, 0600))
            isCreated = true;
        else
            navTrace(fileErrorTrace, s_createFailed, path, *__get_errno_ptr());
    } else {
        navTrace(gtmFileTrace, s_createError, m_state ? s_notWriteable : s_noPath);
    }
    return isCreated;
}

bool CGtmDirAccess::readNext(char *name, int size, int *hasName, int *isEnd)
{
    bool isRead = false;
    if (name) {
        if (m_directory) {
            struct stat status;
            status.st_mode = 0;
            dirent *entry;
            do {
                entry = readdir(m_directory);
                if (entry && strcmp(s_currentDirectory, entry->d_name) && strcmp(s_parentDirectory, entry->d_name)) {
                    unsigned int length = formatText(name, size, m_path);
                    if (areBoth(length != 0, size > length) && name[length - 1] != '/')
                        name[length++] = '/';
                    strncpy(name + length, entry->d_name, size - length);
                    if (!stat(name, &status))
                        isRead = true;
                    else
                        navTrace(guidedTourTrace, s_statFailed, name, *__get_errno_ptr());
                }
            } while (entry && !isRead);
            if (entry) {
                if ((status.st_mode & 0xf000) == 0x8000)
                    *isEnd = 1;
                if ((status.st_mode & 0xf000) == 0x4000)
                    *hasName = 1;
            }
        } else {
            navTrace(gtmFileTrace, s_notOpen, m_path);
        }
        if (!isRead)
            name[0] = 0;
    } else {
        navTrace(guidedTourTrace, s_noItem);
    }
    return isRead;
}
