#ifndef KDVWAY_H
#define KDVWAY_H

#include "CKdvMetaArray.h"

enum { WAY_VALID = 1, NO_WAY = -1, NOT_FOUND = -2 };

struct SNavLock;

struct SKdvWayFlags {
    unsigned m_isValid : 1;
    unsigned m_hasOneWay : 1;
    unsigned m_hasMotorway : 1;
    unsigned m_hasKind10 : 1;
    unsigned m_hasTimeWarning : 1;
    unsigned m_hasTimeBlocked : 1;
    unsigned m_hasKind9 : 1;
    unsigned m_hasViaDf : 1;
    unsigned m_hasViaSc : 1;
    unsigned m_hasKind27 : 1;
    unsigned m_hasKind16 : 1;
    unsigned m_hasClass18 : 1;
    unsigned m_hasRamp : 1;
    unsigned m_hasClass26 : 1;
    unsigned m_unused : 18;
};

extern SNavLock wayLock __asm__("d_09d2976c");

int lockWays(SNavLock *lock, int timeout) __asm__("FUN_08e890c4");
int unlockWays(SNavLock *lock) __asm__("FUN_08e8916c");
int newWayId() __asm__("FUN_08ecc20c");
int currentJourney() __asm__("FUN_08ed611c");
int navLinkLayer(unsigned segment) __asm__("FUN_08ea44cc");

void setPosition(CKdvMetaArrayPos *position, SKdvWayPos *pos, int index) __asm__("FUN_08ecc148");
void initWay(SKdvWay *way, int state) __asm__("FUN_08ecc294");
int findTwid(const SKdvWay *way, int start, int end, unsigned twid) __asm__("FUN_08ecc354");
int findLayer(const SKdvWay *way, int start, int layer) __asm__("FUN_08ecc444");
unsigned twidAt(const SKdvWay *way, int index) __asm__("FUN_08ecc568");
void copyWay(SKdvWay *to, const SKdvWay *from) __asm__("FUN_08ecc65c");
void openWayPos(SKdvWayPos *pos, SKdvWay *way) __asm__("FUN_08eccb5c");
int checkWayPos(SKdvWayPos *pos) __asm__("FUN_08ecce40");
int updateWayPos(SKdvWayPos *pos) __asm__("FUN_08eccf58");
int updateWay(SKdvWayPos *pos) __asm__("FUN_08eccdb4");
int isWayAtEnd(SKdvWayPos *pos) __asm__("FUN_08eccdd8");
void setStart(SKdvWayPos *pos, int start) __asm__("FUN_08ecce90");
void setRemaining(SKdvWayPos *pos, int remaining) __asm__("FUN_08ecced0");
int isAtEnd(SKdvWayPos *pos) __asm__("FUN_08eccf7c");
int isAtStart(SKdvWayPos *pos) __asm__("FUN_08eccfe4");
int remainingOf(SKdvWayPos *pos) __asm__("FUN_08ecd3c8");
int startOf(SKdvWayPos *pos) __asm__("FUN_08ecd3fc");
int lengthOf(SKdvWayPos *pos) __asm__("FUN_08ecd468");
int twidCountOf(SKdvWayPos *pos) __asm__("FUN_08ecd5c4");
void setWayFlags(SKdvWayFlags *flags, const SKdvWayInfo *info) __asm__("FUN_08ecd644");
SKdvWayFlags wayFlags(const SKdvWay *way) __asm__("FUN_08ecd79c");
SKdvWayFlags wayPosFlags(SKdvWayPos *pos, int (*check)(SKdvWayPos *pos)) __asm__("FUN_08ecd874");
int readWayInfo(const SKdvWay *way, SKdvWayInfo *info) __asm__("FUN_08ecd8e0");
int countCommonTail(const SKdvWay *first, const SKdvWay *second) __asm__("FUN_08ecd940");
int scale(int value, int numerator, int denominator) __asm__("FUN_08ecdcec");
void subtractCounts(SKdvWayInfo *info, const SKdvWayInfo *other) __asm__("FUN_08ecdd60");
void subtractLengths(SKdvWayInfo *info, const SKdvWayInfo *other) __asm__("FUN_08ecdec0");

