/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CHBString.h"

struct Base08f662be {
    Base08f662be &operator=(const Base08f662be &o) __asm__("FUN_08f662be");
    char m_b[216];
};

struct X08f6f4c8 {
    X08f6f4c8 &operator=(const X08f6f4c8 &o) __asm__("FUN_08f6f4c8");
    char m_b[32];
};

struct Y08f66216 {
    Y08f66216 &operator=(const Y08f66216 &o) __asm__("FUN_08f66216");
    char m_b[4];
};

struct Payload08f6656c : Base08f662be {
    Payload08f6656c &operator=(const Payload08f6656c &o) __asm__("FUN_08f6656c");

    int m_216;
    int m_220;
    CHBString m_224;
    int m_228;
    int m_232;
    CHBString m_236;
    int m_240;
    int m_244;
    CHBString m_248;
    int m_252;
    CHBString m_256;
    int m_260;
    int m_264;
    int m_268;
    int m_272;
    int m_276;
    int m_280;
    int m_284;
    CHBString m_288;
    X08f6f4c8 m_292;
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
    int m_380;
    int m_384;
    int m_388;
    CHBString m_392;
    int m_396;
    int m_400;
    int m_404;
    int m_408;
    int m_412;
    int m_416;
    CHBString m_420;
    int m_424;
    int m_428;
    int m_432;
    int m_436;
    CHBString m_440;
    CHBString m_444;
    CHBString m_448;
    int m_452;
    Y08f66216 m_456;
};

Payload08f6656c &Payload08f6656c::operator=(const Payload08f6656c &o)
{
    if (&o != this) {
        Base08f662be::operator=(o);
        m_216 = o.m_216;
        m_220 = o.m_220;
        m_224 = o.m_224;
        m_228 = o.m_228;
        m_232 = o.m_232;
        m_236 = o.m_236;
        m_240 = o.m_240;
        m_244 = o.m_244;
        m_248 = o.m_248;
        m_252 = o.m_252;
        m_256 = o.m_256;
        m_260 = o.m_260;
        m_264 = o.m_264;
        m_268 = o.m_268;
        m_272 = o.m_272;
        m_276 = o.m_276;
        m_280 = o.m_280;
        m_284 = o.m_284;
        m_288 = o.m_288;
        m_292 = o.m_292;
        m_324 = o.m_324;
        m_328 = o.m_328;
        m_332 = o.m_332;
        m_336 = o.m_336;
        m_340 = o.m_340;
        m_344 = o.m_344;
        m_348 = o.m_348;
        m_352 = o.m_352;
        m_356 = o.m_356;
        m_360 = o.m_360;
        m_364 = o.m_364;
        m_368 = o.m_368;
        m_372 = o.m_372;
        m_376 = o.m_376;
        m_380 = o.m_380;
        m_384 = o.m_384;
        m_388 = o.m_388;
        m_392 = o.m_392;
        m_396 = o.m_396;
        m_400 = o.m_400;
        m_404 = o.m_404;
        m_408 = o.m_408;
        m_412 = o.m_412;
        m_416 = o.m_416;
        m_420 = o.m_420;
        m_424 = o.m_424;
        m_428 = o.m_428;
        m_432 = o.m_432;
        m_436 = o.m_436;
        m_440 = o.m_440;
        m_444 = o.m_444;
        m_448 = o.m_448;
        m_452 = o.m_452;
        m_456 = o.m_456;
    }
    return *this;
}
