#ifndef CISPOS_H
#define CISPOS_H

#pragma interface

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct SPosTrace;

extern SPosTrace posStateTrace __asm__("d_09d2aae8");
extern SPosTrace posErrorTrace __asm__("d_09d2ab08");
extern SPosTrace posNoticeTrace __asm__("d_09d2ab28");
extern SPosTrace posInfoTrace __asm__("d_09d2ab38");
extern SPosTrace posStartTrace __asm__("d_09d2ab48");

void navTrace(SPosTrace *trace, const char *format, ...) __asm__("FUN_08e832b0");

struct CISPosGeo {
    int m_x;
    int m_y;
    int m_z;
};

class IPathAttributes {
public:
    virtual int getClass();
    virtual int getState();
    virtual int get8();
    virtual int get12();
    virtual int isClosed(int isReverse);
};

class IPath {
public:
    virtual int get0();
    virtual int get4();
    virtual int get8();
    virtual const void *getTwid();
    virtual int get16();
    virtual int get20();
    virtual int get24();
    virtual int get28();
    virtual int get32();
    virtual int get36();
    virtual float getStartAngle();
    virtual float getEndAngle();
    virtual int get48();
    virtual int get52();
    virtual IPathAttributes *getAttributes();
};

struct SPosVehicle {
    char m_0[10];
    short m_speed;
    char m_12[4];
    short m_direction;
    char m_18[2];
    float m_way;
    float m_accuracy;
    char m_28[24];
    float m_offset;
};

const SPosVehicle *getVehicle() __asm__("FUN_08edf5e4");

class CISPosPHGeometry {
public:
    int getMatchValue() const __asm__("FUN_08ee3a94");

    char m_0[64];
    short m_quality;
    char m_66[146];
    int m_212;
};

class CISPosFalt {
public:
    enum { State_52 = 52, State_53 = 53, State_54 = 54, State_56 = 56, State_62 = 62, State_64 = 64 };

    IPath *getPath() __asm__("FUN_08edf5b4");
    int getState() const { return m_state; }

    CISPosFalt *m_next;
    char m_4[112];
    int m_state;
    char m_120[4];
    CISPosPHGeometry m_geometry;
};

class CISPosFaltMan {
public:
    enum { MaximumAmount = 16 };

    void killAll(int isTraced) __asm__("FUN_08ee58fc");
    void reset() __asm__("FUN_08ee5080");

    CISPosFalt *best() const { return m_amount ? m_order[0] : 0; }

    char m_amount;
    char m_1;
    int m_state;
    int m_8;
    int m_age;
    short m_16;
    CISPosFalt m_items[MaximumAmount];
    CISPosFalt *m_order[MaximumAmount];
    CISPosFalt *m_free;
    CISPosFalt *m_used;
    char m_159c[96];
    int m_15fc;
    char m_1600;
    short m_1602;
    int m_1604;
};

class CISPosFlash {
public:
    void reset() __asm__("FUN_08ee2870");
    int search(int isForced, int isNew, CISPosFalt *falt) __asm__("FUN_08ee32c0");

    char m_0[700];
};

class CISPosHistory {
public:
    void update() __asm__("FUN_08eee710");

    char m_0[40];
};

class CISPosDemo {
public:
    void setPosition(const CISPosGeo &position, int direction) __asm__("FUN_08ee7a70");
    int isActive() const { return m_isActive; }

    char m_0[576];
    int m_isActive;
};

class CISPosCar {
public:
    void setPosition(const CISPosGeo &position, int direction) __asm__("FUN_08ef04f8");
    void setCalibration(int value) __asm__("FUN_08ee0604");
    int isDrivingLeft() __asm__("FUN_08ee0cd8");
    int isTurning() __asm__("FUN_08edf348");
    int isRestarting() __asm__("FUN_08edf35c");
    void setFound(int isFound) __asm__("FUN_08edf3b4");
    void setOffRoad(int isOffRoad) __asm__("FUN_08edf444");
};

class CISPosTracker {
public:
    enum { Road_Off, Road_On, Road_Unknown };

    void updateFalts() __asm__("FUN_08ee0030");
    void resetIfLost() __asm__("FUN_08ee0070");
    void updateRoadState() __asm__("FUN_08ee00cc");
    void match() __asm__("FUN_08ee0128");
    void update() __asm__("FUN_08ee03b8");
    void addWay(int speed) __asm__("FUN_08edff68");
    void checkStop(int speed) __asm__("FUN_08edff90");
    void prepare() __asm__("FUN_08edfac4");
    void finish() __asm__("FUN_08edfcb4");
    void publish() __asm__("FUN_08edfd6c");
    void trace() __asm__("FUN_08edff0c");

    int hasTunnel() const { return m_58 != 0; }

    int m_0;
    int m_roadState;
    int m_isReliable;
    int m_way;
    int m_isLost;
    char m_20[52];
    int m_lostWay;
    void *m_observation;
    CISPosFaltMan *m_falts;
    int m_54;
    int m_58;
    int m_isChanged;
    int m_restartState;
    char m_64[16];
};

class CISPosMainObj {
public:
    void restart() __asm__("FUN_08ee061c");

    char m_0[16];
    CISPosTracker m_tracker;
    CISPosFaltMan m_falts;
    CISPosFlash m_flash;
    CISPosHistory m_history;
    CISPosDemo m_demo;
    char m_1bb4[124];
    CISPosCar m_car;
};

CISPosMainObj *getPosition() __asm__("FUN_08ee8698");

#endif
