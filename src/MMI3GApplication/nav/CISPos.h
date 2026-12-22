#ifndef CISPOS_H
#define CISPOS_H

#pragma interface

extern "C" void *memset(void *target, int value, unsigned size);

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

struct CISPosPoint {
    int m_x;
    int m_y;
};

struct CISPosGeo {
    int m_x;
    int m_y;
    int m_z;
};

class CISPosPosition : public CISPosGeo {
public:
    CISPosPosition() { memset(this, 0, sizeof(*this)); }
    void operator=(const CISPosGeo &other) { *static_cast<CISPosGeo *>(this) = other; }
};

class CISPosXY {
public:
    CISPosXY();
    CISPosXY(const CISPosXY &other) : m_x(other.m_x), m_y(other.m_y) {}

    float m_x;
    float m_y;
};

CISPosXY toMap(const CISPosGeo &position) __asm__("FUN_08ee9484");
CISPosGeo fromMap(const CISPosXY &position) __asm__("FUN_08ee93fc");
float toHeading(float angle) __asm__("FUN_08ee9344");
float angleDifference(float left, float right) __asm__("FUN_08ee93b4");

class CISPosTwid {
public:
    CISPosTwid(int vid, int isReverse);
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
    virtual int get16();
    virtual int get20();
    virtual CISPosXY getPoint(float offset);
    virtual int get28();
    virtual int get32();
    virtual float getOffset(CISPosXY position, CISPosXY &foot, float &distance, float start);
    virtual float getLength();
    virtual float getStartAngle();
    virtual float getEndAngle();
    virtual float getAngle(float offset);
    virtual IPathAttributes *getAttributes();
    virtual int getCarrier();
};

class IPathJunction {
public:
    virtual ~IPathJunction();
    virtual int get8();
    virtual int getAmount();
    virtual IPath *getPath(int index);
};

class IPathMap {
public:
    virtual IPath *getFirst(CISPosXY minimum, CISPosXY maximum);
    virtual IPath *getNext();
    virtual IPathJunction *getJunction(int vid, int isReverse);
};

class CISPosWriter {
public:
    void open(char *data, UInt32 size) __asm__("FUN_08ee0d02");
    int isWritten() const __asm__("FUN_08ee0d2c");
    int length() const __asm__("FUN_08eee7d4");
    int write(int value) __asm__("FUN_08edf48c");
    int writeLong(int value) __asm__("FUN_08edf4ac");
    int writeFlag(bool value) __asm__("FUN_08ee3980");
    int writeBytes(const void *data, int size) __asm__("FUN_08eee81c");
    int writePosition(const CISPosGeo &position) __asm__("FUN_08eee90c");

    char *m_data;
    UInt32 m_size;
    char *m_next;
    int m_isValid;
};

class CISPosReader {
public:
    void open(char *data, UInt32 size) __asm__("FUN_08eee948");
    int isValid() const __asm__("FUN_08ee0d3c");
    int readValue(int size) __asm__("FUN_08eeea44");
    void readLong(int &value) __asm__("FUN_08edf52c");
    void readFlag(bool &value) __asm__("FUN_08ee39a0");
    void readPosition(CISPosGeo &position) __asm__("FUN_08eeeb44");
    int size() const __asm__("FUN_08ee0d4c");
    void read(int &value) __asm__("FUN_08edf50c");

    char *m_data;
    UInt32 m_size;
    char *m_next;
    int m_isValid;
    int m_16;
};

struct SPosVehicle {
    UInt16 m_time;
    char m_2[8];
    short m_speed;
    char m_12[4];
    short m_direction;
    char m_18[2];
    float m_way;
    float m_accuracy;
    char m_28[24];
    float m_carSpeed;
};

const CISPosGeo *getLastPosition() __asm__("FUN_08edf608");
const SPosVehicle *getVehicle() __asm__("FUN_08edf5e4");

class CISPosMatchValue {
public:
    enum { MaximumAmount = 10 };

    int getMatchValue() const __asm__("FUN_08ee3a94");
    void reset() __asm__("FUN_08ee3aa4");
    int add(int value) __asm__("FUN_08ee39ec");
    void decrease(int value) __asm__("FUN_08ee3adc");
    void reduce(int value) __asm__("FUN_08ee3b38");
    void inherit(const CISPosMatchValue *other) __asm__("FUN_08ee3b84");

    int get60() const { return m_60; }
    void set60(int value) { m_60 = value; }

    int m_amount;
    int m_index;
    int m_values[MaximumAmount];
    int m_mean;
    int m_maximum;
    int m_average;
    int m_60;
};

