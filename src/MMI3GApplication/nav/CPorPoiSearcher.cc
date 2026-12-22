/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
#include "CNavTrace.h"

extern const CNavTraceChannel poiSearchTrace __asm__("d_09b9e794");
extern const char s_emptyLocation[] __asm__("s_094241e0");
extern const char s_transformFailed[] __asm__("s_09424024");

struct CPoiKey {
    int m_first;
    int m_second;
};

struct CPoiEntry {
    CPoiKey getKey() const __asm__("FUN_08208320");

    int m_id;
    int m_type;
    int m_value;
    char m_name[524];
    int m_index;
    int m_values[2];
};

class CLocationDescription {
public:
    int getCount() __asm__("FUN_08206160");
    void clear() __asm__("FUN_0821233c");

private:
    int m_values[519];
};

class CLocationDescriptionList {
public:
    int getMaximum() __asm__("FUN_0820536c");
    CLocationDescription *getDescription(int index) __asm__("FUN_0822cb54");
};

class CPoiDatabase {
public:
    void close() __asm__("FUN_08ccb614");
};

void clearDescriptions(CLocationDescriptionList *list) __asm__("FUN_0822d9d4");
int setDescription(CLocationDescription *description, const int *size, const CPoiKey *key) __asm__("FUN_08ea135c");

class CPorPoiSearcher {
public:
    int getResults(int first, CLocationDescriptionList *list, int isDetailed) __asm__("FUN_0822d8b0");
    void transformToLocationDescription(const CPoiEntry *entry, CLocationDescription *description, int isDetailed)
        __asm__("FUN_0822d3e4");
    int appendCountry(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822cec0");
    int appendCity(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822d19c");
    int appendStreet(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822cb70");
    int appendNumber(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822d22c");
    int appendName(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822d024");
    int appendPhone(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822cc00");

private:
    int m_values[2];
    CPoiDatabase *m_database;
    int m_values2[9];
    int m_count;
    int m_first;
    int m_values3[366];
    unsigned int m_entryCount;
    CPoiEntry m_entries[1];
};

int CPorPoiSearcher::getResults(int first, CLocationDescriptionList *list, int isDetailed)
{
    clearDescriptions(list);
    if (!m_count || first < m_first || first >= m_count + m_first)
        return -1;
    int count = 0;
    int index = first - m_first;
    for (unsigned short i = 0; i < m_entryCount; i++) {
        if (m_entries[i].m_index == index && count < list->getMaximum()) {
            const CPoiEntry *entry = &m_entries[i];
            transformToLocationDescription(entry, list->getDescription(count), isDetailed);
            if (list->getDescription(count)->getCount() > 0) {
                count++;
            } else {
                navTrace(poiSearchTrace, s_emptyLocation, entry->m_id, entry->m_type, m_entries[i].m_name);
                list->getDescription(count)->clear();
            }
        }
    }
    if (m_database)
        m_database->close();
    return count;
}

static inline int isSuccess(int result)
{
    return result >= 0;
}

void CPorPoiSearcher::transformToLocationDescription(const CPoiEntry *entry, CLocationDescription *description,
                                                     int isDetailed)
{
    int size = 124;
    CPoiKey key = entry->getKey();
    bool isTransformed = isSuccess(setDescription(description, &size, &key)) && appendCountry(entry, description);
    if (isDetailed) {
        isTransformed = isTransformed && appendCity(entry, description);
        isTransformed = isTransformed && appendStreet(entry, description);
        isTransformed = isTransformed && appendNumber(entry, description);
        isTransformed = isTransformed && appendName(entry, description);
        isTransformed = isTransformed && appendPhone(entry, description);
    }
    if (!isTransformed)
        navTrace(poiSearchTrace, s_transformFailed, entry->m_id, entry->m_type, entry->m_name);
}
