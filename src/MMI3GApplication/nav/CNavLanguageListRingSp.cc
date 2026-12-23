/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN8CNavTextC1EPKcii=0x081b0848 _ZN8CNavTextD1Ev=0x081b086c _ZN12CNavLanguageC1EhhtRK8CNavText=0x08e3c278 _ZN12CNavLanguageD1Ev=0x08e3c2ac strlen=0x0804cc08 */
#include "CHBTrace.h"
#include "CNavDataBuffer.h"
#include "navListRecord.h"

extern "C" unsigned strlen(const char *text);
extern const CHBTraceInfo languageListTrace __asm__("d_09d113a0");
extern const char languageListFile[] __asm__("s_0986d3d8");
extern const char languageCountText[] __asm__("s_0986d3f4");

class CNavLanguage {
public:
    CNavLanguage(unsigned char language, unsigned char region, unsigned short variant, const CNavText &name);
    ~CNavLanguage();

private:
    int m_0[4];
};

class CNavLanguageList {
public:
    void clear() __asm__("FUN_08e3bb88");
    int append(const CNavLanguage &language) __asm__("FUN_08e3bde0");
};

class CNavLanguageListRingSp : public CNavLanguageList {
public:
    enum { MAXIMUM = 512 };

    void readNavCoreMessage(const SNavListRecords *records) __asm__("FUN_08e59da0");
};

const SNavListRecord *nextRecord(const SNavListRecord *record)
{
    if (record) {
        if (record->m_size <= SNavListRecord::MAX_SIZE && (record->m_size & 3) == 0)
            return (const SNavListRecord *)((const char *)record + record->m_size);
        if (record->m_size > SNavListRecord::MAX_SIZE)
            hbAssertFailed(139, languageListFile);
        if (record->m_size & 3)
            hbAssertFailed(140, languageListFile);
    }
    return record;
}

void CNavLanguageListRingSp::readNavCoreMessage(const SNavListRecords *records)
{
    CHBTrace trace(&languageListTrace);
    clear();
    unsigned count = records->m_count;
    if (count > MAXIMUM)
        hbAssertFailed(76, languageListFile);
    else {
        trace.info(languageCountText, count);
        unsigned char language = 0;
        unsigned char region = 0;
        unsigned short variant = 0;
        const SNavListRecord *record = records->first();
        int i = 0;
        while (i < (int)count) {
            i++;
            unsigned id = record->m_id;
            variant = id;
            id >>= 16;
            region = id;
            id >>= 8;
            language = id;
            {
                CNavText name(record->m_text);
                CNavLanguage entry(language, region, variant, name);
                append(entry);
            }
            record = nextRecord(record);
        }
    }
}

SNavListRecord *addRecord(SNavListRecord *record, SNavListRecords *records)
{
    if (record) {
        const char *end;
        if (records->first() <= record && (end = (const char *)records + 903) >= (const char *)record + SNavListRecord::MIN_SPACE) {
            unsigned size = strlen(record->m_text) + 1;
            unsigned rest = size & 3;
            if (rest) {
                size -= rest;
                size += 4;
            }
            record->m_size = size + SNavListRecord::HEADER_SIZE;
            SNavListRecord *next = (SNavListRecord *)((char *)record + record->m_size);
            if (end >= (const char *)next + 140 && (record->m_size & 3) == 0) {
                clearRecord(next);
                return next;
            }
        }
        if (record->m_size > SNavListRecord::MAX_SIZE)
            hbAssertFailed(181, languageListFile);
        if (record->m_size & 3)
            hbAssertFailed(182, languageListFile);
        clearRecord(record);
    }
    return record;
}
