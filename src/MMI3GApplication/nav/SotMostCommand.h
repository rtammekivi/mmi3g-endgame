#ifndef SOTMOSTCOMMAND_H
#define SOTMOSTCOMMAND_H

#include "SotWayPointTracer.h"

struct SotSelection {
    enum {
        HasDirection = 0x8000,
        HasTime = 0x4000,
        HasOffset = 0x2000,
        HasAttributes = 0x1000,
        HasDistance = 0x800,
        HasLength = 0x400
    };

    unsigned int m_flags;
    int m_count;
    int m_values[32];
};

struct SotWayPointRecord {
    enum {
        OnRoad = 0x8000,
        NoRoad = 0x4000,
        OffRoad = 0x2000,
        Marked = 0x1000,
        Pinned = 0x800,
        Extracted = 0x400
    };

    int m_longitude;
    int m_latitude;
    int m_distance;
    int m_time;
    int m_direction;
    int m_20;
    int m_attributes;
};

struct SotGetRequest {
    int m_minTime;
    int m_maxTime;
    int m_count;
    unsigned int m_order;
    SotSelection m_selection;
};

struct SotGetReply {
    enum { MaxRecords = 32 };

    int m_isComplete;
    int m_count;
    SotWayPointRecord m_records[MaxRecords];
};

struct SotFileAddress {
    int m_values[4];
};

struct SotSaveRequest {
    int m_minTime;
    int m_maxTime;
    int m_count;
    SotSelection m_selection;
    SotFileAddress m_address;
    int m_name[4];
};

class SotFileWriter {
public:
    int open(const int *name) __asm__("FUN_081fce1c");
    int write(const SotGetReply *reply) __asm__("FUN_081fce68");
    void close() __asm__("FUN_081fceec");
    int abort() __asm__("FUN_081fceb4");

private:
    SotFileAddress m_address;
};

struct SotCleanDataRequest {
    int m_first;
    int m_last;
    int m_attributes;
    SotSelection m_selection;
};

struct SotCleanAttributesRequest {
    int m_first;
    int m_last;
    unsigned int m_attributes;
};

class SotMostCommand {
public:
    SotMostCommand(SotWayPointTracer *tracer) __asm__("FUN_08f39438");
    void getExtracted(const SotGetRequest *request, SotGetReply *reply) __asm__("FUN_08f382d8");
    void getSelected(const SotGetRequest *request, SotGetReply *reply) __asm__("FUN_08f387a4");
    int isExtracted(int time, SotWayPointList *points) __asm__("FUN_08f38aac");
    int get(const SotGetRequest *request, SotGetReply *reply) __asm__("FUN_08f38b48");
    void select(unsigned int first, unsigned int last, const SotSelection *selection) __asm__("FUN_08f38cc8");
    int save(const SotSaveRequest *request, SotFileWriter *writer) __asm__("FUN_08f38460");
    void appendRecord(SotGetReply *reply, const SotWayPoint *point) __asm__("FUN_08f3960c");
    void unselect() __asm__("FUN_08f38e88");
    int createWayPoint(const void *request, SotWayPointRecord *record) __asm__("FUN_08f38f4c");
    int cleanAttributes(const SotCleanAttributesRequest *request) __asm__("FUN_08f38ff4");
    int cleanData(const SotCleanDataRequest *request, int *isEmpty) __asm__("FUN_08f391b0");
    void toRecord(SotWayPointRecord *record, const SotWayPoint *point) __asm__("FUN_08f3945c");
    int matches(int index, SotWayPoint *point, const SotSelection *selection, SotWayPointList *points) __asm__("FUN_08f3967c");
    void addRecord(SotGetReply *reply, const SotWayPoint *point) __asm__("FUN_08f3959c");

private:
    SotWayPointTracer *m_tracer;
    int m_maxCount;
    int m_isChanged;
    int m_removedCount;
    int m_firstIndex;
    int m_lastIndex;
    int m_selectedCount;
};

const int &smaller(const int &left, const int &right) __asm__("FUN_08f382be");

#endif
