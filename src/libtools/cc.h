struct CC;
typedef struct CCT { int w0; volatile int w4; int w8; int w12; int w16; int w20; int w24; volatile int w28; int w32; long long l36; int w44; int w48; volatile long long l52; int w60; volatile long long l64; volatile int w72; long long l76; int w84; int w88; int w92; } CCT;
typedef struct CCH { struct CC *c; volatile unsigned char b4; volatile unsigned char b5; volatile int w8; int w12; volatile int w16; volatile long long l20; int src; int w32; int w36; int w40; int w44; int w48; int w52; int w56; struct CCH *w60; CCT t; } CCH;
typedef struct CCS { int w0, w4, w8, w12, w16, w20, w24, w28, w32; } CCS;
typedef struct CC { CCH **ch; int n; volatile int w8; int w12; int w16; int w20; int w24; int w28; int w32; int w36; int w40; int w44; int w48; int w52; int w56; long long (*clock)(void); CCS s; int p100[63]; int w352; int w356; } CC;