struct SKdvWayHandle {
    SKdvWay *m_way;
};

typedef int (*SKdvCheck)(SKdvWayPos *pos);

int secondAttribute(unsigned segment, unsigned direction, SKdvTwidInfo *info) __asm__("FUN_082731d4");
int linkDistance(const SKdvAttributes *from, const SKdvAttributes *to) __asm__("FUN_08ecdcb8");
void openHandle(SKdvWayHandle *handle, SKdvWay *way) __asm__("FUN_08ecc730");
void closeHandle(SKdvWayHandle *handle) __asm__("FUN_08ecda50");
int addTwidInfo(SKdvWayHandle *handle, unsigned twid, const SKdvTwidInfo *info) __asm__("FUN_08ece69c");

void buildWayInfo(SKdvWayInfo *info, const SKdvAttributes *attributes) __asm__("FUN_08ecdf48");
int readTwidInfo(CKdvMetaArrayPos *position, SKdvWayInfo *info) __asm__("FUN_08ece280");
int turnCost(int layer, int traffic, int from, int to) __asm__("FUN_08ece334");
void subtractWayInfo(int mode, SKdvWayInfo *info, const SKdvWayInfo *other, const SKdvWayInfo *neighbor)
    __asm__("FUN_08ecec90");
int addWayTwid(SKdvWay *way, unsigned twid, const SKdvAttributes *attributes) __asm__("FUN_08ece5e0");
int addHandleTwid(SKdvWayHandle *handle, unsigned twid) __asm__("FUN_08ece6dc");
int copyPart(SKdvWayHandle *handle, SKdvWay *to, const SKdvWay *from, int start, int end) __asm__("FUN_08ece740");
int appendWay(SKdvWayHandle *handle, const SKdvWay *way, int start) __asm__("FUN_08ece8c0");
void copyWayPart(SKdvWay *to, const SKdvWay *from, int start, int end) __asm__("FUN_08ecea20");
int expandWay(SKdvWayHandle *handle, unsigned twid) __asm__("FUN_08eceab8");
int stepCache(CKdvMetaArrayPos *target, SKdvWayPos *pos, CKdvMetaArrayPos *position, int direction)
    __asm__("FUN_08eced68");
int updateCache(CKdvMetaArrayPos *target, SKdvWayPos *pos) __asm__("FUN_08ecee14");
int updateWayCache(SKdvWayPos *pos, SKdvCheck check) __asm__("FUN_08ecf388");
SKdvWayFlags remainingFlags(SKdvWayPos *pos, SKdvCheck check) __asm__("FUN_08ecf3e4");
int durationOf(SKdvWayPos *pos, unsigned parts, SKdvCheck check) __asm__("FUN_08ecf600");
int distanceOf(SKdvWayPos *pos, SKdvCheck check) __asm__("FUN_08ecf894");
int travelledLength(SKdvWayPos *pos) __asm__("FUN_08ecf98c");
int remainingLength(SKdvWayPos *pos) __asm__("FUN_08ecf9e8");
int movePosition(CKdvMetaArrayPos *position, SKdvWayPos *pos, int distance) __asm__("FUN_08ecfa54");
int moveWayPos(SKdvWayPos *pos, int distance) __asm__("FUN_08ecfb84");
int moveFromEnd(SKdvWayPos *pos, int distance, SKdvCheck check) __asm__("FUN_08ecfc0c");
int setEndDistance(SKdvWayPos *pos, int distance) __asm__("FUN_08ecfcc8");
int setEndPosition(SKdvWayPos *pos, int distance) __asm__("FUN_08ecfd4c");
SKdvWay *wayOf(int number) __asm__("FUN_08ecfe04");

#endif
