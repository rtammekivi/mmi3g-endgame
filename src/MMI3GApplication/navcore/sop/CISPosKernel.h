#ifndef CISPOSKERNEL_H
#define CISPOSKERNEL_H

#pragma interface
#include "../kdv/kdvData.h"

struct STraceChannel;
struct SPosHistory;

extern STraceChannel tracePosError __asm__("d_09d2ab08");
extern STraceChannel tracePosWarning __asm__("d_09d2ab18");
extern STraceChannel tracePos __asm__("d_09d2ab28");
extern STraceChannel tracePosData __asm__("d_09d2ab38");
extern STraceChannel tracePosRestart __asm__("d_09d2ab48");

void posTrace(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");

enum { HYPOTHESIS_DISCARDED = 50, HYPOTHESIS_CARPARK = 56, POSITION_FERRY = 60 };

class CPosLink {
public:
    virtual int start();
    virtual int isStartOnly();
    virtual int unknown2();
    virtual int unknown3();
    virtual int unknown4();
    virtual int unknown5();
    virtual int unknown6();
    virtual int unknown7();
    virtual int unknown8();
    virtual int unknown9();
    virtual int unknown10();
    virtual int unknown11();
    virtual int unknown12();
    virtual int isRestingArea();
};

class CPosRoad {
public:
    virtual int unknown0();
    virtual int unknown1();
    virtual int unknown2();
    virtual int unknown3();
    virtual int unknown4();
    virtual int unknown5();
    virtual int unknown6();
    virtual int unknown7();
    virtual int unknown8();
    virtual int unknown9();
    virtual int unknown10();
    virtual int unknown11();
    virtual int unknown12();
    virtual int unknown13();
    virtual CPosLink *link();
};

struct SHypothesis {
    SHypothesis *m_next;
    char m_unknown4[20];
    SKdvPoint m_position;
    int m_heading;
    char m_unknown40[12];
    SKdvPoint m_mapPoint;
    char m_unknown64[20];
    int m_error;
    char m_unknown88[28];
    int m_state;
};

int isOnRoad(const SHypothesis *hypothesis) __asm__("FUN_08edf594");
CPosRoad *roadOf(const SHypothesis *hypothesis) __asm__("FUN_08edf5b4");
void restartHypothesis(SHypothesis *hypothesis, const char *reason, int isForced) __asm__("FUN_08ee3fa0");

class CPosHypotheses {
public:
    void removeDiscarded() __asm__("FUN_08ee57dc");
    void reset(int mode) __asm__("FUN_08ee58fc");
    void init() __asm__("FUN_08ee5080");

    char m_count;
    char m_groups;
    int m_state;
    char m_unknown8[5452];
    SHypothesis *m_best[17];
    SHypothesis *m_first;
    char m_unknown5532[108];
};

class CPosStream {
public:
    void writeInt(int value) __asm__("FUN_08edf48c");
    void writeLong(int value) __asm__("FUN_08edf4ac");
    int writeId(int value) __asm__("FUN_08edf4cc");
    void writeFlag(int value) __asm__("FUN_08edf4ec");
    int writePoint(const SKdvPoint *point) __asm__("FUN_08eee90c");
    void readInt(int *value) __asm__("FUN_08edf50c");
    void readLong(int *value) __asm__("FUN_08edf52c");
    void readId(int *value) __asm__("FUN_08edf54c");
    void readFlag(int *value) __asm__("FUN_08edf56c");
    void readPoint(SKdvPoint *point) __asm__("FUN_08eeeb44");
    int readBit(int count) __asm__("FUN_08eeea44");
};

class CISPosKernel {
public:
    CISPosKernel(CPosHypotheses *hypotheses, SPosHistory *history);
    int isOnFerry() const { return m_ferryState != 0; }
    void init() __asm__("FUN_08edf62c");
    void save(CPosStream *stream) __asm__("FUN_08edf744");
    void load(CPosStream *stream) __asm__("FUN_08edf7d4");
    void endCarpark() __asm__("FUN_08edfa84");
    void waitForRoad(int time) __asm__("FUN_08edff90");
    void findCarparkExit() __asm__("FUN_08edfac4");
    void setGpsPosition() __asm__("FUN_08edf8f8");
    void updateCarpark() __asm__("FUN_08edfcb4");
    void updateRestingArea() __asm__("FUN_08edfd6c");
    void updateFerry() __asm__("FUN_08edfe30");
    void checkFerry() __asm__("FUN_08edff0c");
    void updateHeight() __asm__("FUN_08ee056c");
    void restart() __asm__("FUN_08ee05b8");

    int m_unknown0;
    int m_roadState;
    int m_unknown8;
    int m_waitTime;
    int m_carparkMode;
    int m_restingArea;
    int m_unknown24;
    int m_cycles;
    int m_metersOnRoad;
    int m_metersOffRoad;
    int m_lastVid;
    int m_unknown44[3];
    int m_quality;
    SKdvPoint m_start;
    int m_distance;
    int m_unknown76;
    CPosHypotheses *m_hypotheses;
    int m_isGpsReset;
    int m_ferryState;
    int m_unknown92;
    int m_unknown96;
};

#endif
