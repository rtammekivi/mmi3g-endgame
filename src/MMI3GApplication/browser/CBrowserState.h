#ifndef CBROWSERSTATE_H
#define CBROWSERSTATE_H

#include "CHBString.h"

struct CValueStream;

enum CBrowserEnumA { CBrowserEnumA_0 };
enum CBrowserEnumB { CBrowserEnumB_0 };
enum CBrowserEnumC { CBrowserEnumC_0, CBrowserEnumC_1 };
enum CBrowserEnumD { CBrowserEnumD_0 };

struct CBrowserStateBase {
    CBrowserStateBase();

    int m_values[54];
};

struct CBrowserRangePair {
    CBrowserRangePair();

    char m_ranges[2][16];
};

struct CBrowserCounters {
    CBrowserCounters();

    int m_values[3];
};

struct CBrowserState : CBrowserStateBase {
    CBrowserState();
    CBrowserState(const CBrowserState &other);
    CBrowserState &operator=(const CBrowserState &other) __asm__("FUN_08f6656c");

    unsigned m_216;
    unsigned m_220;
    CHBString m_224;
    unsigned m_228;
    CBrowserEnumA m_232;
    CHBString m_236;
    CBrowserEnumB m_240;
    unsigned m_244;
    CHBString m_248;
    CBrowserEnumC m_252;
    CHBString m_256;
    unsigned m_260;
    unsigned m_264;
    int m_268;
    unsigned m_272;
    unsigned m_276;
    unsigned m_280;
    int m_284;
    CHBString m_288;
    CBrowserRangePair m_292;
    int m_324;
    int m_328;
    int m_332;
    int m_336;
    int m_340;
    CHBString m_344;
    int m_348;
    int m_352;
    int m_356;
    int m_360;
    int m_364;
    int m_368;
    int m_372;
    CHBString m_376;
    unsigned m_380;
    int m_384;
    int m_388;
    CHBString m_392;
    unsigned m_396;
    unsigned m_400;
    unsigned m_404;
    CBrowserEnumD m_408;
    int m_412;
    int m_416;
    CHBString m_420;
    unsigned m_424;
    unsigned m_428;
    unsigned m_432;
    unsigned m_436;
    CHBString m_440;
    CHBString m_444;
    CHBString m_448;
    unsigned m_452;
    CBrowserCounters m_456;
};

#endif
