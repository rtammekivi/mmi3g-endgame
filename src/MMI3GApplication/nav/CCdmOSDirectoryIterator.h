#ifndef CCDMOSDIRECTORYITERATOR_H
#define CCDMOSDIRECTORYITERATOR_H

struct DIR;
struct dirent;

class CCdmOSDirectoryIterator {
public:
    enum { PATH_SIZE = 513 };

    enum EState {
        STATE_INVALID,
        STATE_INITIALIZED,
        STATE_FIRST,
        STATE_NEXT,
        STATE_END
    };

    explicit CCdmOSDirectoryIterator(const char *path);
    void init(const char *path) __asm__("FUN_08e9a60c");
    const char *getFirstFileName() __asm__("FUN_08e9a720");
    int isDirectory() __asm__("FUN_08e9a7c4");
    const char *getNextFileName() __asm__("FUN_08e9a7e0");

private:
    char m_path[PATH_SIZE];
    char m_fileName[PATH_SIZE];
    int m_state;
    DIR *m_directory;
    dirent *m_entry;
};

#endif
