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
    void setFindFirst(int (*findFirst)(int *search, void *link, const void *minimum, const void *maximum)) { m_findFirst = findFirst; }

private:
    int m_4[47];

public:
    int (*m_findFirst)(int *search, void *link, const void *minimum, const void *maximum);
};

class CVidLabel {
public:
    void set(const char *text) { assign(text, &m_text, &m_length); }

private:
    void assign(const char *text, const char **target, int *length) __asm__("FUN_0820e344");

    const char *m_text;
    int m_length;
};

class CVidTypes {
public:
    void set(int types) { m_types = types; }

private:
    int m_types;
};

class CVidLevels {
public:
    void setMode(int mode) { m_mode = mode; }

private:
    int m_0[67];
    int m_mode;
    int m_272[3];
};

class CVidArea {
public:
    void set(const SSearchPoint &center, const char *name)
    {
        m_center = center;
        m_label.set(name);
    }
    void setName(const int &name) __asm__("FUN_0820e3e0");
    int distance(const int *way) const __asm__("FUN_08ed7658");

    SSearchPoint m_center;

private:
    int m_12[3];
    CVidLabel m_label;
    int m_32[2];

public:
    CVidTypes m_types;

private:
    int m_44[2];

public:
    CVidLevels m_levels;
};

class CVidName {
public:
    int isMatching(const int *way) const __asm__("FUN_08211c60");
};

class CVidSearch : public CVidSearchBase {
public:
    CVidSearch();
    CVidSearch(const SSearchPoint &center, int radius, const int &name);
    virtual ~CVidSearch();

    int search(unsigned *way, int *distance) __asm__("FUN_08211d14");
    unsigned find(const SSearchPoint &center, int radius, const char *name) __asm__("FUN_08f28ff0");
    int nearest(int *way, int *distance) __asm__("FUN_08211c70");

private:
    int first(int *way) __asm__("FUN_0820e400");
    int next(int *way) __asm__("FUN_0820e440");

public:
    CVidArea &getArea() { return m_area; }

    CVidArea m_area;

private:
    CVidName m_name;
};

#endif
