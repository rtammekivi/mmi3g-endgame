#ifndef CLWTSDSFILEIO_H
#define CLWTSDSFILEIO_H

#pragma interface

#include "CISLitColumns.h"

struct FILE;
struct DIR;
class CLwtSDSFilePart;
class CLwtSDSFileText;

struct SLwtDirectoryEntry {
    int m_0[4];
    short m_16;
    short m_length;
    char m_name[1];
};

class CLwtSDSFileIO {
public:
    enum { NameSize = 384, PathSize = 896, DirectorySize = 512, FileSize = 256 };
    enum { DirectoryCity = 1, DirectoryCityStreets = 271 };

    CLwtSDSFileIO();
    ~CLwtSDSFileIO();

    int getType() const __asm__("FUN_08f18c50");
    const char *getDirectory() const __asm__("FUN_08f18c60");
    static const char *getColumnName(unsigned column) __asm__("FUN_08f2380c");
    static const char *getFormatName(unsigned format) __asm__("FUN_08f23834");
    static const char *getFileExtension(unsigned format) __asm__("FUN_08f2385c");
    static const char *getOptionName(unsigned option) __asm__("FUN_08f23880");
    int openFile() __asm__("FUN_08f23990");
    int closeFile() __asm__("FUN_08f23a00");
    int openFileForRead(const char *name, const char *directory) __asm__("FUN_08f23a24");
    int read(char *buffer, int size) __asm__("FUN_08f23af4");
    int readAt(int offset, char *buffer, int size) __asm__("FUN_08f23b64");
    int write(CLwtSDSFilePart &part) __asm__("FUN_08f23bb0");
    int write(CLwtSDSFileText &text) __asm__("FUN_08f23bb0");
    int deleteFile(const char *name) __asm__("FUN_08f23bf4");
    void setFileName(const char *name) __asm__("FUN_08f23c20");
    const char *getFileName() const __asm__("FUN_08f23c40");
    int isReadable(const char *path) __asm__("FUN_08f23c60");
    int buildPath(char *path, int size, int hasFileName) __asm__("FUN_08f23c98");
    int isExisting() __asm__("FUN_08f23d30");
    const char *findFile(const char *name) __asm__("FUN_08f23d84");
    void buildFileName() __asm__("FUN_08f23df4");
    const char *getFirstFilename() __asm__("FUN_08f23e18");
    const char *getNextFilename() __asm__("FUN_08f23eb8");
    int getDirectoryType(int column) __asm__("FUN_08f23f00");
    int convertLocationName(const char *name, char *text) __asm__("FUN_08f23f70");
    int setLocation(const CISLitColumns &location, const char *extension, const char *language, int number) __asm__("FUN_08f2403c");

private:
    void closeDirectory();

    FILE *m_file;
    int m_type;
    int m_subType;
    char m_directory[128];
    char m_root[128];
    char m_subDirectory[DirectorySize];
    char m_name[FileSize];
    char m_fileName[NameSize];
    char m_defaultName[NameSize];
    DIR *m_directoryHandle;
    SLwtDirectoryEntry *m_entry;
};

#endif
