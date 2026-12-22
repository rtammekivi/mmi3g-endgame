/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: __get_errno_ptr=0x0804acc0 closedir=0x0804cee0 opendir=0x0804ba88 readdir=0x08049f4c rmdir=0x08049ef8 stat=0x0804c55c strcmp=0x0804bcd4 strlen=0x0804cc08 strncpy=0x0804b1ac strstr=0x0804ae2c unlink=0x08049c04 */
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
extern "C" int closedir(_dir *directory);
extern "C" int stat(const char *path, struct stat *status);
extern "C" int unlink(const char *path);
extern "C" int rmdir(const char *path);
extern "C" int *__get_errno_ptr();
extern "C" int strcmp(const char *first, const char *second);
extern "C" unsigned int strlen(const char *text);
extern "C" char *strncpy(char *to, const char *from, unsigned int size);
extern "C" const char *strstr(const char *text, const char *part);
int formatText(char *text, unsigned int size, const char *format, ...) __asm__("FUN_08e85840");

extern const char s_string[] __asm__("s_09425550");
extern const char s_currentDirectory[] __asm__("s_094255d4");
extern const char s_parentDirectory[] __asm__("s_094255d8");
extern const char s_removing[] __asm__("s_094255dc");
extern const char s_removeFailed[] __asm__("s_09425608");
extern const char s_openFailed[] __asm__("s_09425644");
extern const char s_notDirectory[] __asm__("s_09425680");
extern const char s_statFailed[] __asm__("s_094256b8");
extern const char s_notWriteable[] __asm__("s_094256f4");
extern const char s_notUnderRoot[] __asm__("s_09425720");
extern const char s_noPath[] __asm__("s_0942575c");

class CGtmDirAccess {
public:
    int deleteSubDir(const char *path) __asm__("FUN_08233350");

private:
    _dir *m_directory;
    int m_isWriteable;
    char m_root[1024];
};

int CGtmDirAccess::deleteSubDir(const char *path)
{
    int isDeleted = 0;
    if (path) {
        if (m_isWriteable && strlen(path) > strlen(m_root) && strstr(path, m_root)) {
            struct stat status;
            if (stat(path, &status) == 0) {
                if ((status.st_mode & 0xf000) == 0x4000) {
                    _dir *directory = opendir(path);
                    if (directory) {
                        char name[1024];
                        int length = formatText(name, sizeof(name) - 1, s_string, path);
                        if (name[length - 1] != '/')
                            name[length++] = '/';
                        dirent *entry;
                        while ((entry = readdir(directory))) {
                            const char *file = entry->d_name;
                            if (strcmp(file, s_currentDirectory) && strcmp(file, s_parentDirectory)) {
                                navTrace(guidedTourTrace, s_removing, file);
                                strncpy(name + length, file, sizeof(name) - length);
                                unlink(name);
                            }
                        }
                        closedir(directory);
                        if (rmdir(path) == 0)
                            isDeleted = 1;
                        else
                            navTrace(guidedTourTrace, s_removeFailed, path, *__get_errno_ptr());
                    } else {
                        navTrace(guidedTourTrace, s_openFailed, path, *__get_errno_ptr());
                    }
                } else {
                    navTrace(guidedTourTrace, s_notDirectory, path);
                }
            } else {
                navTrace(guidedTourTrace, s_statFailed, path, *__get_errno_ptr());
            }
        } else if (!m_isWriteable) {
            navTrace(gtmFileTrace, s_notWriteable);
        } else {
            navTrace(gtmFileTrace, s_notUnderRoot, path, m_root);
        }
    } else {
        navTrace(gtmFileTrace, s_noPath);
    }
    return isDeleted;
}
