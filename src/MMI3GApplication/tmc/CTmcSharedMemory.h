#ifndef CTMCSHAREDMEMORY_H
#define CTMCSHAREDMEMORY_H

#pragma interface

class CTmcPosition {
public:
    CTmcPosition();
    int isValid() const { return m_x || m_y; }

    unsigned short m_code;
    int m_x;
    int m_y;
};

class CTmcLocationCode {
public:
    unsigned short code() const { return (m_high << 8) + m_low; }

    unsigned char m_details;
    unsigned char m_high;
    unsigned char m_low;
};

class CTmcRecord {
public:
    unsigned m_useCount;
    unsigned m_next;
    unsigned m_extension;
    int m_id;
    int m_x[2];
    int m_y[2];
    union {
        unsigned m_unmappedCodes[4];
        struct {
            unsigned m_bits : 6;
            unsigned m_firstCode : 13;
            unsigned m_secondCode : 13;
        } m_codes[4];
    };
    unsigned short m_country;
    unsigned short m_positionCode;
    CTmcLocationCode m_locations[5];
};

class CTmcRecordExtension {
public:
    unsigned m_next;
    union {
        unsigned m_count;
        unsigned m_used : 6;
    };
    CTmcLocationCode m_locations[1];
};

class CTmcRecordList {
public:
    unsigned m_first;
    unsigned m_last;
};

class CTmcRecordLayout {
public:
    unsigned short m_major;
    unsigned short m_minor;
    unsigned m_dataOffset;
    unsigned m_size;
    CTmcRecordList m_active;
    CTmcRecordList m_new;
    CTmcRecordList m_deleted;
    CTmcRecordList m_free;
    unsigned m_recordSize;
    int m_fieldOffset;
    unsigned m_fieldSize;
    unsigned m_fieldCount;
    unsigned m_mapOffset;
    CTmcRecordList m_hidden;
};

class CTmcSharedMemory {
public:
    const void *at(unsigned offset) const __asm__("FUN_080dcebc");
    int readField(unsigned offset, unsigned field) const __asm__("FUN_080f7f58");
    int readOnRoute(unsigned offset, int &value) const __asm__("FUN_080fb0ec");
    int readLocationText(unsigned offset, int &value) const __asm__("FUN_080fb128");
    int readExtremelyUrgent(unsigned offset, int &value) const __asm__("FUN_080fb164");
    int readUrgent(unsigned offset, int &value) const __asm__("FUN_080fb1a0");
    int readOppositeDirection(unsigned offset, int &value) const __asm__("FUN_080fb1dc");
    int readTmcDirection(unsigned offset, int &value) const __asm__("FUN_080fb2bc");
    int readPosition(unsigned offset, int index, CTmcPosition &position) const __asm__("FUN_080fb320");
    int readCountryCode(unsigned offset, unsigned short &code) const __asm__("FUN_080fb36c");
    int messageId(unsigned offset) const __asm__("FUN_080fafd8");
    int readLocationTable(unsigned offset, unsigned short &table) const __asm__("FUN_080fb468");
    int readChangeCount(unsigned offset, unsigned short &count) const __asm__("FUN_080fb6a2");
    int readRouteCalculationAffected(unsigned offset, int &value) const __asm__("FUN_080fb218");
    int readStopAndGo(unsigned offset, int &value) const __asm__("FUN_080fb288");
    int readIncident(unsigned offset, int &value) const __asm__("FUN_080fb254");
    int readKind(unsigned offset, unsigned short &kind) const __asm__("FUN_080fb49c");
    int readUnmappedCodes(unsigned offset, unsigned short *codes, int count) const __asm__("FUN_080fb41c");
    int readQuantifiers(unsigned offset, unsigned count, unsigned short *codes, unsigned char *details) const
        __asm__("FUN_080fb5b4");

private:
    const int *field(const CTmcRecord *record, unsigned field) const __asm__("FUN_080faff8");
    int fieldValue(const CTmcRecord *const record, unsigned field) const __asm__("FUN_080fb038");
    int position(const CTmcRecord *const record, unsigned index, CTmcPosition &position) const __asm__("FUN_080fb2f0");
    int unmappedCodes(const CTmcRecord *record, unsigned short *codes, unsigned count) const __asm__("FUN_080fb398");
    int quantifiers(const CTmcRecord *record, unsigned count, unsigned short *codes, unsigned char *details) const
        __asm__("FUN_080fb4c8");

protected:
    int m_0;
    CTmcRecordLayout *m_layout;
    unsigned m_length;
    const char *m_base;
    unsigned m_size;
};

class CTmcSharedMemoryRange {
public:
    unsigned offsetOf(const char *address) const __asm__("FUN_080fb672");

private:
    int m_0;
    const char *m_begin;
    unsigned m_size;
    const char *m_base;
};

#endif
