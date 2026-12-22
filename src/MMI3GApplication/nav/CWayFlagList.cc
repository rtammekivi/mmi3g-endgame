/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN12CWayFlagListC1Ev=0x08227098 _ZN12CWayFlagListD1Ev=0x08226914 _ZN8CWaySignC1ERK13CWayFlagEntry=0x08229752 */
#include "CNavTrace.h"

extern const char s_noVectorTree[] __asm__("s_094232e8");

struct CWayFlagEntry {
    int m_values[14];
};

struct CWayFlagData {
    int m_values[17];
    short m_count;
    CWayFlagEntry m_entries[12];
};

struct CWayFlagSource {
    int m_values[3];
    int m_id;
    int m_values2[3];
    unsigned char m_count : 3;
    unsigned char m_unused : 5;
    unsigned char m_kind : 2;
    unsigned char m_unused2 : 6;
};

class CWayFlagTarget;

int readFlagData(const CWayFlagSource *source, CWayFlagData *data, short count, int kind) __asm__("FUN_08270710");
void clearTarget(CWayFlagTarget *target) __asm__("FUN_08227254");

class CWayFlagList {
public:
    CWayFlagList();
    ~CWayFlagList();
    void clear() __asm__("FUN_08226a70");
    int append(const int &flag) __asm__("FUN_08226a82");

private:
    int m_values[17];
};

class CWayFlagMask {
public:
    int isSet(int index) const __asm__("FUN_08226894");

private:
    unsigned int m_flags;
};

class CWaySign {
public:
    CWaySign(const CWayFlagEntry &entry);
    int isOpen() __asm__("FUN_08229794");
    int isClosed() __asm__("FUN_082297b0");

private:
    int m_value;
};

int isEntrySelected(const void *mask, int index) __asm__("FUN_08226960");

class CWayFlagReader {
public:
    bool read(const CWayFlagSource *source, int way, CWayFlagTarget *target) __asm__("FUN_082270cc");
    void selectEntry(int way, const CWayFlagData &data, const CWayFlagList &list, int *isFound,
                     CWayFlagTarget *target) __asm__("FUN_08226d80");
    void updateTarget(CWayFlagTarget *target) __asm__("FUN_08226f68");
    int readFlags(const CWayFlagData &data, CWayFlagList *list) __asm__("FUN_08226aac");
    int isUsed(const CWayFlagEntry *entry) __asm__("FUN_08226984");
    bool hasSign(const CWayFlagData &data, const void *mask) __asm__("FUN_082269c4");

private:
    int m_value;
    const CNavTraceChannel *m_trace;
    int m_value2;
    CWayFlagMask m_mask;
    int m_openCount;
    int m_closedCount;
    int m_signCount;
    short m_minimum;
};

int CWayFlagReader::readFlags(const CWayFlagData &data, CWayFlagList *list)
{
    int count = 0;
    list->clear();
    for (int i = 0; i < data.m_count; i++) {
        if (!isUsed(&data.m_entries[i])) {
            list->append(1);
            count++;
        } else {
            list->append(0);
        }
    }
    return count;
}

bool CWayFlagReader::hasSign(const CWayFlagData &data, const void *mask)
{
    bool isFound = false;
    int count = 0;
    for (int i = 0; i < data.m_count; i++) {
        if (isEntrySelected(mask, i)) {
            CWaySign sign(data.m_entries[i]);
            count++;
            if (sign.isOpen())
                isFound = true;
            if (m_mask.isSet(6) && sign.isClosed())
                isFound = true;
        }
    }
    if (!isFound && count > 1)
        isFound = true;
    return isFound;
}

bool CWayFlagReader::read(const CWayFlagSource *source, int way, CWayFlagTarget *target)
{
    clearTarget(target);
    m_openCount = 0;
    m_closedCount = 0;
    m_signCount = 0;
    if (m_mask.isSet(2) && source->m_kind)
        return false;
    CWayFlagData data;
    if (readFlagData(source, &data, m_minimum < source->m_count ? source->m_count : m_minimum, 7)) {
        navTrace(*m_trace, s_noVectorTree, source->m_id);
        return false;
    }
    int isFound = 0;
    CWayFlagList list;
    readFlags(data, &list);
    if (hasSign(data, &list))
        selectEntry(way, data, list, &isFound, target);
    if (isFound)
        updateTarget(target);
    return isFound || (m_mask.isSet(4) && m_signCount > 0) || (m_mask.isSet(5) && m_openCount > 1);
}
