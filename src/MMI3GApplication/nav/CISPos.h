#ifndef CISPOS_H
#define CISPOS_H

#pragma interface

extern "C" void *memset(void *target, int value, unsigned size);

typedef unsigned char UInt8;
typedef unsigned short UInt16;
typedef unsigned int UInt32;

struct SPosTrace;
class CISPosPosition;

extern SPosTrace posStateTrace __asm__("d_09d2aae8");
extern SPosTrace posErrorTrace __asm__("d_09d2ab08");
extern SPosTrace posNoticeTrace __asm__("d_09d2ab28");
extern SPosTrace posInfoTrace __asm__("d_09d2ab38");
extern SPosTrace posStartTrace __asm__("d_09d2ab48");

void navTrace(SPosTrace *trace, const char *format, ...) __asm__("FUN_08e832b0");

struct CISPosPoint {
    int m_x;
    int m_y;
};

struct CISPosGeo {
    int m_x;
    int m_y;
    char m_scale;
    short m_heading;
};

class CISPosPosition : public CISPosGeo {
public:
    CISPosPosition() { memset(this, 0, sizeof(*this)); }
    void operator=(const CISPosGeo &other) { *static_cast<CISPosGeo *>(this) = other; }
};

class CISPosXY {
public:
    CISPosXY();
    CISPosXY(float x, float y);
    float getX() const __asm__("FUN_08ee937c");
    float getY() const __asm__("FUN_08ee938c");
    CISPosXY(const CISPosXY &other);
    void move(float x, float y) __asm__("FUN_08ee94dc");
    void moveAlong(float angle, float distance) __asm__("FUN_08ee9570");

    float m_x;
    float m_y;
};

CISPosXY toMap(const CISPosGeo &position) __asm__("FUN_08ee9484");
CISPosGeo fromMap(const CISPosXY &position) __asm__("FUN_08ee93fc");
float toHeading(float angle) __asm__("FUN_08ee9344");
short addHeadings(short left, short right) __asm__("FUN_08e80db4");
int getHeadingDifference(short left, short right) __asm__("FUN_08e80d30");
float angleDifference(float left, float right) __asm__("FUN_08ee93b4");
float getAngle(const CISPosXY &from, const CISPosXY &to) __asm__("FUN_08ee95e8");
void getDelta(const CISPosXY &from, const CISPosXY &to, float &x, float &y) __asm__("FUN_08ee9724");
float getDistance(const CISPosXY &from, const CISPosXY &to) __asm__("FUN_08ee97f0");

class CISPosTwid {
public:
    CISPosTwid();
    CISPosTwid(int vid, int isReverse);
    CISPosTwid(const CISPosTwid &other);
    CISPosTwid &operator=(const CISPosTwid &other) __asm__("FUN_08ee60f0");
    int operator==(const CISPosTwid &other) const __asm__("FUN_08ee22ea");
    int getVid() const __asm__("FUN_08ede564");
    int isReverse() const __asm__("FUN_08ede574");

    int m_vid;
    int m_isReverse;
};

class IPathAttributes {
public:
    virtual int getClass();
    virtual int getState();
    virtual int get8();
    virtual int get12();
    virtual int isClosed(int isReverse);
    virtual int get20();
    virtual int get24();
    virtual int get28();
    virtual int get32();
    virtual int isTunnel();
    virtual int get40();
    virtual int get44();
    virtual int get48();
    virtual int get52();
    virtual int get56();
};

class IPath {
public:
    virtual ~IPath();
    virtual int get8();
    virtual const CISPosTwid &getTwid();
    virtual CISPosXY getStart();
    virtual CISPosXY getEnd();
    virtual CISPosXY getPoint(float offset);
    virtual float getNearestOffset(const CISPosXY &position);
    virtual float getHeadingOffset(const CISPosXY &position, float heading);
    virtual float getOffset(CISPosXY position, CISPosXY &foot, float heading, float &distance);
    virtual float getLength();
    virtual float getStartAngle();
    virtual float getEndAngle();
    virtual float getAngle(float offset);
    virtual IPathAttributes *getAttributes();
    virtual int getCarrier();
    virtual char *trace(char *buffer, int size);
};

class IPathJunction {
public:
    virtual ~IPathJunction();
    virtual int get8();
    virtual int getAmount();
    virtual IPath *getPath(int index);
    virtual void filter(int (*accept)(IPath *path, void *context), void *context);
    virtual void remove(int index);
    virtual char *trace(char *buffer, int size);
};

