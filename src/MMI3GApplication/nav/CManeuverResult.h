#ifndef CMANEUVERRESULT_H
#define CMANEUVERRESULT_H

#pragma interface

class CManeuverResult {
public:
    CManeuverResult();
    ~CManeuverResult();

private:
    int m_0[850];
};

int followRoute(short direction, short isAnyCase, int distance, CManeuverResult *result) __asm__("FUN_082a7e10");
int announceEarly(short direction, short isAnyCase, CManeuverResult *maneuver, CManeuverResult *next) __asm__("FUN_082aab1c");
int announceMain(short direction, short isAnyCase, CManeuverResult *maneuver, CManeuverResult *next) __asm__("FUN_082a8af8");
int announceNow(short direction, CManeuverResult *maneuver, CManeuverResult *next) __asm__("FUN_082aa088");
void announceRouteCalculation(int reason) __asm__("FUN_082a67ec");

#endif
