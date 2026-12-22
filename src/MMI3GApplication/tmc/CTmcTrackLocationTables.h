#ifndef CTMCTRACKLOCATIONTABLES_H
#define CTMCTRACKLOCATIONTABLES_H

#pragma interface

struct STmcPosition {
    int m_x;
    int m_y;
    int m_area;
};

extern const STmcPosition tmcNoPosition __asm__("d_0943586c");

int tmcIsNoPosition(const STmcPosition *position) __asm__("FUN_0827c2f0");
void tmcMovePosition(STmcPosition *position, int x, int y) __asm__("FUN_0827c5a4");
STmcPosition tmcCarPosition() __asm__("FUN_08268088");
int tmcCarState() __asm__("FUN_082680e0");
int tmcCarCountry() __asm__("FUN_0826812c");
int tmcPositionTime() __asm__("FUN_08268020");

class CTmcTableQueue;

class CTmcTableLoader {
public:
    CTmcTableLoader();

    int step() __asm__("FUN_082675e4");
    int start(CTmcTableQueue *queue, int minimum, int maximum) __asm__("FUN_082676c8");

    int m_minimum;
    int m_maximum;
    int m_state;
    int m_queue[33];
};

class CTmcTableQueue {
public:
    CTmcTableQueue();

    void add(unsigned country, unsigned table, unsigned kinds) __asm__("FUN_082587f4");
    unsigned missing(unsigned count, unsigned kinds) __asm__("FUN_08258900");
    int isLoaded(unsigned count, unsigned kinds) __asm__("FUN_08258970");
    int entry(unsigned index, void *request) __asm__("FUN_08258a68");
    int countLoaded(unsigned count, unsigned kinds) __asm__("FUN_082589e4");

    void clear() { m_count = 0; }
    int count() const { return m_count; }
    int isEmpty() const { return m_count == 0; }

    int m_count;
    int m_4[64];
};

struct STmcTableRecord {
    unsigned char m_0;
    unsigned char m_country;
    unsigned char m_table;
    unsigned char m_3[4];
    unsigned char m_isRegional;
    int m_8;
    int m_minimumX;
    int m_minimumY;
    int m_maximumX;
    int m_maximumY;
    int m_28;
    char m_name[460];
};

class CTmcTableIterator {
public:
    CTmcTableIterator();

    void rewind() __asm__("FUN_08258660");
    int next() __asm__("FUN_082586c8");

    int m_0[8];
    STmcTableRecord m_record;
};

class CTmcTableFilter {
public:
    void start() __asm__("FUN_082564b8");
    int accepts(const STmcTableRecord *record) __asm__("FUN_082585ac");
};

class CTmcTrackLocationTables {
public:
    CTmcTrackLocationTables(CTmcTableFilter *filter);

    int updatePosition() __asm__("FUN_08264c90");
    int selectByCountry(const STmcPosition *position, int country, int neighbour) __asm__("FUN_08264e30");
    int selectByPosition(const STmcPosition *position, int country) __asm__("FUN_08265050");
    void checkRegional() __asm__("FUN_082653d0");
    unsigned select(int isComplete) __asm__("FUN_08265480");
    int load() __asm__("FUN_08265568");
    int work() __asm__("FUN_082655cc");

    unsigned m_state;
    int m_time;
    STmcPosition m_position;
    int m_country;
    short m_area;
    CTmcTableLoader m_loader;
    CTmcTableQueue m_queue;
    int m_near;
    int m_all;
    CTmcTableFilter *m_filter;
    unsigned m_kinds;
};

#endif
