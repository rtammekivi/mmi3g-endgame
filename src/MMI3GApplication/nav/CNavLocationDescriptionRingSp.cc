/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextD1Ev=0x081b086c */
#include "CNavRISegmentInfoList.h"
#include "navListRecord.h"

extern const CHBTraceInfo locationRingTrace __asm__("d_09d11388");
extern const char noPositionText[] __asm__("s_0986d2a4");
extern const char locationRingFile[] __asm__("s_0986d2a8");
int assignText(CNavText *text, const CNavText &other) __asm__("FUN_08e59734");

enum { TEXT_RAW = 121, TEXT_POSITION = 124 };

struct SNavLocationEntry {
    char m_text[128];
    int m_type;
    int m_132;
};

struct SNavLocation {
    enum { MAXIMUM = 8 };

    SNavLocationEntry m_entries[MAXIMUM];
    int m_longitude;
    int m_latitude;
};

class CNavLocationDescriptionRingSp {
public:
    enum { MAXIMUM = 64 };

    static void readLocation(CNavLocationDescription &location, const SNavLocation *source) __asm__("FUN_08e5975c");
    static void readRecords(CNavLocationDescription &location, const SNavListRecords *records) __asm__("FUN_08e59934");
};

template <class T> static inline void setEntry(CNavLocationDescription &location, int index, int type, const T *entry)
{
    int isRaw = type == TEXT_RAW;
    int isPosition = type == TEXT_POSITION;
    if (isRaw | isPosition) {
        int raw = 0;
        if (isRaw > 0)
            raw = 1;
        CNavText text(entry->m_text, 1, raw);
        location[index].setText(type, text);
        if (isPosition > 0) {
            if (text.length() == 0)
                assignText(&text, CNavText(noPositionText));
            location[index].setText(TEXT_POSITION, text);
            location[index].convertToPosition();
        }
    } else {
        CNavText text(entry->m_text);
        location[index].setText(type, text);
    }
}

void CNavLocationDescriptionRingSp::readLocation(CNavLocationDescription &location, const SNavLocation *source)
{
    CHBTrace trace(&locationRingTrace);
    location.clear();
    bool isEnd = false;
    const SNavLocationEntry *entry = source->m_entries;
    int i;
    for (i = 0; i < SNavLocation::MAXIMUM && !isEnd; i++, entry++) {
        int type = entry->m_type;
        if (type == 0)
            isEnd = true;
        else
            setEntry(location, i, type, entry);
    }
    if (isEnd)
        i--;
    if (source->m_longitude != 0 || source->m_latitude != 0)
        location[i].setPosition(193, 18, source->m_longitude, source->m_latitude);
}

void CNavLocationDescriptionRingSp::readRecords(CNavLocationDescription &location, const SNavListRecords *records)
{
    unsigned count = records->m_count;
    if (count > MAXIMUM) {
        if ((int)count < 0)
            hbAssertFailed(155, locationRingFile);
        if ((int)count > MAXIMUM)
            hbAssertFailed(156, locationRingFile);
    } else {
        int type = 0;
        const SNavListRecord *record = records->first();
        for (int i = 0; i < (int)count; i++) {
            type = record->m_type;
            setEntry(location, i, type, record);
            record = nextRecord(record);
        }
    }
}
