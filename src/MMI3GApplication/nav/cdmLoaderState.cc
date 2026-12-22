/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strcmp=0x0804bcd4 strlen=0x0804cc08 */
#include "CNavTrace.h"

extern "C" unsigned int strlen(const char *text);
extern "C" int strcmp(const char *first, const char *second);

void assertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");

extern const char s_loaderFile[] __asm__("s_09426138");
extern const char s_xahPattern[] __asm__("s_094261cc");
extern const char s_noHeader[] __asm__("s_094261d4");

class CFileFinder {
public:
    int init(int mode) __asm__("FUN_08e8bfcc");
    void setPattern(const char *pattern) __asm__("FUN_08e8c4f0");
    int findFirst(char *path, int size) __asm__("FUN_08e8c790");

private:
    int m_values[13];
};

class CXacFinder {
public:
    void find(char *path, int size) __asm__("FUN_08237514");
};

void CXacFinder::find(char *path, int size)
{
    if (!path)
        assertFailed(0, s_loaderFile, 183);
    CFileFinder finder;
    finder.init(1);
    finder.setPattern(s_xahPattern);
    int result = finder.findFirst(path, size);
    if (path) {
        if (result) {
            navTrace(ndlErrorTrace, s_noHeader);
            path[0] = 0;
        }
        path[strlen(path) - 4] = 0;
    }
}

class INdlFile {
public:
    virtual void v0();
    virtual void v1();
    virtual void getPath(char *path, int size);
};

class CNdlFileCompare {
public:
    int update() __asm__("FUN_08236b50");
    int check() __asm__("FUN_08236ab4");

private:
    int m_value;
    int m_state;
    int m_values[3];
    INdlFile *m_file;
    char *m_path;
};

INdlFile *getNdlFile() __asm__("FUN_08235f4c");
const char *getNdlPath(char *path) __asm__("FUN_08235f60");

int CNdlFileCompare::update()
{
    if (!check())
        return -1;
    bool isSame = false;
    if (m_file && m_path) {
        char path[260];
        getNdlFile()->getPath(path, sizeof(path));
        isSame = strcmp(path, getNdlPath(m_path)) == 0;
    }
    m_state = isSame ? 2 : 1;
    return isSame ? 1 : 0;
}