class IPathMap {
public:
    virtual IPath *getFirst(CISPosXY minimum, CISPosXY maximum);
    virtual IPath *getNext();
    virtual IPathJunction *getJunction(int vid, int isReverse);
    virtual int get12();
    virtual IPath *getPath(int vid, int isReverse);
};

class CISPosPathPointer {
public:
    CISPosPathPointer(int vid, int isReverse);
    CISPosPathPointer(CISPosTwid twid);
    ~CISPosPathPointer();
    IPath *operator->() const __asm__("FUN_08ee25ac");
    IPath *get() const __asm__("FUN_08ee25ac");
    int isValid() const __asm__("FUN_08ee25bc");

private:
    IPath *m_path;
};

class CISPosJunctionPointer {
public:
    CISPosJunctionPointer(int vid, int isReverse);
    CISPosJunctionPointer(CISPosTwid twid);
    ~CISPosJunctionPointer();
    IPathJunction *get() const __asm__("FUN_08ee253c");
    int isValid() const __asm__("FUN_08ee61a8");

private:
    IPathJunction *m_junction;
};

class CISPosWriter {
public:
    void open(char *data, UInt32 size) __asm__("FUN_08ee0d02");
    int isWritten() const __asm__("FUN_08ee0d2c");
    int length() const __asm__("FUN_08eee7d4");
    int write(int value) __asm__("FUN_08edf48c");
    int writeLong(int value) __asm__("FUN_08edf4ac");
    int writeShort(short value) __asm__("FUN_08eec2a4");
    int writeFlag(bool value) __asm__("FUN_08ee3980");
    int writeBytes(const void *data, int size) __asm__("FUN_08eee81c");
    int writePosition(const CISPosGeo &position) __asm__("FUN_08eee90c");

    char *m_data;
    UInt32 m_size;
    UInt32 *m_length;
    int m_isValid;
};

class CISPosReader {
public:
    void open(char *data, UInt32 size) __asm__("FUN_08eee948");
    int isValid() const __asm__("FUN_08ee0d3c");
    int readValue(int size) __asm__("FUN_08eeea44");
    const char *next(int size) __asm__("FUN_08eeea18");
    void readByte(char &value) __asm__("FUN_08eeeb24");
    void readShort(short &value) __asm__("FUN_08eec2c4");
    void readLong(int &value) __asm__("FUN_08edf52c");
    void readFlag(char &value) __asm__("FUN_08ee39a0");
    void readPosition(CISPosGeo *position) __asm__("FUN_08eeeb44");
    int size() const __asm__("FUN_08ee0d4c");
    void read(int &value) __asm__("FUN_08edf50c");

    char *m_data;
    UInt32 m_size;
    UInt32 m_position;
    int m_isValid;
    int m_isSwapped;
};

struct SPosVehicle {
    UInt16 m_time;
    char m_2[8];
    short m_speed;
    UInt32 m_wheelWay;
    short m_direction;
    char m_18[2];
    float m_way;
    float m_accuracy;
    char m_28[8];
    float m_drift;
    float m_turn;
    char m_44[8];
    float m_carSpeed;
};

const CISPosGeo *getLastPosition() __asm__("FUN_08edf608");
const SPosVehicle *getVehicle() __asm__("FUN_08edf5e4");

class CISPosMatchValue {
public:
    enum { MaximumAmount = 10 };

    CISPosMatchValue();
    int getMaximum() const __asm__("FUN_08ee3b28");
    void raise(int value) __asm__("FUN_08ee3b10");
    int getMatchValue() const __asm__("FUN_08ee3a94");
    void reset() __asm__("FUN_08ee3aa4");
    int add(int value) __asm__("FUN_08ee39ec");
    void decrease(int value) __asm__("FUN_08ee3adc");
    void reduce(int value) __asm__("FUN_08ee3b38");
    void inherit(const CISPosMatchValue *other) __asm__("FUN_08ee3b84");

    int m_amount;
    int m_index;
    int m_values[MaximumAmount];
    int m_mean;
    int m_maximum;
    int m_average;
};

class CISPosRankedMatch : public CISPosMatchValue {
public:
    CISPosRankedMatch() : m_60(0) {}
    int get60() const { return m_60; }
    void set60(int value) { m_60 = value; }
    int getMean() const { return m_mean; }
    int getScore() const { return m_mean + (m_60 << 4); }

    int m_60;
};

class CISPosDistance {
public:
    CISPosDistance() : m_heading(0), m_way(0), m_lastWay(0), m_margin(0), m_isMarked(0), m_20(0) {}

    short m_heading;
    int m_way;
    int m_lastWay;
    int m_margin;
    int m_isMarked;
    int m_20;
};

class CISPosFalt;