struct CISPosDistance {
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
    virtual int isLeft() __asm__("FUN_08eeb2bc");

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
    virtual int isAllowed() __asm__("FUN_08eebd00");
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
    void save(CISPosWriter &stream) const __asm__("FUN_08eecc5c");
    void load(CISPosReader &stream) __asm__("FUN_08eecd04");

    CISPosPosition m_center;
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
    void updateHeading() __asm__("FUN_08ee3de4");
    int updateWay() __asm__("FUN_08ee3e1c");
    int isBest() __asm__("FUN_08ee3e7c");
    int isAlone() __asm__("FUN_08ee3f44");
    void kill(const char *reason, int isForced) __asm__("FUN_08ee3fa0");
    void updatePosition() __asm__("FUN_08ee41c8");
    void inheritPossibilities(CISPosFalt *other) __asm__("FUN_08ee4278");
    void init(CISPosFalt *other) __asm__("FUN_08ee4420");
    int getFlags() __asm__("FUN_08ee4590");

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
    CISPosMatchValue m_match;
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

class CISPosPathList {
public:
    CISPosPathList();
    int contains(IPath *path) __asm__("FUN_08ee39c0");

    char m_0[28];
};

class CISPosFaltMan {
public:
    CISPosFaltMan();
    enum { MaximumAmount = 16 };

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
    void sortFalts(CISPosFalt **falts, int amount, int size, int (*compare)(CISPosFalt *const *left, CISPosFalt *const *right)) __asm__("FUN_08ee52f8");

    char getActive() const { return m_active; }
    CISPosFalt *best() const { return m_amount ? m_order[0] : 0; }

    char m_amount;
    char m_active;
    int m_state;
    UInt32 m_flags;
    int m_age;
    short m_maximumAmount;
    CISPosFalt m_items[MaximumAmount];
    CISPosFalt *m_order[MaximumAmount];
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
    CISPosPathList m_paths;
    int m_15fc;
    char m_marks;
    short m_1602;
    int m_tunnelWay;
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
    void update() __asm__("FUN_08eee710");
    void enter() __asm__("FUN_08eee220");
    void leave() __asm__("FUN_08eee304");

    char m_0[36];
};

struct SStartPosition {
    enum { Magic = 0x1fbc39 };

    int m_magic;
    CISPosGeo m_position;
    short m_direction;
    char m_kind;
};

struct SPosResult;
struct SPosSummary;

class CISPosBasket {
public:
    int hasStart() const __asm__("FUN_08ee2238");
    int readStart(SStartPosition *start) __asm__("FUN_08ee21c4");
    void clearStart() __asm__("FUN_08ee2190");
    void write(const SPosResult *result) __asm__("FUN_08ee215c");
    void write(const SPosSummary *summary) __asm__("FUN_08ee2178");

    short m_counter;
};

class CISPosDemo {
public:
    void setPosition(const CISPosGeo &position, int direction) __asm__("FUN_08ee7a70");
    int isActive() const { return m_isActive; }

    char m_0[576];
    int m_isActive;
};

struct SPosSatellites;

class CISPosCar {
public:
    void setPosition(const CISPosGeo &position, int direction) __asm__("FUN_08ef04f8");
    void setCalibration(int value) __asm__("FUN_08ee0604");
    int isDrivingLeft() __asm__("FUN_08ee0cd8");
    int isTurning() __asm__("FUN_08edf348");
    int isRestarting() __asm__("FUN_08edf35c");
    void setTunnelPosition(const CISPosGeo &position) __asm__("FUN_08ee3bdc");
    void setTunnelExit(const CISPosGeo &position, int isSafe, int heading) __asm__("FUN_08ef045c");
    void setFound(int isFound) __asm__("FUN_08edf3b4");
    const SPosSatellites *getSatellites() __asm__("FUN_08ee0cb0");
    int getSatelliteState() __asm__("FUN_08ee0cc4");
    void setOffRoad(int isOffRoad) __asm__("FUN_08edf444");
    int getFixState() const { return m_fixState; }
    UInt32 getWay() const { return m_way; }

    char m_0[5708];
    UInt32 m_way;
    char m_5712[64];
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
    char m_44[16];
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

    char m_0[12];
    int m_isOldStorage;
    CISPosKernel m_kernel;
    CISPosFaltMan m_falts;
    CISPosFlash m_flash;
    CISPosHistory m_history;
    CISPosBasket m_basket;
    CISPosDemo m_demo;
    char m_1bb4[124];
    CISPosCar m_car;
};

CISPosMainObj *getPosition() __asm__("FUN_08ee8698");
CISPosKernel *getKernel() __asm__("FUN_08ee8788");

#endif
