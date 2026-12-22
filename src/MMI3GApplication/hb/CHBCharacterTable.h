#ifndef CHBCHARACTERTABLE_H
#define CHBCHARACTERTABLE_H

#pragma interface

struct CHBCharacterEntry {
    unsigned char m_length;
    char m_bytes[3];
};

struct CHBCharacterTable {
    CHBCharacterEntry m_entries[256];
};

class CHBCharacterByteCompare {
public:
    explicit CHBCharacterByteCompare(int index) __asm__("FUN_08c79af0");
    int operator()(const char *bytes, const char *key) const __asm__("FUN_08c79b00");

private:
    int m_index;
};

#endif
