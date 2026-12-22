/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin */
/* asmtree-syms: _ZN13CLwtDirAccessC1Ev=0x08f1ffc0 memset=0x0804b7cc strncpy=0x0804b1ac strcmp=0x0804bcd4 opendir=0x0804ba88 readdir=0x08049f4c __get_errno_ptr=0x0804acc0 */
#include "CLwtDirAccess.h"
#include "lwtTracing.h"

struct SFileStatus {
    int m_0[11];
    unsigned m_mode;
    int m_48[6];

    enum { TypeMask = 0xf000, Directory = 0x4000, RegularFile = 0x8000 };

    int isDirectory() const { return (m_mode & TypeMask) == Directory; }
    int isRegularFile() const { return (m_mode & TypeMask) == RegularFile; }
};

struct SDirectoryEntry {
    int m_0[4];
    short m_16;
    short m_length;
    char m_name[1];
};

extern "C" {
void memset(void *target, int value, unsigned size);
char *strncpy(char *target, const char *source, unsigned size);
int strcmp(const char *first, const char *second);
DIR *opendir(const char *path);
SDirectoryEntry *readdir(DIR *directory);
int *__get_errno_ptr();
}
int getFileStatus(const char *path, SFileStatus *status) __asm__("FUN_0804c55c");

extern const char openFailed[] __asm__("s_09921850");
extern const char alreadyOpen[] __asm__("s_09921884");
extern const char currentDirectory[] __asm__("s_099216a0");
extern const char parentDirectory[] __asm__("s_099216a4");
extern const char statusFailed[] __asm__("s_099218b0");
extern const char notOpen[] __asm__("s_099218ec");
extern const char noItem[] __asm__("s_09921920");

static inline int isPositive(unsigned length)
{
    return length != 0;
}

static inline int isLess(unsigned length, unsigned size)
{
    return length < size;
}

CLwtDirAccess::CLwtDirAccess()
    : m_directory(0), m_4(0)
{
    memset(m_path, 0, sizeof m_path);
    memset(m_filter, 0, sizeof m_filter);
    memset(m_item, 0, sizeof m_item);
    m_path[0] = 0;
    m_filter[0] = 0;
    m_item[0] = 0;
}

void CLwtDirAccess::setPath(const char *path)
{
    if (path)
        strncpy(m_path, path, sizeof m_path);
}

int CLwtDirAccess::openDir()
{
    int isOpen = 0;
    if (!m_directory) {
        m_directory = opendir(m_path);
        if (m_directory)
            isOpen = 1;
        else
            lwtTrace(lwtTraceInfo, openFailed, m_path, *__get_errno_ptr());
    } else {
        lwtTrace(lwtTraceInfo, alreadyOpen, m_path);
    }
    return isOpen;
}

int CLwtDirAccess::getNextDirItem(char *item, unsigned size, int *isDirectory, int *isFile)
{
    SFileStatus status;
    int isFound = 0;
    if (item) {
        if (m_directory) {
            SDirectoryEntry *entry;
            status.m_mode = 0;
            do {
                entry = readdir(m_directory);
                if (entry) {
                    const char *name = entry->m_name;
                    if (strcmp(currentDirectory, name) && strcmp(parentDirectory, name)) {
                        unsigned length = navPrint(item, size, m_path);
                        if ((isPositive(length) & isLess(length, size)) && item[length - 1] != '/')
                            item[length++] = '/';
                        strncpy(item + length, name, size - length);
                        if (!getFileStatus(item, &status))
                            isFound = 1;
                        else
                            lwtTrace(lwtTraceInfo, statusFailed, item, *__get_errno_ptr());
                    }
                }
                if (!entry)
                    break;
            } while (!isFound);
            if (entry) {
                if (status.isRegularFile())
                    *isFile = 1;
                if (status.isDirectory())
                    *isDirectory = 1;
            }
        } else {
            lwtTrace(lwtTraceInfo, notOpen, m_path);
        }
        if (!isFound)
            *item = 0;
    } else {
        lwtTrace(lwtTraceInfo, noItem);
    }
    return isFound;
}

const char *CLwtDirAccess::getNextFile()
{
    const char *item = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_item[0] = 0;
    while (!isFile && getNextDirItem(m_item, sizeof m_item, &isDirectory, &isFile))
        ;
    if (isFile && *m_item)
        item = m_item;
    return item;
}

const char *CLwtDirAccess::getNextDirectory()
{
    const char *item = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_item[0] = 0;
    while (!isDirectory && getNextDirItem(m_item, sizeof m_item, &isDirectory, &isFile))
        ;
    if (isDirectory && *m_item)
        item = m_item;
    return item;
}

const char *CLwtDirAccess::getFirstDirectory()
{
    const char *item = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_item[0] = 0;
    if (getFirstDirItem(m_item, sizeof m_item, &isDirectory, &isFile)) {
        if (isDirectory)
            item = m_item;
        else
            item = getNextDirectory();
    }
    return item;
}

const char *CLwtDirAccess::getFirstFile()
{
    const char *item = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_item[0] = 0;
    if (getFirstDirItem(m_item, sizeof m_item, &isDirectory, &isFile)) {
        if (isFile)
            item = m_item;
        else
            item = getNextFile();
    }
    return item;
}

int isRegularFile(const char *path)
{
    SFileStatus status;
    int isFile = 0;
    if (!getFileStatus(path, &status) && status.isRegularFile())
        isFile = 1;
    return isFile;
}
