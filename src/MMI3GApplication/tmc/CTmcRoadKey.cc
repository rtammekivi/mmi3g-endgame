/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14CTmcOrderedKeyC2EP10CTmcSourcei=0x080fad1c _ZTV11CTmcRoadKey=0x0983cd74 _ZN11CTmcRoadKeyC1EP10CTmcSourcei=0x08d64c04 */
#pragma interface

#include "CTmcKeyedStorage.h"
#include "CTmcSharedMemory.h"

class CTmcRoadKey : public CTmcOrderedKey {
public:
    CTmcRoadKey(CTmcSource *source, int storageId);
    virtual ~CTmcRoadKey();
    int operator<(const CTmcRoadKey &other) const __asm__("FUN_08d64c84");

private:
    enum { eFieldLetters = 1, eFieldNumber };

    unsigned short m_table;
    unsigned short m_kind;
    int m_letters;
    int m_number;
};

CTmcRoadKey::CTmcRoadKey(CTmcSource *source, int storageId)
    : CTmcOrderedKey(source, storageId), m_table(0), m_kind(0), m_letters(0), m_number(0)
{
    const CTmcSharedMemory *memory = (const CTmcSharedMemory *)source;
    if (memory) {
        memory->readLocationTable(storageId, m_table);
        memory->readKind(storageId, m_kind);
        m_letters = memory->readField(storageId, eFieldLetters);
        m_number = memory->readField(storageId, eFieldNumber);
    }
}

int CTmcRoadKey::operator<(const CTmcRoadKey &other) const
{
    if (m_table != other.m_table)
        return m_table > other.m_table;
    if (m_kind != other.m_kind)
        return m_kind > other.m_kind;
    if (m_number != other.m_number)
        return m_number > other.m_number;
    if (m_letters != other.m_letters)
        return m_letters > other.m_letters;
    if (m_number == -1)
        return 0;
    return m_messageId > other.m_messageId;
}
