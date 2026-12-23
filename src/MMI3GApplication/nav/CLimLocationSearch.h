#ifndef CLIMLOCATIONSEARCH_H
#define CLIMLOCATIONSEARCH_H

#pragma interface

#include "CLimLocation.h"

struct SNdlPlace {
    const char *m_file;
    int m_line;
};

class CNdlContext;

class CNdlSharedLoader {
public:
    void lock(const SNdlPlace *place, CNdlContext *context) __asm__("FUN_082344d4");
    CNdlContext *getContext() __asm__("FUN_082343d4");
    void unlock(const SNdlPlace *place, int line, CNdlContext *context) __asm__("FUN_082343f0");
};

CNdlSharedLoader *getNdlLoader() __asm__("FUN_08234938");

class CRequestItem;

class CLimIterator {
public:
    ~CLimIterator();
    const CRequestItem *operator*() const __asm__("FUN_08211ab4");
    CLimIterator &operator++() __asm__("FUN_0820ed24");
    int operator!=(const CLimIterator &other) const __asm__("FUN_08211210");

private:
    int m_0[2];
};

class CLimList {
public:
    CLimIterator begin() const __asm__("FUN_0821119c");
    CLimIterator end() const __asm__("FUN_082111c4");
};

extern const SNavPoint noPoint __asm__("d_0943586c");

int collectStreets(const CLimLocation *location, unsigned *names, int maximum, unsigned *flags) __asm__("FUN_08f0bda0");
int findHouse(const unsigned *names, int count, int number, SNavPoint *position, const CLimArea *area) __asm__("FUN_08f0bc34");
int findCrossing(const unsigned *names, int count, const char *name, const char *street, const SNavPoint &minimum,
                 const SNavPoint &maximum, SNavPoint &position, unsigned *crossing, unsigned flags) __asm__("FUN_08f0bf10");

#endif