class CISPosPossibility {
public:
    virtual void clear();
    virtual void reset(CISPosFalt *falt) __asm__("FUN_08eeb4ca");
    virtual void inherit(const CISPosPossibility *other, int isKept) __asm__("FUN_08eeb4e0");
    virtual void setState(int state) __asm__("FUN_08eeb500");
    virtual void check() = 0;

    void setFalt(CISPosFalt *falt) { m_falt = falt; }

    CISPosFalt *m_falt;
    int m_state;
};

class CISPosTunnelPossibility : public CISPosPossibility {
public:
    CISPosTunnelPossibility();
    virtual void clear();
    virtual void reset(CISPosFalt *falt) __asm__("FUN_08eeb588");
    void inherit(const CISPosTunnelPossibility *other, int isKept) __asm__("FUN_08eeb538");
    virtual void check() __asm__("FUN_08eebad4");
    virtual void update() __asm__("FUN_08eeb2bc");

    int m_12;
};

class CISPosFrcPossibility : public CISPosPossibility {
public:
    CISPosFrcPossibility();
    virtual void check() __asm__("FUN_08eeb830");
};

class CISPosOnewayPossibility : public CISPosPossibility {
public:
    CISPosOnewayPossibility();
    virtual void check() __asm__("FUN_08eebbf4");
};

class CISPosParkingPossibility : public CISPosPossibility {
public:
    CISPosParkingPossibility();
    virtual void check() __asm__("FUN_08eeb9f0");
    virtual void update() __asm__("FUN_08eebd00");
};

class CISPosRestingAreaPossibility : public CISPosPossibility {
public:
    CISPosRestingAreaPossibility();
    virtual void check() __asm__("FUN_08eeb93c");
};

class CISPosSpeedPossibility : public CISPosPossibility {
public:
    CISPosSpeedPossibility();
    virtual void clear();
    virtual void reset(CISPosFalt *falt) __asm__("FUN_08eec060");
    void inherit(const CISPosSpeedPossibility *other, int isKept) __asm__("FUN_08eec010");
    virtual void check() __asm__("FUN_08eeb690");

    int m_12;
};

class CISPosAutoRoutePossibility : public CISPosPossibility {
public:
    CISPosAutoRoutePossibility();
    virtual void check() __asm__("FUN_08eec094");
};

class CISPosUturnPossibility : public CISPosPossibility {
public:
    CISPosUturnPossibility();
    virtual void check() __asm__("FUN_08eeb5bc");
};

class CISPosRoadPossibility : public CISPosPossibility {
public:
    CISPosRoadPossibility();
    virtual void clear();
    virtual void reset(CISPosFalt *falt) __asm__("FUN_08eec260");
    void inherit(const CISPosRoadPossibility *other, int isKept) __asm__("FUN_08eec1b8");
    virtual void check() __asm__("FUN_08eeb1c8");

    int m_12;
    short m_form;
    short m_class;
    int m_20;
};

class CISPosPHGeometry {
public:
    CISPosPHGeometry();
    int getDistance(const CISPosGeo *position) const __asm__("FUN_08eec310");
    void estimate(IPath *path) __asm__("FUN_08eec6cc");
    void save(CISPosWriter &stream) const __asm__("FUN_08eecc5c");
    void load(CISPosReader &stream) __asm__("FUN_08eecd04");

    CISPosGeo m_center;
    int m_minimumX;
    int m_minimumY;
    int m_maximumX;
    int m_maximumY;
    short m_direction;
};

class CISPosFalt {
public:
    enum {
        State_50 = 50, State_51, State_52, State_53, State_54, State_55, State_56, State_57, State_58, State_59, State_60, State_61, State_62, State_63, State_64
    };

    IPath *getPath() __asm__("FUN_08edf5b4");
    int getOffset() __asm__("FUN_08ee0d5c");
    void enumerate(int (*filter)(IPath *path, int *maximum), int *maximum) __asm__("FUN_08ee6108");
    int getSuccessorAmount() __asm__("FUN_08edf594");
    IPath *getSuccessor(int index) __asm__("FUN_08ee3ffc");
    int getState() const { return m_state; }
    void inheritGeometry(const CISPosFalt *other) __asm__("FUN_08ee230c");
    float getBaseTolerance() __asm__("FUN_08ee3cf0");
    float updateTolerance(int isNew) __asm__("FUN_08ee407c");
    void setMatchValue(int value) __asm__("FUN_08ee3ecc");
    int isNearStart() __asm__("FUN_08ee3b54");
    int isNearEnd() __asm__("FUN_08ee450c");
    int isInside() __asm__("FUN_08ee4554");
    short updateHeading() __asm__("FUN_08ee3de4");
    int updateWay() __asm__("FUN_08ee3e1c");
    int isBest() __asm__("FUN_08ee3e7c");
    int isAlone() __asm__("FUN_08ee3f44");
    void kill(const char *reason, int isForced) __asm__("FUN_08ee3fa0");
    void updatePosition() __asm__("FUN_08ee41c8");
    void inheritPossibilities(CISPosFalt *other) __asm__("FUN_08ee4278");
    void init(CISPosFalt *other) __asm__("FUN_08ee4420");
    int getFlags() __asm__("FUN_08ee4590");
    int getTurn(IPath *next)
    {
        short start = static_cast<short>(toHeading(next->getStartAngle()) + 0.5f);
        short end = static_cast<short>(toHeading(getPath()->getEndAngle()) + 0.5f);
        return addHeadings(end, start);
    }

