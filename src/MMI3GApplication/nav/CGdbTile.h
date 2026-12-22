#ifndef CGDBTILE_H
#define CGDBTILE_H

#pragma interface

#include "atlasHeapObjects.h"

extern CGHeapMutex gdbHeapMutex __asm__("d_09a6c110");

class CGdbTile : public CGHeapObject {
public:
    int get_id() const __asm__("FUN_08cabf98");
    int kind() const __asm__("FUN_08cac004");
    int layerNumber() const __asm__("FUN_08cac020");
    int addUserLock() __asm__("FUN_08cac0ec");
    void setNext(CGdbTile *next) __asm__("FUN_08cace14");

private:
    int m_28[12];
    int m_id;
    int m_80[2];
    int m_userLocks;
    int m_isReplaced;
    CGHeapHandle m_next;
};

#endif
