#ifndef NAVLOCATIONFILTERS_H
#define NAVLOCATIONFILTERS_H

#pragma interface
#include "CNavLocation.h"

int parseSelectionCriterion(const CHBString &text) __asm__("FUN_085a10f0");
int isAddressCriterion(const int &criterion) __asm__("FUN_085a136e");
int getPoiIconCategory(const int &category) __asm__("FUN_085a12ac");
void completeLocation(CNavLocation &location, const CNavLocation &details) __asm__("FUN_085a1420");
void getCategoryOrder(const CNavLocation &location, int &order, CHBString &format, int alphabetic) __asm__("FUN_085a11b4");
int mergeLocationDetails(CNavLocation &location, const CNavLocation &details) __asm__("FUN_085a13b4");
CNavLocation reducePoiDetail(const CNavLocation &location, const CNavLocation &detail) __asm__("FUN_085a15d8");
CNavLocation reduceToGeoPos(const CNavLocation &location) __asm__("FUN_085a16ec");
void prependLocation(CNavLocation &location, const CNavLocation &source) __asm__("FUN_085a148c");
void removeFollowingCriterion(CNavLocation &location, const int &criterion) __asm__("FUN_085a1518");
CNavLocation reduceToPosition(const CNavLocation &location) __asm__("FUN_085a1764");
CNavLocation reduceToAddress(const CNavLocation &location) __asm__("FUN_085a17fc");

#endif