    int getTurnDifference(IPath *next)
    {
        short start = static_cast<short>(toHeading(next->getStartAngle()) + 0.5f);
        short end = static_cast<short>(toHeading(getPath()->getEndAngle()) + 0.5f);
        return getHeadingDifference(end, start);
    }

    CISPosFalt();
    void reset() __asm__("FUN_08ee4d58");
    void clear() __asm__("FUN_08ee3d34");
    int init(int vid, int isReverse) __asm__("FUN_08ee4bf0");
    void resetPossibilities() __asm__("FUN_08ee3d5c");
    int setMargin(int margin) __asm__("FUN_08ee46e4");
    const CISPosGeo &updateCar() __asm__("FUN_08ee4768");
    void save(CISPosWriter &stream) __asm__("FUN_08ee48c4");
    void load(CISPosReader &stream) __asm__("FUN_08ee4ae0");
    short updateEndTurn() __asm__("FUN_08ee49c8");
    int isTunnelPossible() __asm__("FUN_08ee3eb4");
    int getCarrier() __asm__("FUN_08ee405c");
    void decreaseMatch(int value, const char *reason) __asm__("FUN_08ee3fd0");
    int getIndex() const __asm__("FUN_08ee39d8");
    int isDeadEnd() { return getSuccessorAmount() <= 1; }
    void reduceMatch(int value, const char *reason) __asm__("FUN_08ee3fe8");

    CISPosFalt *m_next;
    char m_index;
    char m_rank;
    short m_turn;
    short m_endTurn;
    float m_baseTolerance;
    float m_tolerance;
    float m_offset;
    CISPosPosition m_position;
    int m_heading;
    CISPosPosition m_start;
    CISPosPHGeometry m_geometry;
    int m_84;
    int m_88;
    int m_92;
    int m_96;
    short m_100;
    int m_104;
    int m_isLoaded;
    IPathJunction *m_successors;
    int m_state;
    char m_flags;
    CISPosRankedMatch m_match;
    CISPosDistance m_distance;
    CISPosTunnelPossibility m_tunnel;
    CISPosFrcPossibility m_frc;
    CISPosOnewayPossibility m_oneway;
    CISPosParkingPossibility m_parking;
    CISPosRestingAreaPossibility m_restingArea;
    CISPosSpeedPossibility m_speed;
    CISPosAutoRoutePossibility m_autoRoute;
    CISPosUturnPossibility m_uturn;
    CISPosRoadPossibility m_road;
};

class CISPosFaltMan;

class CISPosFaltCleanup {
public:
    virtual int cleanup() = 0;

    CISPosFaltMan *m_man;
};

class CISPosFaltKlmnRangeCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltKlmnRangeCleanup();
    virtual int cleanup() __asm__("FUN_08eeedd8");
    int getRange() __asm__("FUN_08eeed98");
};

class CISPosFaltRelValCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltRelValCleanup();
    virtual int cleanup() __asm__("FUN_08eeebf4");
};

class CISPosFaltDoubleCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltDoubleCleanup();
    virtual int cleanup() __asm__("FUN_08eeec74");
};

class CISPosFaltLimitCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltLimitCleanup();
    virtual int cleanup() __asm__("FUN_08eeeed4");
};

class CISPosFaltWaitCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltWaitCleanup();
    virtual int cleanup() __asm__("FUN_08eef00c");
};

class CISPosFaltUturnCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltUturnCleanup();
    virtual int cleanup() __asm__("FUN_08eef0cc");
};

class CISPosFaltZombieCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltZombieCleanup();
    virtual int cleanup() __asm__("FUN_08eef1a4");
};

class CISPosFaltStartupCleanup : public CISPosFaltCleanup {
public:
    CISPosFaltStartupCleanup();
    virtual int cleanup() __asm__("FUN_08eef228");
};

