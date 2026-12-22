#ifndef CGDBTILE_H
#define CGDBTILE_H

#pragma interface

#include "atlasHeapObjects.h"

struct SGdbTileHeader {
    unsigned short m_0;
    unsigned short m_sectionOffset;
    unsigned short m_4;
    unsigned short m_6;
    unsigned short m_stringOffset;
    unsigned short m_10;
};

class CGdbTile : public CGHeapObject {
public:
    int get_id() const __asm__("FUN_08cabf98");
    int kind() const __asm__("FUN_08cac004");
    int layerNumber() const __asm__("FUN_08cac020");
    int addUserLock() __asm__("FUN_08cac0ec");
    int releaseUserLock() __asm__("FUN_08cac130");
    int stringSize() __asm__("FUN_08cac560");
    int expandStrings(char *text, int size, CGHeapReference &reference) __asm__("FUN_08cac1e4");
    void setNext(CGdbTile *next) __asm__("FUN_08cace14");

private:
    SGdbTileHeader m_header;
    int m_40[6];
    int m_64[2];
    CGdbDatabase *m_database;
    int m_id;
    int m_80[2];
    int m_userLocks;
    int m_isReplaced;
    CGHeapHandle m_next;
};

#endif
