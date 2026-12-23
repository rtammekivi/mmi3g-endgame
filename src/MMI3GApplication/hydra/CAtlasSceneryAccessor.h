#ifndef CATLASSCENERYACCESSOR_H
#define CATLASSCENERYACCESSOR_H

#pragma interface

#include "CAtlasSceneryIterator.h"

struct SAtlasModelHeader {
    unsigned long long m_key;
    unsigned char m_format;
    unsigned char m_type;
};

struct SAtlasGroupHeader {
    unsigned char m_type;
    unsigned m_count;
};

class CSceneryAccessor : public CAtlasAccessorBase {
public:
    CSceneryAccessor();
    virtual ~CSceneryAccessor();
};

class CAtlasSceneryAccessor : public CSceneryAccessor {
public:
    CAtlasSceneryAccessor(const SAtlasSceneryContainer &container);
    virtual ~CAtlasSceneryAccessor();
    static bool create(const SAtlasSceneryContainer &container, int level, CAtlasSceneryAccessor *&accessor)
        __asm__("FUN_09247f68");
    void getModel(unsigned index, SAtlasModelHeader &header) const __asm__("FUN_09248024");
    unsigned getObjectCount(unsigned index) const __asm__("FUN_092480dc");
    unsigned getObjectIndex(unsigned index, unsigned object) const __asm__("FUN_0924811c");
    bool createObjectIterator(unsigned index, unsigned object, int flags, CAtlasSceneryIterator *&iterator) const
        __asm__("FUN_09248170");
    void getPlacementFlags(unsigned index, unsigned char &flags) const __asm__("FUN_092482a4");
    bool createPlacementIterator(unsigned index, int flags, CAtlasSceneryIterator *&iterator) const
        __asm__("FUN_092482ec");
    void getGroup(unsigned index, SAtlasGroupHeader &header) const __asm__("FUN_092483e4");
    bool createGroupIterator(unsigned index, int flags, CAtlasSceneryIterator *&iterator) const __asm__("FUN_09248430");

    const SAtlasSceneryContainer *m_container;
    int m_level;
};

#endif
