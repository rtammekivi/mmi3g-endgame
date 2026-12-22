#ifndef CPHONEMETABLE_H
#define CPHONEMETABLE_H

#pragma interface

class CSecTrace {
public:
    void print(const char *format, ...) __asm__("FUN_08e832b0");

private:
    int m_0[4];
};

extern CSecTrace secError __asm__("d_09cd841c");
extern CSecTrace secWarning __asm__("d_09cd842c");
extern CSecTrace secInfo __asm__("d_09cd843c");

struct CPhonemeFileHeader {
    int m_0[2];
    unsigned m_version;
    int m_12;
    unsigned m_byteOrder;
    int m_count;
    int m_24;
    int m_namesOffset;
    int m_phonemesOffset;
    unsigned m_size;
};

class CPhonemeTable {
public:
    enum State {
        INITIAL = 0,
        SEARCHING = 1,
        FOUND = 2,
        HEADER_READ = 3,
        PREPARED = 4,
        TEXT_READ = 5,
        TEXT_DONE = 6,
        ENTRIES_READ = 7,
        NOT_FOUND = 8,
        FAILED = 9
    };

    int isLoaded() const __asm__("FUN_083010c4");
    int count() const __asm__("FUN_083010e4");
    int state() const __asm__("FUN_08301156");
    void setLoaded(int isLoaded) __asm__("FUN_083010d4");
    void setState(int state) __asm__("FUN_08301168");
    int allocateEntries(unsigned size) __asm__("FUN_08303d58");
    int entriesOffset() const __asm__("FUN_08301104");
    unsigned entriesSize() const __asm__("FUN_08301114");
    void *entriesBuffer() const __asm__("FUN_08301124");
    void releaseEntries() __asm__("FUN_08303cf8");
    int allocateText() __asm__("FUN_08303dc4");
    int textOffset() const __asm__("FUN_083010f4");
    unsigned textSize() const __asm__("FUN_08301134");
    void *textBuffer() const __asm__("FUN_08301146");
    void searchFile() __asm__("FUN_08303b20");
    int load(void *buffer, unsigned size, int offset) __asm__("FUN_08303bac");
    int prepare(const CPhonemeFileHeader *header, unsigned size) __asm__("FUN_08303e34");
    const char *name(int index) const __asm__("FUN_08303eb0");
    const char *phoneme(int index) const __asm__("FUN_08303ef4");

private:
    int m_isLoaded;
    int m_4;
    int m_count;
    int m_namesOffset;
    int m_phonemesOffset;
    unsigned m_size;
    const char *m_text;
    const unsigned *m_entries;
    char m_fileName[64];
    unsigned m_bytesRead;
    int m_state;
};

CPhonemeTable *getPhonemeTable() __asm__("FUN_08301198");

#endif
