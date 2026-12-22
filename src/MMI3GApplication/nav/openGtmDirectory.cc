/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 opendir=0x0804ba88 */
#include "CNavTrace.h"

struct _dir;
extern "C" _dir *opendir(const char *path);
extern "C" int *__get_errno_ptr();

extern const char s_openFailed[] __asm__("s_09425784");
extern const char s_alreadyOpen[] __asm__("s_094257b8");

class CGtmDirAccess {
public:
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