class CISPosBendCheck {
public:
    CISPosBendCheck();
    int hasBend(IPath *path) __asm__("FUN_08ee39c0");
    int check() __asm__("FUN_08eeae40");

    IPath *m_path;
    int m_4;
    int m_nearLimit;
    int m_nearAngle;
    int m_maximumLength;
    int m_angle;
    short m_maximumAmount;
};

class CISPosFaltOrder {
public:
    enum { MaximumAmount = 16 };

    CISPosFaltOrder() { memset(m_falts, 0, sizeof(m_falts)); }

    CISPosFalt *m_falts[MaximumAmount];
};

class CISPosFaltMan {
public:
    enum { MaximumAmount = CISPosFaltOrder::MaximumAmount };

    CISPosFaltMan();

    void killAll(int isTraced) __asm__("FUN_08ee58fc");
    void reset() __asm__("FUN_08ee5080");
    void save(CISPosWriter &stream) __asm__("FUN_08ee5278");
    void load(CISPosReader &stream) __asm__("FUN_08ee5c60");
    CISPosFalt *create(int vid, int isReverse) __asm__("FUN_08ee5a10");
    void start(CISPosFalt *falt) __asm__("FUN_08ee5944");
    void count() __asm__("FUN_08ee3ef8");
    int isStarting() __asm__("FUN_08ee0d8c");
    int leaveTunnel(int reason) __asm__("FUN_08ee5314");
    int isInTunnel(int state) __asm__("FUN_08ee5420");
    void updateState() __asm__("FUN_08ee555c");
    void sort() __asm__("FUN_08ee56e8");
    void removeDead() __asm__("FUN_08ee57dc");
    char removeExcess() __asm__("FUN_08ee589c");
    int mark(CISPosFalt *falt) __asm__("FUN_08ee59a4");
    void loadFalt(CISPosReader &stream) __asm__("FUN_08ee5b58");
    void clearFlags() __asm__("FUN_08ee5d26");
    void clearFixes() __asm__("FUN_08ee5fd4");
    void updateSerpentine() __asm__("FUN_08ee5d7c");
    void stopSerpentine() __asm__("FUN_08ee5d0c");
    void delaySerpentine(int way) __asm__("FUN_08ee5d50");
    void sortFalts(CISPosFalt **falts, int amount, int size, int (*compare)(CISPosFalt *const *left, CISPosFalt *const *right)) __asm__("FUN_08ee52f8");

    int getState() const { return m_state; }
    char getActive() const { return m_active; }
    CISPosFalt *best() const { return m_amount ? m_order.m_falts[0] : 0; }

    char m_amount;
    char m_active;
    int m_state;
    UInt32 m_flags;
    int m_age;
    short m_maximumAmount;
    CISPosFalt m_items[MaximumAmount];
    CISPosFaltOrder m_order;
    CISPosFalt *m_free;
    CISPosFalt *m_used;
    int m_maximumRank;
    CISPosFaltKlmnRangeCleanup m_klmnRange;
    CISPosFaltRelValCleanup m_relVal;
    CISPosFaltDoubleCleanup m_double;
    CISPosFaltLimitCleanup m_limit;
    CISPosFaltWaitCleanup m_wait;
    CISPosFaltUturnCleanup m_uturn;
    CISPosFaltZombieCleanup m_zombie;
    CISPosFaltStartupCleanup m_startup;
    CISPosBendCheck m_bendCheck;
    enum { Serpentine_Off, Serpentine_Starting, Serpentine_On, Serpentine_Leaving };

    int m_serpentine;
    char m_marks;
    short m_delay;
    int m_tunnelWay;
};

class CISPosConnector {
public:
    CISPosFalt *succeed(int vid, int isReverse, CISPosFalt *falt) __asm__("FUN_08ee61d0");
    CISPosFalt *succeed(const CISPosTwid &twid, CISPosFalt *falt) __asm__("FUN_08ee6208");
    int hasFalt(int vid, int isReverse) __asm__("FUN_08ee6250");
    int isPossible(IPath *path) __asm__("FUN_08ee62f4");
    CISPosFalt *follow(IPath *path, CISPosFalt *falt) __asm__("FUN_08ee6404");
    void connect(CISPosFalt *falt) __asm__("FUN_08ee64c0");
    int goBack(CISPosFalt *falt) __asm__("FUN_08ee6860");
    void turn(CISPosFalt *falt) __asm__("FUN_08ee6a64");
    void turnAround(CISPosFalt *falt) __asm__("FUN_08ee6ae8");
    void checkTurn(CISPosFalt *falt) __asm__("FUN_08ee6f88");
    void leaveRoad(CISPosFalt *falt) __asm__("FUN_08ee7058");

