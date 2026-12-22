#ifndef CTMCMESSAGESTORE_H
#define CTMCMESSAGESTORE_H

#pragma interface

#include "CTmcSharedMemory.h"

class CTmcMessageStore : public CTmcSharedMemory {
public:
    enum EList { eFree = 1, eDeleted, eNew, eActive, eHidden };

    enum EFlag {
        eImportant = 1,
        eWholeRoad = 2,
        eOnRoute = 4,
        eBothDirections = 8,
        eOppositeDirection = 16,
        eUrgent = 32
    };

    int initialize(CTmcRecordLayout *layout, unsigned length) __asm__("FUN_08d64f14");
    unsigned countExtensions(unsigned offset) const __asm__("FUN_08d64ffc");
    unsigned countRecords(const CTmcRecordList *list, int *extensions) const __asm__("FUN_08d65048");
    int move(CTmcRecordList *from, CTmcRecordList *to, unsigned offset, unsigned previous) __asm__("FUN_08d6513c");
    CTmcRecordList *list(int list) const __asm__("FUN_08d651ec");
    int setPosition(CTmcRecord *const record, unsigned index, const CTmcPosition &position) __asm__("FUN_08d65274");
    void setUnmappedCodes(CTmcRecord *record, const unsigned short *codes) __asm__("FUN_08d652a4");
    int setRoutePosition(CTmcRecord *record, int start, int end, int exit) __asm__("FUN_08d65348");
    int collect(int isAll) __asm__("FUN_08d65468");
    unsigned allocate(int isNew) __asm__("FUN_08d65574");
    int setLocations(CTmcRecord *record, unsigned count, const unsigned short *codes, const unsigned char *details)
        __asm__("FUN_08d655f8");
    unsigned copy(unsigned offset, int isNew) __asm__("FUN_08d657bc");
    int moveBetween(int to, int from, unsigned offset, unsigned previous) __asm__("FUN_08d658e0");
    void setWholeRoad(CTmcRecord *record, int isSet) __asm__("FUN_08d659f8");
    void setOnRoute(CTmcRecord *record, int isSet) __asm__("FUN_08d65a22");
    void setBothDirections(CTmcRecord *record, int isSet) __asm__("FUN_08d65a4c");
    void setOppositeDirection(CTmcRecord *record, int isSet) __asm__("FUN_08d65a76");
    void setUrgent(CTmcRecord *record, int isSet) __asm__("FUN_08d65aa0");
    void setImportant(CTmcRecord *record, int isSet) __asm__("FUN_08d65aca");

private:
    CTmcRecord *recordAt(unsigned offset) const { return (CTmcRecord *)at(offset); }
    CTmcRecordExtension *extensionAt(unsigned offset) const { return (CTmcRecordExtension *)at(offset); }
    void clear(CTmcRecordList *list) __asm__("FUN_08d64d64");
    void append(CTmcRecordList *list, unsigned offset) __asm__("FUN_08d64d78");
    int buildFreeList(CTmcRecordLayout *layout) __asm__("FUN_08d64dd0");
    int buildFieldMap(char *memory, CTmcRecordLayout *layout) __asm__("FUN_08d64e54");
    int open(CTmcRecordLayout *layout, unsigned length) __asm__("FUN_080fb608");
    void releaseExtensions(CTmcRecord *record) __asm__("FUN_08d653e0");
    int copyRecord(unsigned to, unsigned from) __asm__("FUN_08d65760");

    unsigned m_locationsPerExtension;
    unsigned m_recordCount;
    int m_headerSize;
    int m_headerOffset;
    unsigned char m_isFieldSkipped[12];
};

#endif
