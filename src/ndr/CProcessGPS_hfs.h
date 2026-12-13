#ifndef NDR_CPROCESSGPS_HFS_H
#define NDR_CPROCESSGPS_HFS_H

#pragma interface

#include "CContainer.h"

struct CGpsData {
    char m00[8];
    int f08;
    char m0c[4];
    int f10;
    char m14[8];
    short f1c;
    short f1e;
    short f20;
    short f22;
    short f24;
    short f26;
    char m28[2];
    short f2a;
    short f2c;
    char m2e[2];
    int f30;
    int f34;
    int f38;
    char m3c[4];
    int f40;
    char m44[4];
    short f48;
    char m4a[2];
    short f4c;
    short f4e;
    short f50;
    char m52[2];
    int f54;
    char m58[2];
    short f5a[16];
    unsigned char f7a[16];
    short f8a[16];
    short faa[16];
    short fca[16];
    char mea[0x4a];
    int f134[16];
    char m174[0x18];
    short f18c;
    char m18e[2];
    int f190;
    int f194;
    short f198;
    short f19a;
    short f19c;
    short f19e;
    char m1a0[0x10];
};

struct HfsRec12 {
    int time;
    char valid;
    int value;
};

struct HfsRec8 {
    int time;
    char valid;
    short value;
};

struct HfsRec8b {
    int time;
    char valid;
    char r5;
    char value;
    char r7;
};

struct HfsTime {
    int time;
    char valid;
    char r5;
    char hour;
    char min;
    char sec;
};

struct HfsDate {
    int time;
    char valid;
    char r5;
    short year;
    char month;
    char day;
};

struct HfsAll {
    int time;
    char valid;
    char r5;
    char f10;
    char f54;
    int f30;
    int f34;
    int f38;
    int f40;
    short f48;
    short year;
    char month;
    char day;
    char hour;
    char min;
    char sec;
    char f08;
    short f4c;
    short f50;
    short f4e;
    short f2c;
    short f2a;
    short f190;
    short f194;
    short f19a;
    short f19c;
    short f19e;
};

struct HfsSat {
    unsigned short id;
    char f5a;
    char fca;
    short f8a;
    short faa;
    short f134;
};

struct HfsSats {
    int time;
    char valid;
    char r5;
    HfsSat sat[16];
};

struct HfsRaw {
    int time;
    char valid;
    char r5;
    char data[0x3fac];
    unsigned short size;
};

struct HfsVersion {
    char version[20];
    char date[20];
};

class CProcessGPS_hfs : public CContainer {
public:
    CProcessGPS_hfs(int id, const char *name, const char *b);
    virtual ~CProcessGPS_hfs();
    virtual CValue &value(int id) __asm__("FUN_08059948");
    virtual CValue &getChangedValue(int id) __asm__("FUN_08059934");
    virtual CIOSObject *cast(const CClassInfo *info) __asm__("FUN_08058628");
    virtual const char *className() __asm__("FUN_08058600");
    virtual void notify(CIOSObject *src, int arg) __asm__("FUN_08059890");

    void setRaw(CValue &v) __asm__("FUN_08058850");
    void set80(const CGpsData &d) __asm__("FUN_08058914");
    void set81(const CGpsData &d) __asm__("FUN_08058990");
    void set82(const CGpsData &d) __asm__("FUN_08058a0c");
    void set83(const CGpsData &d) __asm__("FUN_08058a88");
    void set84(const CGpsData &d) __asm__("FUN_08058b00");
    void setTime(const CGpsData &d) __asm__("FUN_08058b80");
    void setDate(const CGpsData &d) __asm__("FUN_08058c14");
    void set87(const CGpsData &d) __asm__("FUN_08058ca0");
    void set88(const CGpsData &d) __asm__("FUN_08058d18");
    void set89(const CGpsData &d) __asm__("FUN_08058d90");
    void set8a(const CGpsData &d) __asm__("FUN_08058e08");
    void set8b(const CGpsData &d) __asm__("FUN_08058e80");
    void set8c(const CGpsData &d) __asm__("FUN_08058ef8");
    void set8d(const CGpsData &d) __asm__("FUN_08058f78");
    void set8e(const CGpsData &d) __asm__("FUN_08058ff0");
    void set8f(const CGpsData &d) __asm__("FUN_0805906c");
    void set90(const CGpsData &d) __asm__("FUN_0805913c");
    void set91(const CGpsData &d) __asm__("FUN_0805920c");
    void set92(const CGpsData &d) __asm__("FUN_0805929c");
    void set93(const CGpsData &d) __asm__("FUN_0805932c");
    void setAll(const CGpsData &d) __asm__("FUN_080593bc");
    void setSats(const CGpsData &d) __asm__("FUN_08059508");
    void setVersion() __asm__("FUN_080595f8");
    void setData(CValue &v) __asm__("FUN_080596d8");

    char m8c[0x3e80];
    int m3f0c;
    int mTime;
    CGpsData mData;
    HfsRec12 mRec80;
    HfsRec12 mRec81;
    HfsRec12 mRec82;
    HfsRec8 mRec83;
    HfsRec12 mRec84;
    HfsTime mRecTime;
    HfsDate mRecDate;
    HfsRec8b mRec87;
    HfsRec8 mRec88;
    HfsRec8 mRec89;
    HfsRec8 mRec8a;
    HfsRec8b mRec8b;
    HfsRec8b mRec8c;
    HfsRec8 mRec8d;
    HfsRec8 mRec8e;
    HfsRec8 mRec8f;
    HfsRec8 mRec90;
    HfsRec8 mRec91;
    HfsRec8 mRec92;
    HfsRec8 mRec93;
    HfsAll mRecAll;
    HfsSats mRecSats;
    HfsRaw mRaw;
    HfsVersion mVersion;
};

#endif
