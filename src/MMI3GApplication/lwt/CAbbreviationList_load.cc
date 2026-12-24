/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: strcmp=0x0804bcd4 strncpy=0x0804b1ac fclose=0x0804b98c memset=0x0804b7cc strcpy=0x08048cd0 _ZN17CAbbreviationListC1EPKc=0x09384128 _ZN18CAbbreviationEntryC1Ev=0x09385658 _ZN18CAbbreviationEntryD1Ev=0x0938569a _ZN10CMemoryMapC1Ev=0x0938404c _ZN11CFileReaderC1Ev=0x09384014 */
struct FILE;

extern "C" {
int strcmp(const char *left, const char *right);
char *strncpy(char *target, const char *source, unsigned size);
char *strcpy(char *target, const char *source);
void *memset(void *target, int value, unsigned size);
int fclose(FILE *file);
}

extern const char g_directory[] __asm__("s_09a1c9ac");

class CMemoryMap {
public:
    CMemoryMap();

private:
    int m_0;
};

class CFileReader {
public:
    CFileReader();

private:
    int m_0;
};

class CAbbreviationEntry {
public:
    CAbbreviationEntry();
    ~CAbbreviationEntry();

private:
    int m_0[23];
};

class CAbbreviationList {
public:
    CAbbreviationList(const char *directory);
    int load(const char *language) __asm__("FUN_09384fa8");

private:
    enum { EntryAmount = 64, DirectorySize = 256, LanguageSize = 7, OptionAmount = 13, WordAmount = 768 };

    enum {
        FileMissing = -1,
        HeadInvalid = -2,
        EntriesMissing = -3,
        IndexFailed = -4,
        BufferFailed = -5,
        BufferUsed = -6
    };

    void clear() __asm__("FUN_093842e8");
    FILE *openFile(const char *language) __asm__("FUN_09384464");
    int readHead(FILE *file) __asm__("FUN_09384d68");
    int readEntries(FILE *file, CAbbreviationEntry *entries, int amount) __asm__("FUN_093849f0");
    int storeEntries(const CAbbreviationEntry *entries, int amount) __asm__("FUN_0938483c");
    int createIndex() __asm__("FUN_09384330");

    char m_directory[DirectorySize];
    int m_isLoaded;
    int m_260;
    char m_language[LanguageSize];
    char *m_buffer;
    int m_bufferSize;
    int m_options[OptionAmount];
    int m_words[WordAmount];
    int m_wordAmount;
    CAbbreviationEntry m_entries[EntryAmount];
    int m_index[EntryAmount];
    CMemoryMap m_map;
    CFileReader m_reader;
};

CAbbreviationList::CAbbreviationList(const char *directory)
    : m_directory(), m_isLoaded(0), m_260(0), m_language(), m_buffer(0), m_bufferSize(0), m_options(), m_words(),
      m_wordAmount(0), m_index()
{
    m_language[0] = 0;
    if (directory && *directory) {
        strncpy(m_directory, directory, sizeof m_directory);
    } else {
        memset(m_directory, 0, sizeof m_directory);
        strcpy(m_directory, g_directory);
    }
}

int CAbbreviationList::load(const char *language)
{
    int result = 0;
    if (strcmp(language, m_language) == 0 && m_isLoaded)
        return 0;
    clear();
    strncpy(m_language, language, LanguageSize);
    FILE *file = openFile(language);
    if (file) {
        int amount = 0;
        if (!m_buffer)
            result = BufferUsed;
        if (!readHead(file)) {
            result = HeadInvalid;
        } else if (!result) {
            amount = readEntries(file, m_entries, EntryAmount);
            if (!amount)
                result = EntriesMissing;
        }
        fclose(file);
        if (!result) {
            if (!storeEntries(m_entries, amount))
                result = BufferFailed;
            else if (!createIndex())
                result = IndexFailed;
        }
        m_isLoaded = !result;
    } else {
        result = FileMissing;
    }
    return result;
}
