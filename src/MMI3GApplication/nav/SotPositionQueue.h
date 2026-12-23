#ifndef SOTPOSITIONQUEUE_H
#define SOTPOSITIONQUEUE_H

#pragma interface
#include "SotWayPointTracer.h"

class SotPositionQueue;

class SotNavigation;

class SotMessageBase {
public:
    SotMessageBase() __asm__("FUN_08f37284");
    virtual ~SotMessageBase();
    virtual int start(SotNavigation *navigation);
    virtual int finish();
    virtual void publish();
    virtual void process();

protected:
    SotNavigation *m_navigation;
};

class SotPositionRing {
public:
    void init(char *state) __asm__("FUN_08f41f98");
    int load(char *state) __asm__("FUN_08f41fd4");
    void clear() __asm__("FUN_08f3ab56");
    int isEmpty() const __asm__("FUN_08f3ab2c");
    int isFull() const __asm__("FUN_08f3ab40");
    int capacity() const __asm__("FUN_08f3ab1c");
    int count() const __asm__("FUN_08f3ab0c");
    SNavPosition *first() __asm__("FUN_08f42144");
    SNavPosition *last() __asm__("FUN_08f42168");
    SNavPosition *at(int index) __asm__("FUN_08f42198");
    void rewind() __asm__("FUN_08f3ab68");
    SNavPosition *previous() __asm__("FUN_08f421cc");
    int append(const SNavPosition *position) __asm__("FUN_08f4204c");
    void removeFirst() __asm__("FUN_08f420b8");

private:
    SNavPosition *m_positions;
    int m_capacity;
    int m_count;
    int m_cursor;
};

struct SMapMatch {
    char m_0;
    char m_kind;
    short m_heading;
    int m_4[4];
    int m_segment;
    int m_length;
    char m_direction;
    char m_29[7];
};

struct SMapMatches {
    int m_0;
    int m_kind;
    int m_8;
    short m_count;
    int m_16[13];
    int m_68;
    short m_72;
    char m_74[4];
    char m_78;
    char m_79[9];
    SMapMatch m_matches[6];
    int m_304[2];
};

struct SotDrivePosition {
    enum { Simulated = 1 };

    int m_state;
    SNavPoint m_point;
    int m_16[3];
    short m_28;
    short m_heading;
    short m_speed;
    short m_34;
    int m_ticks;
    int m_rightTicks;
    int m_leftTicks;
    int m_48;
    short m_52;
    short m_54;
    int m_56[8];
    short m_country;
    short m_region;
};

class SotPlotOutput {
public:
    void setEnabled(int isEnabled) __asm__("FUN_08f3abb0");
    int isEnabled() const __asm__("FUN_08f3abc0");
    int isMatched(const SMapMatches *matches) const __asm__("FUN_08f3b53c");
    int matchedPoint(const SMapMatches *matches, int index, SNavPoint *point, int *segment) const
        __asm__("FUN_08f3b56c");
    int predict(const SMapMatches *matches, const SotDrivePosition *drive, SNavPosition *position)
        __asm__("FUN_08f3b608");

private:
    int m_0;
    int m_isEnabled;
};

class SotPositionQueue : public SotMessageBase {
public:
    SotPositionQueue();
    virtual ~SotPositionQueue();
    int init(SotNavigation *navigation) __asm__("FUN_08f3acb4");
    int read(const SNavPosition *last, SNavPosition *position) __asm__("FUN_08f3ae64");
    int readLatest(const SNavPosition *last, SNavPosition *position) __asm__("FUN_08f3af48");
    int handleCommand(int id, const char *command, char *output, int size) __asm__("FUN_08f3afd0");
    void readInput() __asm__("FUN_08f3b280");
    int checkPosition(int time, const SNavPoint *point) __asm__("FUN_08f3b214");
    void getCurrent(SNavPosition *position) __asm__("FUN_08f3b4b4");
    int finishState() __asm__("FUN_08f3dce4");
    int startState(SotNavigation *navigation) __asm__("FUN_08f3dc70");

private:
    SotPositionRing m_ring;
    SNavPosition m_predicted;
    SNavPosition m_current;
    int m_invalidCount;
    int m_isPredicting;
    SotPlotOutput m_plot;
    int m_208;
};

#endif
