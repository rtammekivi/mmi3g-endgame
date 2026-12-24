/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN10CPoiRecordC1Ev=0x08ccdc4c _ZN12CPoiDatabaseC1EPK14IDatabaseTable=0x08ccb574 _ZN12CPoiPositionC1Ev=0x0820827c _ZN14CPoiTextBufferC1EPK14IDatabaseTable=0x08ccea40 _ZN8CPoiTextC1Ev=0x08e7cad4 _ZN9CPoiLabelC1EPKc=0x08e9d280 _ZN9CPoiLabelC1ERK8CPoiText=0x0822ceac _ZN9CPoiQueryC1Ev=0x0822c3c6 _ZTV8CPoiText=0x0986f5cc _Znwj=0x0807e738 __movstrSI12_i4=0x0804d180 strlen=0x0804cc08 __udivsi3_i4=0x0804a33c */
#include "CNavTrace.h"

extern const CNavTraceChannel poiErrorTrace __asm__("d_09b9e784");
extern const CNavTraceChannel poiInfoTrace __asm__("d_09b9e774");
extern const CNavTraceChannel poiSearchTrace __asm__("d_09b9e794");
extern const char s_poi[] __asm__("s_09423f34");
extern const char s_seekFailed[] __asm__("s_09423f38");
extern const char s_numberFormat[] __asm__("s_09423f88");
extern const char s_emptyLocation[] __asm__("s_094241e0");
extern const char s_noDatabase[] __asm__("s_09423fec");
extern const char s_readFailed[] __asm__("s_09423f8c");
extern const char s_decreasePoints[] __asm__("s_094240f4");
extern const char s_tooManyPois[] __asm__("s_09424140");
extern const char s_increasePoints[] __asm__("s_09424180");
extern const char s_notReady[] __asm__("s_0942408c");
extern const char s_goToFailed[] __asm__("s_094240b4");
extern const char s_transformFailed[] __asm__("s_09424024");

struct CPoiKey {
    const int &getLongitude() const { return m_first; }
    int getLatitude() const { return m_second; }

    int m_first;
    int m_second;
};

class CPoiQuery;

class CPoiPosition {
public:
    CPoiPosition();
    CPoiKey getKey() const __asm__("FUN_08208320");
    void setCoordinates(int longitude, int latitude) __asm__("FUN_0820838c");
    unsigned int getDistance(const CPoiPosition &other) const __asm__("FUN_0827c6ac");

    int m_id;
    int m_type;
    int m_value;
};

struct CPoiEntry {
    void setQuery(const CPoiQuery *query) const __asm__("FUN_0822db14");
    void setName(const char *name) __asm__("FUN_0822daec");
    void setPhone(const char *phone) __asm__("FUN_0822dabc");

    CPoiPosition m_position;
    char m_name[128];
    char m_phone[384];
    int m_category;
    int m_label;
    unsigned short m_language;
    int m_index;
    int m_distance;
    int m_street;
};

class CPoiQueryText;

struct CNavConfiguration {
    int m_values[7];
    int m_country;
};

extern CNavConfiguration navConfiguration __asm__("d_098749ac");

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

class CDatabaseHeader {
private:
    int m_values[7];
};

class IDatabaseTable {
private:
    int m_values[8];
};

class CTextDatabase : public CDatabaseHeader, public IDatabaseTable {
};

class CPoiQuery {
public:
    CPoiQuery();

private:
    int m_values[2];
};

extern "C" unsigned int strlen(const char *text);

class CPoiRecord {
public:
    CPoiRecord();

    int m_kind;
    short m_table;
    char m_values[130];
    char m_country[240];
    char m_state[240];
    char m_city[240];
    char m_number[3580];
};

class CPoiDatabase {
public:
    CPoiDatabase(const IDatabaseTable *table);
    void close() __asm__("FUN_08ccb614");
    int read(const CPoiQuery *query, CPoiRecord *record) __asm__("FUN_08ccd33c");
    int seek(CPoiRecord *record, int longitude, int latitude, class CPorPoiSearcher *searcher)
        __asm__("FUN_08ccd298");

private:
    int m_values[9];
};

class CPoiTextBuffer {
public:
    CPoiTextBuffer(const IDatabaseTable *table);
    int seek(const CPoiQuery *query, int first, int last) __asm__("FUN_0822c434");
    const char *getName() __asm__("FUN_0822c3dc");
    const char *getPhone() __asm__("FUN_08ccaf60");
    const CPoiKey *getCoordinates() __asm__("FUN_0822c408");
    int getPoint(int index, int *longitude, int *latitude) __asm__("FUN_08ccafb4");
    void close() __asm__("FUN_08cceaa4");