    int m_0;
    CISPosFaltMan *m_man;
};

class CISPosMover : public CISPosConnector {
public:
    void adjust(CISPosFalt *falt) __asm__("FUN_08eece08");
    void checkRoad(CISPosFalt *falt, int difference) __asm__("FUN_08eecfd8");
    void move(CISPosFalt *falt) __asm__("FUN_08eed27c");
    void moveOnParking(CISPosFalt *falt) __asm__("FUN_08eed518");
    void moveWaiting(CISPosFalt *falt) __asm__("FUN_08eed59c");
    void moveZombie(CISPosFalt *falt) __asm__("FUN_08eed780");
    void moveOffRoad(CISPosFalt *falt) __asm__("FUN_08eed7b8");
    void update(CISPosFalt *falt) __asm__("FUN_08eed808");

    int m_8;
    CISPosFaltMan *m_falts;
};

class CISPosHit {
public:
    CISPosHit(int vid = 0, int isReverse = 1, float offset = 0.0f, float distance = 0.0f);
    int getVid() const __asm__("FUN_08ee2348");
    int isReverse() const __asm__("FUN_08ee2358");
    float getOffset() const __asm__("FUN_08ee2368");
    float getDistance() const __asm__("FUN_08ee237a");

    int m_vid;
    int m_isReverse;
    float m_offset;
    float m_distance;
};

class CISPosHits {
public:
    enum { MaximumAmount = 20 };

    CISPosHits(int radius, int angle, int minimumLength, int maximumClass, int minimumSpeed, int isForced, int isNew);
    int getRadius() const __asm__("FUN_08ee23e4");
    int getAngle() const __asm__("FUN_08ee23f4");
    int getMinimumLength() const __asm__("FUN_08ee2404");
    int getMaximumClass() const __asm__("FUN_08ee2414");
    int getMinimumSpeed() const __asm__("FUN_08ee2424");
    int isForced() const __asm__("FUN_08ee2434");
    int isNew() const __asm__("FUN_08ee2444");
    int getAmount() const __asm__("FUN_08ee2454");
    void sort() __asm__("FUN_08ee27dc");
    void sortByTunnel() __asm__("FUN_08ee2800");
    void add(const CISPosHit &hit) __asm__("FUN_08ee25d4");
    CISPosHit &operator[](int index) __asm__("FUN_08ee2464");

    int m_radius;
    int m_angle;
    int m_minimumLength;
    int m_maximumClass;
    int m_minimumSpeed;
    int m_isForced;
    int m_isNew;
    int m_amount;
    CISPosHit m_hits[MaximumAmount];
};

struct CISPosCallback {
    void call(CISPosGeo position, int radius, int amount) __asm__("FUN_08ee28f4");

    void (*m_function)(void *argument, CISPosGeo position, int radius, int amount);
    void *m_argument;
};

class CISPosFlash {
public:
    void reset() __asm__("FUN_08ee2870");
    int search(int isForced, int isNew, CISPosFalt *falt) __asm__("FUN_08ee32c0");
    int check(CISPosHits &hits, IPath *path) __asm__("FUN_08ee2940");
    void find(CISPosHits &hits) __asm__("FUN_08ee2e9c");
    int createFalts(CISPosHits &hits, int maximum, CISPosFalt *falt) __asm__("FUN_08ee3048");
    int isTooEarly() __asm__("FUN_08ee31e4");
    float getWeight(IPath *path, int direction, int radius, CISPosGeo position, int angle, float &offset, int &isReverse) __asm__("FUN_08ee3454");
    IPath *findBest(CISPosGeo position, int direction, int radius, int angle, float &weight, float &offset, int &isReverse) __asm__("FUN_08ee37d0");

    char m_0[68];
    CISPosCallback m_callback;
    char m_76[4];
    UInt32 m_way;
    int m_wayTime;
    int m_time;
    int m_mark;
    int m_96;
    char m_100[48];
    CISPosGeo m_position;
    char m_160[36];
    int m_startOffset;
    char m_200[500];
};

class CISPosHistory {
public:
    enum { State_Straight, State_Entering, State_Inside, State_Leaving };

