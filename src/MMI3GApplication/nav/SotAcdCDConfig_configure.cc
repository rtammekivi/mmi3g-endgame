/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strcmp=0x0804bcd4 strrchr=0x0804a550 stricmp=0x0804a764 */
#include "SotAcdCDConfig.h"
#include "SotTrace.h"

struct SCdDirectory {
    int m_0[5];
};

struct SCdIterator {
    int m_0[13];
};

struct SCdEntry {
    int m_0[5];
};

extern const char s_noRoot[] __asm__("s_09925b68");
extern const char s_iteratorFailed[] __asm__("s_09925ba8");
extern const char s_extension[] __asm__("s_09925be0");
extern const char s_extendedFile[] __asm__("s_09925b24");
extern const char s_infoFailed[] __asm__("s_09925be8");
extern const char s_new[] __asm__("s_09925be4");
extern const char s_old[] __asm__("s_09925c24");
extern const char s_configured[] __asm__("s_09925c28");

extern "C" {
char *strrchr(const char *text, int character);
int strcmp(const char *a, const char *b);
int stricmp(const char *a, const char *b);
}

int openCdRoot(SCdDirectory *root) __asm__("FUN_08e8bf1c");
int initCdIterator(SCdIterator *iterator, SCdDirectory *root) __asm__("FUN_08e8c9e4");
void rewindCdIterator(SCdIterator *iterator, int index) __asm__("FUN_08e8c4f0");
int nextCdEntry(SCdIterator *iterator, SCdEntry *entry) __asm__("FUN_08e8c6a0");
int cdEntryInfo(SCdEntry *entry, int flags, char *name, int nameSize, unsigned int *size, int *time)
    __asm__("FUN_08e8c130");

int SotAcdCDConfig::configure()
{
    unsigned char count = 0;
    SCdIterator iterator;
    char name[24];
    SCdEntry entry;
    SCdDirectory root;
    unsigned int size;
    int time;

    m_isNew = 0;
    if (openCdRoot(&root)) {
        sotTrace(&sotError, s_noRoot);
        return 0;
    }
    if (initCdIterator(&iterator, &root)) {
        sotTrace(&sotError, s_iteratorFailed);
        return 0;
    }
    rewindCdIterator(&iterator, 0);
    while (!nextCdEntry(&iterator, &entry)) {
        if (cdEntryInfo(&entry, 0, name, sizeof name, &size, &time)) {
            sotTrace(&sotError, s_infoFailed);
            return 0;
        }
        if (count < MaxFiles) {
            char *extension = strrchr(name, '.');
            if (extension && !stricmp(extension + 1, s_extension)) {
                if (time != m_files[count].time() || size != m_files[count].size()
                    || strcmp(m_files[count].name(), name)) {
                    m_isNew = 1;
                    m_files[count].set(name, 2, 2, 0, 1, 5);
                    m_files[count].setTime(time);
                    m_files[count].setSize(size);
                }
                count++;
            }
        }
    }
    if (count < MaxFiles) {
        if (m_files[count].time() != 0 || m_files[count].size() != 0x10000
            || strcmp(m_files[count].name(), s_extendedFile)) {
            m_isNew = 1;
            m_files[count].set(s_extendedFile, 3, 2, 0, 1, 10);
            m_files[count].setTime(0);
            m_files[count].setSize(0x10000);
        }
        count++;
    }
    if (m_count != count) {
        m_count = count;
        m_isNew = 1;
    }
    sotTrace(&sotDebug, s_configured, isNew() ? s_new : s_old, this->count());
    return 1;
}
