/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 mkdir=0x0804d110 opendir=0x0804ba88 strncpy=0x0804b1ac */
#include "CNavTrace.h"

struct _dir;
extern "C" _dir *opendir(const char *path);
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
extern const char s_openFailed[] __asm__("s_09425784");
extern const char s_alreadyOpen[] __asm__("s_094257b8");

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
