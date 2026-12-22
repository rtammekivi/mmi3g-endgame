#ifndef CROUTESEGMENTLIST_H
#define CROUTESEGMENTLIST_H

#pragma interface

#include "CHRISegmentId.h"
#include "STripInfo.h"

class CHRIWay;

class CRouteText {
public:
    CRouteText();

private:
    int m_data[12];
};

class CRouteSegmentList {
public:
    CRouteSegmentList();
    virtual ~CRouteSegmentList();
    virtual void setId(const CHRISegmentId &id);

    void clear() __asm__("FUN_082226e0");
    void setContinued(int isContinued) __asm__("FUN_0821bf68");
    void setFirst(int isFirst) __asm__("FUN_0821bf7a");
    void setLast(int isLast) __asm__("FUN_0821bf8c");
    int hasEntries() const __asm__("FUN_082229b0");
    void addLink(int type, int link, int index, int distance, int time, const CRouteText &text, int road)
        __asm__("FUN_082229dc");
    void addPosition(int link, int index, int distance, int time) __asm__("FUN_08222ba4");

private:
    int m_4[157];
};

class CRouteIterator {
public:
    CRouteIterator(const CHRIWay *way, int option);
    ~CRouteIterator();

    void seek(int index) __asm__("FUN_0822aa54");
    int next() __asm__("FUN_0822ac30");
    int index() const __asm__("FUN_0821bff4");
    int link() const __asm__("FUN_0821c008");
    const int *segment() const __asm__("FUN_0821c01c");
    int distance() const __asm__("FUN_0821c02c");
    int offset() const __asm__("FUN_0821f548");
    int time(int option) const __asm__("FUN_0821c04a");
    int isValid() const __asm__("FUN_0821c06c");

private:
    int m_data[1620];
};

class CRouteMessage {
public:
    void init(const void *selection, const int &option) __asm__("FUN_08222240");
    void fill(const CRouteSegmentList *list) __asm__("FUN_082220a8");
    const char *data() const __asm__("FUN_0821bf9e");

private:
    int m_data[1478];
};

class CRouteListener {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual int send(const char *data);

    void begin() __asm__("FUN_08222e2c");
    void setKind(int kind) __asm__("FUN_08222e48");
};

struct SRouteRequest {
    char m_0[4160];
    CHRIWay *m_way;
    int m_4164;
    int m_start;
    int m_end;
    int m_4176;
    int m_maximum;
    int m_4184;
    int m_selection[1];
};

int vectorCount(const CHRIWay *way) __asm__("FUN_08229394");
int readTripOfWay(const CHRIWay *way, STripInfo *trip) __asm__("FUN_0822896c");
int kindOfWay(const CHRIWay *way) __asm__("FUN_08219e62");
int roadOf(const int *segment) __asm__("FUN_08214716");

#endif
