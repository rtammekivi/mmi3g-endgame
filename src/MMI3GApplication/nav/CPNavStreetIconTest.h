#ifndef CPNAVSTREETICONTEST_H
#define CPNAVSTREETICONTEST_H

#pragma interface
#include "../profilemanager/CHBTimer.h"
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"
#include "CHBString.h"

class CHBTimerEvent;

class CHBTimerListener {
public:
    CHBTimerListener();
    virtual ~CHBTimerListener();
    virtual void onTimer(CHBTimerEvent *event) = 0;

private:
    int m_4[3];
};

struct SNavSignIcon {
    int m_kind;
    unsigned char m_alpha;
    unsigned char m_flags;
};

class CNavSignIconList {
public:
    void append(const SNavSignIcon &icon) __asm__("FUN_08576954");

private:
    int m_data[5];
};

struct CNavSignEntry {
    CNavSignEntry();
    ~CNavSignEntry();
    CNavSignEntry &operator=(const CNavSignEntry &other) __asm__("FUN_085791b8");

    int m_distance;
    int m_4;
    CNavSignIconList m_icons;
    CHBString m_text;
    CHBString m_road;
    int m_roadIcon;
    int m_40;
};

template <> CHBList<CNavSignEntry>::CHBList(int capacity);
template <> CHBList<CNavSignEntry>::~CHBList();
template <> void CHBList<CNavSignEntry>::append(const CNavSignEntry &value) __asm__("FUN_085793f8");

class CNavSignCtrl {
public:
    void update(const CHBList<CNavSignEntry> &signs) __asm__("FUN_08574d44");
};

class CPNavStreetIconTest : public CHBTimerListener {
public:
    CPNavStreetIconTest(CNavSignCtrl *ctrl);
    virtual ~CPNavStreetIconTest();
    virtual void onTimer(CHBTimerEvent *event) __asm__("FUN_085966a0");
    static int show() __asm__("FUN_0859697c");

private:
    CHBTimerListener *listener() __asm__("FUN_085944cc");

    CHBTimer m_timer;
    int m_country;
    int m_roadType;
    int m_byCountry;
    CNavSignCtrl *m_ctrl;
    int m_interval;
    CNavSignEntry m_next;
    CNavSignEntry m_current;
    CNavSignEntry m_previous;
};

#endif
