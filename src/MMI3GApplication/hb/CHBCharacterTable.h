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

struct CHBEncodedCharacter {
    char m_bytes[3];
    char m_character;
};

struct CHBEncodingTable {
    unsigned char m_lastSingle;
    unsigned char m_lastDouble;
    CHBEncodedCharacter m_entries[256];
};

class CHBCharacterByteCompare {
public:
    explicit CHBCharacterByteCompare(int index);
    int operator()(const CHBEncodedCharacter &entry, const char *key) const __asm__("FUN_08c79b00");

private:
    int m_index;
};

#endif
