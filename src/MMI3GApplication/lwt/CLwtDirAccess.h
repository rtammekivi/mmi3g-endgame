#ifndef CLWTDIRACCESS_H
#define CLWTDIRACCESS_H

#pragma interface

struct DIR;

class CLwtDirAccess {
public:
    enum { PathSize = 256 };

    CLwtDirAccess();
    ~CLwtDirAccess();

    void setPath(const char *path) __asm__("FUN_08f2002c");
    const char *getPath() const __asm__("FUN_08f18c72");
    int openDir() __asm__("FUN_08f200a4");
    int getNextDirItem(char *item, unsigned size, int *isDirectory, int *isFile) __asm__("FUN_08f20118");
    const char *getNextFile() __asm__("FUN_08f20294");
    const char *getNextDirectory() __asm__("FUN_08f202fc");
    int getFirstDirItem(char *item, unsigned size, int *isDirectory, int *isFile) __asm__("FUN_08f20364");
    int closeDir() __asm__("FUN_08f20054");
    int hasDirectory() __asm__("FUN_08f20438");
    const char *getFirstDirectory() __asm__("FUN_08f203d8");
    const char *getFirstFile() __asm__("FUN_08f2045c");

private:
    DIR *m_directory;
    int m_4;
    char m_path[PathSize];
    char m_filter[PathSize];
    char m_item[PathSize];
};

int isRegularFile(const char *path) __asm__("FUN_08f204bc");

#endif
