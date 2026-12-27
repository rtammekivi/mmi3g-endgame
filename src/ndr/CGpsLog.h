#ifndef NDR_CGPSLOG_H
#define NDR_CGPSLOG_H

struct CLogBits {
    int m0[3];
    int mOk;
    int m10[2];
};

class CLogStream {
public:
    CLogStream(void *buf, int size);
    int put(unsigned v, int bits) __asm__("FUN_08062514");

    void *mBuf;
    int mSize;
    int mPos;
    CLogBits mBits;
    int m24;
};

struct CLogMsg {
    unsigned char kind;
    unsigned char id;
    int time;
    const void *data;
    int len;
};

class CGpsLog {
public:
    CGpsLog() {}
    int putNone(CLogStream *s, const CLogMsg *m) { return 0; }
    static CGpsLog *instance() __asm__("FUN_08062540");
    int write(int a, int b, int time, const void *buf, int n) __asm__("FUN_080632d8");

    int putNmea(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062584");
    int putUbx(CLogStream *s, const CLogMsg *m) __asm__("FUN_080625d0");
    int putFlash(CLogStream *s, const CLogMsg *m) __asm__("FUN_0806265c");
    int putKind2(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062694");
    int putSensors(CLogStream *s, const CLogMsg *m) __asm__("FUN_080626c4");
    int putKind3b(CLogStream *s, const CLogMsg *m) __asm__("FUN_0806279c");
    int putKind3c(CLogStream *s, const CLogMsg *m) __asm__("FUN_080627f4");
    int putKind3d(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062858");
    int putKind3e(CLogStream *s, const CLogMsg *m) __asm__("FUN_080628b0");
    int putKind3(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062924");
    int put80(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062998");
    int put81(CLogStream *s, const CLogMsg *m) __asm__("FUN_080629ec");
    int put82(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062a40");
    int put83(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062a94");
    int put84(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062aec");
    int put85(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062b40");
    int put86(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062bb4");
    int put87(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062c28");
    int put88(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062c80");
    int put89(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062cd8");
    int put8a(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062d30");
    int put8b(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062d88");
    int put8c(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062de0");
    int put8d(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062e38");
    int put8e(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062e90");
    int put8f(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062ee8");
    int put90(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062f40");
    int put91(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062f98");
    int put92(CLogStream *s, const CLogMsg *m) __asm__("FUN_08062ff0");
    int put93(CLogStream *s, const CLogMsg *m) __asm__("FUN_08063048");
    int put94(CLogStream *s, const CLogMsg *m) __asm__("FUN_080630a0");
    int putRaw(CLogStream *s, const CLogMsg *m) __asm__("FUN_080630ec");
    int putHfs(CLogStream *s, const CLogMsg *m) __asm__("FUN_08063138");
};

#endif