    CISPosHistory(CISPosFaltMan *falts);
    void reset() __asm__("FUN_08eed988");
    int getDifference(short left, short right) __asm__("FUN_08eeda04");
    void updateStates() __asm__("FUN_08eeda44");
    void normalize() __asm__("FUN_08eedad0");
    int rateOffRoad(CISPosFalt *falt) __asm__("FUN_08eedb38");
    int rateTunnel(CISPosFalt *falt) __asm__("FUN_08eedb64");
    int rateHeading(CISPosFalt *falt) __asm__("FUN_08eedb78");
    int rateDistance(CISPosFalt *falt) __asm__("FUN_08eedba4");
    void updateHeading() __asm__("FUN_08eedbe4");
    int rateEnd(CISPosFalt *falt) __asm__("FUN_08eedc38");
    int rateStart(CISPosFalt *falt) __asm__("FUN_08eedd44");
    int rateCourse(CISPosFalt *falt) __asm__("FUN_08eedea0");
    int rateRoundabout(CISPosFalt *falt) __asm__("FUN_08eedf3c");
    void rate(CISPosFalt *falt) __asm__("FUN_08eee0a0");
    void estimate() __asm__("FUN_08eee318");
    void updatePossibilities(CISPosFalt *falt) __asm__("FUN_08eee534");
    void checkPossibilities(CISPosFalt *falt) __asm__("FUN_08eee598");
    void applyPossibilities() __asm__("FUN_08eee6a4");
    void update() __asm__("FUN_08eee710");
    void enter() __asm__("FUN_08eee220");
    void leave() __asm__("FUN_08eee304");

    CISPosFaltMan *m_falts;
    int m_way;
    int m_state;
    char m_direction;
    UInt32 m_startWay;
    CISPosPosition m_position;
    short m_heading;
};

struct SStartPosition {
    enum { Magic = 0x1fbc39 };

    int m_magic;
    CISPosGeo m_position;
    short m_direction;
    char m_kind;
};

struct SPosSatellites {
    char m_0[8];
    int m_fix;
    char m_12[16];
    short m_time[6];
    char m_40[8];
    int m_latitude;
    int m_longitude;
    int m_dilution;
};

struct SPosSatelliteMessage {
    short m_isValid;
    short m_fix;
    short m_isNorth;
    short m_latitudeDegrees;
    short m_latitudeMinutes;
    short m_latitudeSeconds;
    short m_isEast;
    short m_longitudeDegrees;
    short m_longitudeMinutes;
    short m_longitudeSeconds;
    short m_time[6];
    short m_dilution;
};

struct SPosNext {
    int m_vid;
    int m_offset;
    char m_isForward;
};

struct SPosCandidate {
    enum { Kind_51, Kind_Road, Kind_Search, Kind_Zombie };

    int m_vid;
    char m_isForward;
    char m_kind;
    short m_heading;
    int m_offset;
    int m_way;
    int m_match;
    int m_mean;
    SPosNext m_next;
};

struct SPosResult {
    enum { MaximumAmount = 10 };

    SPosResult() { memset(this, 0, sizeof(*this)); }
    int getLink() const { return m_candidates[0].m_vid | (m_candidates[0].m_isForward == 1); }

    char m_state;
    char m_kind;
    char m_source;
    int m_vid;
    int m_restingArea;
    short m_amount;
    short m_time;
    int m_way;
    short m_roadAmount;
    int m_lastVid;
    CISPosGeo m_lastPosition;
    int m_40;
    CISPosGeo m_position;
    CISPosGeo m_parking;
    short m_accuracy;
    short m_direction;
    short m_isUturn;
    short m_isLost;
    UInt16 m_isBackward;
    char m_letter;
    short m_80;
    SPosCandidate m_candidates[MaximumAmount];
    CISPosGeo m_carPosition;
    CISPosGeo m_nextPosition;
    int m_468;
    int m_startWay;
    short m_isTurning;
    short m_isRestarting;
    short m_480;
    short m_482;
};

struct SPosSummary {
    enum { State_None, State_Search, State_Fix, State_OffRoad, State_OnRoad };

    SPosSummary() { memset(this, 0, sizeof(*this)); }
    int m_state;
    CISPosGeo m_position;
    int m_link;
    int m_match;
    int m_offset;
    short m_time;
    short m_heading;
    short m_speed;
    char m_34[18];
    SPosSatelliteMessage m_satellites;
    short m_86;
    short m_fixState;
    short m_version;
};

class CISPosBasket {
public:
    int hasStart() const __asm__("FUN_08ee2238");
    int readStart(SStartPosition *start) __asm__("FUN_08ee21c4");
    void clearStart() __asm__("FUN_08ee2190");
    void write(const SPosResult *result) __asm__("FUN_08ee215c");
    void write(const SPosSummary *summary) __asm__("FUN_08ee2178");

    short m_counter;
};

class CISPosDemoRoute {
public:
    enum { MaximumAmount = 16 };