    int m_values[519];
    int m_category;
    int m_value;
    unsigned short m_language;
    short m_country;
    short m_pointCount;
    int m_values2[107];
};

class CPoiText {
public:
    CPoiText();
    virtual operator const char *();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual char operator[](int index);
    void clear() __asm__("FUN_0822c3a8");
    bool append(char character) __asm__("FUN_08e7cbf0");
    bool append(int value) __asm__("FUN_08e7cc24");
    bool append(unsigned int value) __asm__("FUN_08e7cc5c");
    bool append(unsigned short value) __asm__("FUN_08e7cc5c");

private:
    int m_values[65];
};

class CPoiLabel {
public:
    CPoiLabel(const char *text);
    CPoiLabel(const CPoiText &text);

private:
    int m_values[66];
};

class CNdlLoader {
public:
    int getState() __asm__("FUN_0822c4e4");
    CTextDatabase *getTextDatabase() __asm__("FUN_0822c4f4");
};

short getTextTable() __asm__("FUN_08edb268");
CNdlLoader *getNdlLoader() __asm__("FUN_08210c08");
void lockDatabase(CTextDatabase *database) __asm__("FUN_080b6ef0");
int formatNumber(char *text, const char *format, ...) __asm__("FUN_08e85900");
int getMilliseconds() __asm__("FUN_08e882c4");
int appendLabel(CLocationDescription *description, const int &type, const CPoiLabel &label) __asm__("FUN_08ea10fc");

void clearDescriptions(CLocationDescriptionList *list) __asm__("FUN_0822d9d4");
int setDescription(CLocationDescription *description, const int *size, const CPoiKey *key) __asm__("FUN_08ea135c");

struct CPoiPoint {
    int m_values[3];
};

class CPoiPointList {
public:
    void clear() __asm__("FUN_082099e0");

private:
    int m_values[366];
};

