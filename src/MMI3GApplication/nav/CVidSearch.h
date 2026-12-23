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

class CVidLabel {
public:
    void set(const char *text) { assign(text, &m_text, &m_length); }

private:
    void assign(const char *text, const char **target, int *length) __asm__("FUN_0820e344");

    const char *m_text;
    int m_length;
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
    int m_32[76];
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
    unsigned find(const SSearchPoint &center, int radius, const char *name) __asm__("FUN_08f28ff0");
    int nearest(int *way, int *distance) __asm__("FUN_08211c70");

private:
    int first(int *way) __asm__("FUN_0820e400");
    int next(int *way) __asm__("FUN_0820e440");

    CVidArea m_area;
    CVidName m_name;
};

#endif
