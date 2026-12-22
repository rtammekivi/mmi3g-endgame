#ifndef KDVTRIPS_H
#define KDVTRIPS_H

#include "kdvData.h"

enum { TRIP_COUNT = 8, SEGMENT_COUNT = 60 };

extern const char s_invalidTrip[] __asm__("s_0989fae0");
extern const char s_noTrip[] __asm__("s_0989fbec");
extern const char s_invalidPosition[] __asm__("s_098a023c");

void setCurrentTarget(int target) __asm__("FUN_08ed5f9c");
void setCurrentViaList(int list) __asm__("FUN_08ed0a74");
void setCurrentOption(int option) __asm__("FUN_08ed608c");
void clearTrip(SKdvTrip *trip) __asm__("FUN_08ed1a48");
int acquireTrip() __asm__("FUN_08ed0b48");
int releaseTrip(unsigned trip) __asm__("FUN_08ed0bd0");
int readTrip(unsigned trip, SKdvTrip *target) __asm__("FUN_08ed0c8c");
int readCurrentTrip(SKdvTrip *target) __asm__("FUN_08ed0d3c");
int readTravelledSegment(unsigned trip, int *segment) __asm__("FUN_08ed0df8");
int startSegment(unsigned trip, int segment, int isActivated) __asm__("FUN_08ed0eac");
int currentSegment() __asm__("FUN_08ed1008");
int segmentCount(unsigned trip) __asm__("FUN_08ed1098");
int tripRevision(unsigned trip) __asm__("FUN_08ed1120");
void invalidateTrip(unsigned trip) __asm__("FUN_08ed11ac");
void setTripValid(unsigned trip, int isValid) __asm__("FUN_08ed1240");
int isTripValid(unsigned trip) __asm__("FUN_08ed12e8");
void setTripJob(unsigned trip, int job) __asm__("FUN_08ed1384");
int tripJob(unsigned trip) __asm__("FUN_08ed1420");
int copySegment(const SKdvTrip *trip, int position, SKdvTripSegment *segment) __asm__("FUN_08ed14bc");
int readSegment(unsigned trip, int position, SKdvTripSegment *segment) __asm__("FUN_08ed152c");
void resetTrip(unsigned trip) __asm__("FUN_08ed1ac4");
int cutSegment(SKdvTrip *trip, int position, SKdvTripSegment *segment) __asm__("FUN_08ed1b6c");
int removeSegment(unsigned trip, int position, SKdvTripSegment *segment) __asm__("FUN_08ed1c3c");
int insertSegment(unsigned trip, int position, int target, int viaList, int navOption,
                  int value) __asm__("FUN_08ed1cdc");
int findFreeNumbers(int trip, int *target, int *viaList, int *option) __asm__("FUN_08ed1628");
int findFreeViaList() __asm__("FUN_08ed1860");
int findFreeOption() __asm__("FUN_08ed1954");
int releaseJob(int number) __asm__("FUN_08ed00f4");
int isTarget(int number, int count) __asm__("FUN_08ed15d8");
int isViaList(int number, int count) __asm__("FUN_08ed15f2");
int isOption(int number, int count) __asm__("FUN_08ed160c");

#endif