    CISPosDemoRoute();
    void reset() __asm__("FUN_08ee7268");
    int getLink() __asm__("FUN_08ee72de");
    int getNextLink() __asm__("FUN_08ee7306");
    int isEmpty() __asm__("FUN_08ee7334");
    int read(int isConnected) __asm__("FUN_08ee7364");

    int m_offset;
    int m_links[MaximumAmount];
    int m_last;
    UInt32 m_index;
    int m_isLeaving;
};

class CISPosDemo {
public:
    CISPosDemo();
    void setPosition(const CISPosGeo *position, int direction) __asm__("FUN_08ee7a70");
    void start() __asm__("FUN_08ee7bdc");
    void match(const CISPosGeo *position, int direction) __asm__("FUN_08ee78e0");
    int readGuidance(int *isGuiding) __asm__("FUN_08ee76d4");
    int getTarget(CISPosGeo *target) __asm__("FUN_08ee783c");
    void turn(short heading) __asm__("FUN_08ee7d20");
    void update() __asm__("FUN_08ee7d6c");
    int setPeriod(UInt32 period) __asm__("FUN_08ee8908");
    int setFactor(float factor)
    {
        if (factor < 0.0f || factor > 5.0f)
            return 0;
        m_factor = factor;
        return 1;
    }
    void setActive(int isActive) { m_isActive = isActive; }
    void connect() { m_isConnected = 1; }
    int isActive() const { return m_isActive; }

    SPosResult m_result;
    SPosSummary m_summary;
    int m_isActive;
    int m_mark;
    short m_wait;
    short m_counter;
    UInt16 m_guidanceTime;
    float m_speed;
    short m_596;
    int m_targetSpeed;
    CISPosDemoRoute m_route;
    int m_isConnected;
    float m_factor;
    int m_isLeavingCountry;
    UInt16 m_period;
    short m_direction;
    int m_isStarted;
};

class CISPosCar {
public:
    void setPosition(const CISPosGeo &position, int direction) __asm__("FUN_08ef04f8");
    void setCalibration(int value) __asm__("FUN_08ee0604");
    int isDrivingLeft() __asm__("FUN_08ee0cd8");
    int isTurning() __asm__("FUN_08edf348");
    int isRestarting() __asm__("FUN_08edf35c");
    void setTunnelPosition(const CISPosGeo &position) __asm__("FUN_08ee3bdc");
    void setTunnelExit(const CISPosGeo &position, int isSafe, int heading) __asm__("FUN_08ef045c");
    int getSteering() const __asm__("FUN_08ee3bc8");
    void setFound(int isFound) __asm__("FUN_08edf3b4");
    const SPosSatellites *getSatellites() __asm__("FUN_08ee0cb0");
    int getSatelliteState() __asm__("FUN_08ee0cc4");
    void setOffRoad(int isOffRoad) __asm__("FUN_08edf444");
    int getFixState() const { return m_fixState; }
    UInt32 getWay() const { return m_way; }

    char m_0[5708];
    UInt32 m_way;
    char m_5712[12];
    float m_deviationX;
    float m_deviationY;
    char m_5732[44];
    CISPosGeo m_tunnelPosition;
    char m_5788[444];
    int m_fixState;
};

class CISPosKernel {
public:
    enum { Road_Off, Road_On, Road_Unknown };

    void save(CISPosWriter &stream) const __asm__("FUN_08edf744");
    void load(CISPosReader &stream) __asm__("FUN_08edf7d4");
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
    int m_carparkMode;
    int m_restingArea;
    char m_24[8];
    int m_meterSinceOnRoad;
    int m_meterSinceOffRoad;
    int m_lastVid;
    char m_44[12];
    int m_delay;
    CISPosPoint m_xStart;
    int m_68;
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
    int getFixState() __asm__("FUN_08ede664");
    int isClosed(IPath *path) __asm__("FUN_08ee0db8");
    void getStorage(char **data, UInt32 *size) __asm__("FUN_08ee0e08");
    int hasFix() const __asm__("FUN_08ee24bc");
    IPathMap *getMap() __asm__("FUN_08ee24a8");
    CISPosDemo *getDemo() { return &m_demo; }
    CISPosCar *getCar() { return &m_car; }

    char m_0[12];
    int m_isOldStorage;
    CISPosKernel m_kernel;
    CISPosFaltMan m_falts;
    CISPosFlash m_flash;
    CISPosHistory m_history;
    CISPosBasket m_basket;
    CISPosDemo m_demo;
    CISPosCar m_car;
};

CISPosMainObj *getPosition() __asm__("FUN_08ee8698");
CISPosKernel *getKernel() __asm__("FUN_08ee8788");

#endif
