/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: memcpy=0x08049910 strlen=0x0804cc08 strstr=0x0804ae2c fopen=0x0804b778 _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN16CDirectoryReaderC1Ev=0x09386ab8 _ZN16CDirectoryReaderD1Ev=0x09386ba8 */
struct FILE;

extern "C" {
unsigned strlen(const char *text);
char *strstr(const char *text, const char *part);
FILE *fopen(const char *path, const char *mode);
}

extern const char g_fileEnd[] __asm__("s_09a1c9bc");
extern const char g_readMode[] __asm__("s_09a1c9c4");

class CDirectoryReader {
public:
    CDirectoryReader();
    ~CDirectoryReader();
    void setPath(const char *path) __asm__("FUN_09386b20");
    int open() __asm__("FUN_09386b48");
    const char *firstEntry() __asm__("FUN_09386de8");
    const char *nextFile() __asm__("FUN_09386e48");
    unsigned getSize(const char *path) __asm__("FUN_09386bcc");

private:
    int m_0[769];
};

class CAbbreviationEntry {
public:
    unsigned getWordAmount() const __asm__("FUN_093840e4");
    const char *getWord(unsigned index) const __asm__("FUN_09385720");

private:
    int m_0[23];
};

struct SAbbreviationWord {
    const char *m_text;
    char m_lastCharacter;
    int m_lastIndex;
    int m_followerAmount;
    int m_position;
    const CAbbreviationEntry *m_entry;
};

class CAbbreviationList {
public:
    FILE *openFile(const char *language) __asm__("FUN_09384464");
    bool storeEntries(const CAbbreviationEntry *entries, unsigned amount) __asm__("FUN_0938483c");
    int createIndex() __asm__("FUN_09384330");

private:
    enum { WordAmount = 128 };

    char m_directory[256];
    int m_256[4];
    char *m_buffer;
    unsigned m_bufferSize;
    int m_280[13];
    SAbbreviationWord m_words[WordAmount];
    unsigned m_wordAmount;
};

FILE *CAbbreviationList::openFile(const char *language)
{
    FILE *file = 0;
    CDirectoryReader reader;
    reader.setPath(m_directory);
    if (language && *language && reader.open()) {
        const char *path = reader.firstEntry();
        while (path) {
            if (strstr(path, language) && strstr(path + (strlen(path) - strlen(g_fileEnd)), g_fileEnd)) {
                unsigned size = reader.getSize(path);
                if (!m_buffer || size > m_bufferSize) {
                    m_bufferSize = size;
                    if (m_buffer) {
                        delete[] m_buffer;
                        m_buffer = 0;
                    }
                    m_buffer = new char[m_bufferSize];
                }
                if (m_buffer) {
                    file = fopen(path, g_readMode);
                    if (file)
                        break;
                }
            }
            path = reader.nextFile();
        }
    }
    return file;
}

bool CAbbreviationList::storeEntries(const CAbbreviationEntry *entries, unsigned amount)
{
    bool isStored = true;
    unsigned wordAmount = 0;
    m_wordAmount = 0;
    for (unsigned i = 0; entries && isStored && i < amount; i++) {
        for (unsigned j = 0; isStored && j < entries[i].getWordAmount(); j++) {
            const char *text;
            if ((text = entries[i].getWord(j)) != 0 && wordAmount < WordAmount) {
                m_words[wordAmount].m_entry = &entries[i];
                m_words[wordAmount].m_lastIndex = strlen(text) - 1;
                m_words[wordAmount].m_lastCharacter = text[m_words[wordAmount].m_lastIndex];
                m_words[wordAmount].m_text = text;
                wordAmount++;
            } else {
                isStored = false;
            }
        }
    }
    if (isStored)
        m_wordAmount = wordAmount;
    return isStored;
}

int CAbbreviationList::createIndex()
{
    int j;
    unsigned i;
    for (i = 1; i < m_wordAmount; i++) {
        SAbbreviationWord word = m_words[i];
        j = i - 1;
        while (j >= 0 && (unsigned char)*m_words[j].m_text > (unsigned char)*word.m_text) {
            m_words[j + 1] = m_words[j];
            j--;
        }
        m_words[j + 1] = word;
    }
    m_words[m_wordAmount].m_followerAmount = 0;
    for (j = m_wordAmount - 2; j >= 0; j--) {
        if (*m_words[j].m_text == *m_words[j + 1].m_text)
            m_words[j].m_followerAmount = m_words[j + 1].m_followerAmount + 1;
        else
            m_words[j].m_followerAmount = 1;
    }
    m_words[0].m_position = 1;
    for (i = 1; i < m_wordAmount; i++) {
        if (*m_words[i].m_text == *m_words[i - 1].m_text)
            m_words[i].m_position = m_words[i - 1].m_position + 1;
        else
            m_words[i].m_position = 1;
    }
    return 1;
}
