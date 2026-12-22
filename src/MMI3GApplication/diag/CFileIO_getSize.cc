/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/swdl -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN12CASWDLStringC1Ev=0x08609ac0 _ZN12CASWDLStringC1EPKc=0x08609af8 _ZN12CASWDLStringC1ERKS_=0x08609b84 _ZN12CASWDLStringD1Ev=0x08609ae0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _Znaj=0x0807e760 __udivsi3_i4=0x0804a33c chmod=0x0804a320 remove=0x08049ef8 unlink=0x08049c04 strerror=0x080491bc strncpy=0x0804b1ac strcat=0x0804a8ec opendir=0x0804ba88 readdir=0x08049f4c closedir=0x0804cee0 stat=0x0804c55c */
#include "CHBTrace.h"

extern const CHBTraceInfo s_sizeTrace __asm__("d_09cf5bfc");
extern const char s_nullPointer[] __asm__("s_095d228c");
extern const CHBTraceInfo s_removeTrace __asm__("d_09cf5bf0");
extern const char s_removeNull[] __asm__("s_095d2300");
extern const char s_removeDirectoryFailed[] __asm__("s_095d232c");
extern const char s_removeFileFailed[] __asm__("s_095d236c");
extern const char s_separator[] __asm__("d_095d22b8");

struct CFileStatus {
    int m_0[2];
    int m_size;
    int m_c[8];
    unsigned m_mode;
    int m_30[6];
};

struct CDirectoryEntry {
    int m_0[5];
    char m_name[1];
};

extern "C" {
char *strncpy(char *to, const char *from, unsigned size);
char *strcat(char *to, const char *from);
void *opendir(const char *name);
CDirectoryEntry *readdir(void *directory);
int closedir(void *directory);
int chmod(const char *name, int mode);
int remove(const char *name);
int unlink(const char *name);
char *strerror(int error);
int stat(const char *name, CFileStatus *status);
}

int *errnoAddress() __asm__("FUN_0804acc0");
char *fullPath(char *to, const char *name, unsigned size) __asm__("FUN_08048cb4");

struct CFileIO {
    int getSize(const char *name) __asm__("FUN_086f5820");
    int removeDirectory(const char *name) __asm__("FUN_086f59f8");
    int m_0;
    char m_name[1024];
};

int CFileIO::getSize(const char *name)
{
    CHBTrace trace(&s_sizeTrace);
    if (!name) {
        trace.error(s_nullPointer);
        return -1;
    }
    int total = 0;
    char path[1024];
    if (!fullPath(path, name, sizeof(path)))
        return -1;
    void *directory = opendir(path);
    if (directory) {
        for (;;) {
            CDirectoryEntry *entry = readdir(directory);
            if (!entry)
                break;
            char child[1024];
            strncpy(child, path, sizeof(child));
            strcat(child, s_separator);
            strcat(child, entry->m_name);
            CFileStatus status;
            if (stat(child, &status)) {
                closedir(directory);
                return -1;
            }
            if (entry->m_name[0] == '.')
                continue;
            int isDirectory = (status.m_mode >> 14) & 1;
            if (isDirectory) {
                int size = getSize(child);
                if (size < 0)
                    break;
                total += size;
            } else {
                total += status.m_size;
            }
        }
        closedir(directory);
    }
    return total;
}

int CFileIO::removeDirectory(const char *name)
{
    CHBTrace trace(&s_removeTrace);
    if (!name) {
        trace.error(s_removeNull);
        return 0;
    }
    char path[1024];
    char child[1024];
    if (!fullPath(path, name, sizeof(path)))
        return 1;
    void *directory = opendir(path);
    if (directory) {
        for (;;) {
            CDirectoryEntry *entry = readdir(directory);
            if (!entry)
                break;
            strncpy(child, path, sizeof(child));
            strcat(child, s_separator);
            strcat(child, entry->m_name);
            CFileStatus status;
            if (stat(child, &status)) {
                closedir(directory);
                return 0;
            }
            if (entry->m_name[0] == '.') {
                int isNamed = entry->m_name[1] != '.' && entry->m_name[1] != 0;
                if (!isNamed)
                    continue;
            }
            int isDirectory = (status.m_mode >> 14) & 1;
            if (isDirectory) {
                if (removeDirectory(child) < 0)
                    break;
                chmod(child, 128);
                if (remove(child))
                    trace.error(s_removeDirectoryFailed, child, strerror(*errnoAddress()));
            } else {
                chmod(child, 128);
                if (unlink(child))
                    trace.error(s_removeFileFailed, m_name, strerror(*errnoAddress()));
            }
        }
        closedir(directory);
    }
    chmod(m_name, 128);
    if (remove(name))
        trace.error(s_removeDirectoryFailed, child, strerror(*errnoAddress()));
    return 0;
}