class CPorPoiSearcher {
public:
    int init() __asm__("FUN_0822d73c");
    int readText(CPoiText *text, int separator, int column, int id) __asm__("FUN_0822cd8c");
    int getResults(int first, CLocationDescriptionList *list, int isDetailed) __asm__("FUN_0822d8b0");
    void transformToLocationDescription(const CPoiEntry *entry, CLocationDescription *description, int isDetailed)
        __asm__("FUN_0822d3e4");
    int appendCountry(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822cec0");
    int appendName(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822d024");
    int appendCity(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822d19c");
    int appendStreet(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822cb70");
    int appendNumber(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822d22c");
    void setQuery(const CPoiQueryText *text, int first) __asm__("FUN_0822c82c");
    int getPoiCount(const CPoiQueryText *text, int first) __asm__("FUN_0822d58c");
    int startSearch() __asm__("FUN_0822d508");
    void updatePoiDetails() __asm__("FUN_0822c978");
    int appendPhone(const CPoiEntry *entry, CLocationDescription *description) __asm__("FUN_0822cc00");

private:
    int m_value;
    CTextDatabase *m_textDatabase;
    CPoiDatabase *m_database;
    CPoiTextBuffer *m_textBuffer;
    CPoiRecord *m_record;
    int m_values[2];
    short m_table;
    CPoiKey m_center;
    int m_radius;
    unsigned int m_maximum;
    int m_count;
    int m_first;
    CPoiPointList m_points;
    unsigned int m_entryCount;
    CPoiEntry m_entries[20];
    int m_distance;
    int m_maximumDistance;
    unsigned int m_readCount;
    unsigned int m_values3[3];
    int m_wayCount;
    int m_searchCount;
    int m_startTime;
};

inline int areBoth(bool first, bool second)
{
    return first & second;
}

static inline int isSuccess(int result)
{
    return result >= 0;
}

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
                navTrace(poiSearchTrace, s_emptyLocation, entry->m_position.m_id, entry->m_position.m_type, m_entries[i].m_name);
                list->getDescription(count)->clear();
            }
        }
    }
    if (m_database)
        m_database->close();
    return count;
}

void CPorPoiSearcher::transformToLocationDescription(const CPoiEntry *entry, CLocationDescription *description,
                                                     int isDetailed)
{
    int size = 124;
    CPoiKey key = entry->m_position.getKey();
    bool isTransformed = isSuccess(setDescription(description, &size, &key)) && appendCountry(entry, description);
    if (isDetailed) {
        isTransformed = isTransformed && appendCity(entry, description);
        isTransformed = isTransformed && appendStreet(entry, description);
        isTransformed = isTransformed && appendNumber(entry, description);
        isTransformed = isTransformed && appendName(entry, description);
        isTransformed = isTransformed && appendPhone(entry, description);
    }
    if (!isTransformed)
        navTrace(poiSearchTrace, s_transformFailed, entry->m_position.m_id, entry->m_position.m_type, entry->m_name);
}

int CPorPoiSearcher::init()
{
    m_table = getTextTable();
    m_maximum = 120;
    m_values3[1] = 0;
    m_values3[2] = 0;
    m_wayCount = 0;
    m_maximumDistance = 0;
    m_readCount = 0;
    m_values3[0] = 0;
    m_searchCount = 0;
    m_first = -1;
    m_entryCount = 0;
    m_count = 0;
    m_points.clear();
    CNdlLoader *loader = getNdlLoader();
    int state = loader->getState();
    if (state == 2 && !m_textDatabase) {
        m_textDatabase = loader->getTextDatabase();
        if (m_textDatabase)
            lockDatabase(m_textDatabase);
    }
    if (m_textDatabase) {
        if (!m_database)
            m_database = new CPoiDatabase(m_textDatabase);
        if (!m_textBuffer)
            m_textBuffer = new CPoiTextBuffer(m_textDatabase);
    }
    if (!m_record) {
        m_record = new CPoiRecord;
        m_record->m_table = m_table;
        formatNumber(m_record->m_number, s_numberFormat, 21);
        m_record->m_kind = 35;
    }
    m_startTime = getMilliseconds();
    return m_database && m_textBuffer && state == 2;
}

int CPorPoiSearcher::appendCountry(const CPoiEntry *entry, CLocationDescription *description)
{
    bool isAppended = true;
    CPoiText text;
    if (readText(&text, 5000, 0, 2)) {
        isAppended = isAppended && appendLabel(description, 4096, CPoiLabel(text)) >= 0;
        if (readText(&text, 6000, 2, entry->m_category))
            isAppended = isAppended && appendLabel(description, 4097, CPoiLabel(text)) >= 0;
    }
    if (readText(&text, 5000, 0, 1)) {
        isAppended = isAppended && appendLabel(description, 4096, CPoiLabel(text)) >= 0;
        isAppended = isAppended && appendLabel(description, 4097, CPoiLabel(entry->m_name)) >= 0;
    }
    return isAppended;
}

int CPorPoiSearcher::appendPhone(const CPoiEntry *entry, CLocationDescription *description)
{
    bool isAppended = true;
    if (entry->m_phone) {
        unsigned short i = 0;
        int type = 0;
        CPoiText text;
        unsigned short length = strlen(entry->m_phone);
        for (; i < length; i++) {
            text.clear();
            while (i < length && entry->m_phone[i] != '\n')
                isAppended = isAppended && text.append(entry->m_phone[i++]);
            switch (text[0]) {
            case '0':
                type = 6;
                break;
            case '2':
                type = 3;
                break;
            case '3':
                type = 5;
                break;
            case '4':
                type = 8;
                break;
            case '5':
                type = 257;
                break;
            case '6':
                type = 258;
                break;
            default:
                type = 0;
                break;
            }
            if (type)
                isAppended = isAppended && appendLabel(description, type, CPoiLabel((const char *)text + 1)) >= 0;
        }
    }
    return isAppended;
}

void CPorPoiSearcher::updatePoiDetails()
{
    if (!m_textBuffer || !m_entryCount)
        return;
    CPoiQuery query;
    CPoiPosition position;
    CPoiPosition nearest;
    for (unsigned short i = 0; i < m_entryCount; i++) {
        m_entries[i].setQuery(&query);
        if (m_textBuffer->seek(&query, 0, 0)) {
            m_entries[i].setName(m_textBuffer->getName());
            m_entries[i].setPhone(m_textBuffer->getPhone());
            m_entries[i].m_category = m_textBuffer->m_category;
            m_entries[i].m_street = m_textBuffer->m_language;
            nearest.setCoordinates(m_textBuffer->getCoordinates()->m_first, m_textBuffer->getCoordinates()->m_second);
            unsigned int count = m_textBuffer->m_pointCount;
            unsigned int distance = m_entries[i].m_position.getDistance(nearest);
            for (unsigned short j = 0; j < count; j++) {
                int longitude;
                int latitude;
                if (m_textBuffer->getPoint(j, &longitude, &latitude)) {
                    position.setCoordinates(longitude, latitude);
                    unsigned int current = m_entries[i].m_position.getDistance(position);
                    if (current < distance) {
                        distance = current;
                        nearest = position;
                    }
                }
            }
            m_entries[i].m_position = nearest;
            m_entries[i].m_distance = distance;
        } else {
            CPoiEntry *entry = &m_entries[i];
            entry->setName(s_poi);
            navTrace(poiSearchTrace, s_seekFailed, i, entry->m_position.m_id, entry->m_position.m_type);
        }
    }
    m_textBuffer->close();
}

int CPorPoiSearcher::appendNumber(const CPoiEntry *entry, CLocationDescription *description)
{
    CPoiText text;
    bool isAppended = text.append(entry->m_label);
    isAppended = isAppended && text.append('|');
    isAppended = isAppended && text.append(entry->m_language);
    isAppended = isAppended && appendLabel(description, 283, CPoiLabel(text)) >= 0;
    if (navConfiguration.m_country == 1) {
        text.clear();
        isAppended = isAppended && text.append(entry->m_street);
        isAppended = isAppended && appendLabel(description, 282, CPoiLabel(text)) >= 0;
    } else if (navConfiguration.m_country == 2) {
        text.clear();
        isAppended = isAppended && text.append(entry->m_category);
        isAppended = isAppended && appendLabel(description, 282, CPoiLabel(text)) >= 0;
    }
    text.clear();
    isAppended = isAppended && text.append(entry->m_category);
    isAppended = isAppended && appendLabel(description, 520, CPoiLabel(text)) >= 0;
    return isAppended;
}

int CPorPoiSearcher::appendCity(const CPoiEntry *entry, CLocationDescription *description)
{
    unsigned int distance = (unsigned int)(entry->m_distance + 5) / 10;
    CPoiText text;
    bool isAppended = text.append(distance);
    isAppended = isAppended && appendLabel(description, 123, CPoiLabel(text)) >= 0;
    return isAppended;
}

int CPorPoiSearcher::appendName(const CPoiEntry *const entry, CLocationDescription *description)
{
    bool isAppended = false;
    if (m_database) {
        CPoiQuery query;
        entry->setQuery(&query);
        CPoiRecord record;
        record.m_table = m_table;
        if (m_database->read(&query, &record)) {
            if (record.m_country[0])
                isAppended = appendLabel(description, 1, CPoiLabel(record.m_country)) >= 0;
            if (record.m_state[0]) {
                isAppended = isAppended && appendLabel(description, 2, CPoiLabel(record.m_state)) >= 0;
                if (record.m_city[0])
                    isAppended = isAppended && appendLabel(description, 127, CPoiLabel(record.m_city)) >= 0;
            }
        } else {
            navTrace(poiSearchTrace, s_readFailed, entry->m_label, entry->m_language, entry->m_position.m_id,
                     entry->m_position.m_type, entry->m_name);
        }
    } else {
        navTrace(poiErrorTrace, s_noDatabase);
    }
    return isAppended;
}

int CPorPoiSearcher::startSearch()
{
    if (getNdlLoader()->getState() != 2 || !m_database || !m_record) {
        navTrace(poiErrorTrace, s_notReady);
        return 0;
    }
    m_searchCount++;
    int result = m_database->seek(m_record, m_center.getLongitude(), m_center.getLatitude(), this);
    if (!result)
        navTrace(poiErrorTrace, s_goToFailed);
    return result;
}

int CPorPoiSearcher::getPoiCount(const CPoiQueryText *text, int first)
{
    if (!m_count || first < m_first || first >= m_count + m_first) {
        int result;
        if (!m_maximum)
            m_maximum = 4;
        int tries = 0;
        do {
            tries++;
            setQuery(text, first);
            result = startSearch();
            if (m_readCount > m_values3[0])
                m_values3[0] = m_readCount;
            if (m_readCount > 20) {
                unsigned int factor = m_readCount / 20 + 1;
                if (factor > m_maximum && m_maximum > 1)
                    m_maximum = 1;
                else
                    m_maximum /= factor;
                if (m_maximum) {
                    m_values3[1] -= m_readCount;
                    navTrace(poiInfoTrace, s_decreasePoints, m_maximum, m_readCount);
                } else {
                    navTrace(poiSearchTrace, s_tooManyPois, m_readCount);
                }
            }
        } while (result && m_maximum && m_readCount > 20);
        if (m_database)
            m_database->close();
        if (areBoth(m_maximum < 120, tries == 1) && m_readCount * 2 < 20) {
            m_maximum *= 2;
            if (m_maximum > 120)
                m_maximum = 120;
            navTrace(poiInfoTrace, s_increasePoints, m_maximum, m_readCount);
        }
        while (result) {
            updatePoiDetails();
            break;
        }
        if (!result)
            return -1;
    }
    int count = -1;
    if (m_count && first >= m_first && first < m_count + m_first) {
        count = 0;
        int index = first - m_first;
        for (unsigned int i = 0; i < m_entryCount; i++)
            count += m_entries[i].m_index == index;
    }
    return count;
}
