/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: strcmp=0x0804bcd4 strncpy=0x0804b1ac strlen=0x0804cc08 stat=0x0804c55c readdir=0x08049f4c rewinddir=0x08049b5c */
extern "C" {
struct DIR;

struct dirent {
    int m_0[5];
    char d_name[1];
};

struct stat {
    int m_0[11];
    unsigned st_mode;
    int m_48[6];
};

int strcmp(const char *first, const char *second);
char *strncpy(char *target, const char *source, unsigned size);
unsigned strlen(const char *text);
int stat(const char *path, struct stat *info);
dirent *readdir(DIR *directory);
void rewinddir(DIR *directory);
}

enum { TYPE_MASK = 0xf000, TYPE_FILE = 0x8000, TYPE_DIRECTORY = 0x4000 };

extern const char textHere[] __asm__("s_09a1ca20");
extern const char textParent[] __asm__("s_09a1ca24");

class CDirectoryReader {
public:
    int next(char *path, unsigned size, int *isDirectory, int *isFile) __asm__("FUN_09386bf8");
    int first(char *path, unsigned size, int *isDirectory, int *isFile) __asm__("FUN_09386d30");
    const char *nextDirectory() __asm__("FUN_09386d80");
    const char *firstEntry() __asm__("FUN_09386de8");
    const char *nextFile() __asm__("FUN_09386e48");

private:
    enum { PathSize = 2048, EntrySize = 1024 };

    DIR *m_directory;
    char m_path[PathSize];
    char m_entry[EntrySize];
};

int CDirectoryReader::next(char *path, unsigned size, int *isDirectory, int *isFile)
{
    int isFound = 0;
    if (path) {
        if (m_directory) {
            struct stat info;
            info.st_mode = 0;
            dirent *entry;
            do {
                entry = readdir(m_directory);
                if (entry) {
                    const char *name = entry->d_name;
                    if (strcmp(textHere, name) && strcmp(textParent, name)) {
                        strncpy(path, m_path, size);
                        unsigned length = strlen(path);
                        int isRoomLeft = length && length < size;
                        if (isRoomLeft && path[length - 1] != '/') {
                            path[length] = '/';
                            length++;
                        }
                        strncpy(path + length, name, size - length);
                        if (stat(path, &info) == 0)
                            isFound = 1;
                    }
                }
                if (!entry)
                    break;
            } while (!isFound);
            if (entry) {
                if ((info.st_mode & TYPE_MASK) == TYPE_FILE)
                    *isFile = 1;
                if ((info.st_mode & TYPE_MASK) == TYPE_DIRECTORY)
                    *isDirectory = 1;
            }
        }
        if (!isFound)
            *path = isFound;
    }
    return isFound;
}

int CDirectoryReader::first(char *path, unsigned size, int *isDirectory, int *isFile)
{
    int isFound = 0;
    if (m_directory) {
        rewinddir(m_directory);
        isFound = next(path, size, isDirectory, isFile);
    }
    return isFound;
}

const char *CDirectoryReader::nextDirectory()
{
    const char *entry = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_entry[0] = 0;
    while (!isDirectory && next(m_entry, EntrySize, &isDirectory, &isFile))
        ;
    if (isDirectory && m_entry[0])
        entry = m_entry;
    return entry;
}

const char *CDirectoryReader::firstEntry()
{
    const char *entry = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_entry[0] = 0;
    if (first(m_entry, EntrySize, &isDirectory, &isFile)) {
        if (isFile)
            entry = m_entry;
        else
            entry = nextDirectory();
    }
    return entry;
}

const char *CDirectoryReader::nextFile()
{
    const char *entry = 0;
    int isDirectory = 0;
    int isFile = 0;
    m_entry[0] = 0;
    while (!isFile && next(m_entry, EntrySize, &isDirectory, &isFile))
        ;
    if (isFile && m_entry[0])
        entry = m_entry;
    return entry;
}
