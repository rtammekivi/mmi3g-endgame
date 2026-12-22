#ifndef CGRMUTILITIES_H
#define CGRMUTILITIES_H

class CNavCoordinate;

unsigned short followingNumber(int number) __asm__("FUN_082018ec");
bool hasFlag(const short *flags, int mask) __asm__("FUN_082019b0");
bool isWayReachable(int start, int destination) __asm__("FUN_08201924");
bool segmentCoordinate(unsigned segment, CNavCoordinate *coordinate) __asm__("FUN_08201a3c");

#endif
