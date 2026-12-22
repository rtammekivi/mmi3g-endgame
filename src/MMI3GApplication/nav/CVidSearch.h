#ifndef CVIDSEARCH_H
#define CVIDSEARCH_H

#pragma interface

#include "CWhereAmI.h"

class CPlaceName {
public:
    virtual const int &key() const;
};

class CVidSearchBase {
public:
    CVidSearchBase();
    virtual ~CVidSearchBase();

    void setArea(const SSearchPoint &center, int radius) __asm__("FUN_08ed789c");

private:
    int m_4[48];
};

class CVidArea {
public:
    void setName(const int &name) __asm__("FUN_0820e3e0");
    int distance(const int *way) const __asm__("FUN_08ed7658");

    SSearchPoint m_center;

private:
    int m_12[81];
};

class CVidName {
public:
    int isMatching(const int *way) const __asm__("FUN_08211c60");
};

class CVidSearch : public CVidSearchBase {
public:
    CVidSearch(const SSearchPoint &center, int radius, const int &name);
    virtual ~CVidSearch();

    int search(unsigned *way, int *distance) __asm__("FUN_08211d14");
    int nearest(int *way, int *distance) __asm__("FUN_08211c70");

private:
    int first(int *way) __asm__("FUN_0820e400");
    int next(int *way) __asm__("FUN_0820e440");

    CVidArea m_area;
    CVidName m_name;
};

#endif
