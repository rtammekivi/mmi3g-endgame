#ifndef GRA_IZ_H
#define GRA_IZ_H

#ifdef __cplusplus
#include "rgTrace.h"
#endif

typedef struct SGraOrder {
    int m_way;
    int m_size;
    unsigned short m_request;
    char m_kind;
} SGraOrder;

typedef struct SGraWay {
    int m_id;
    int m_4[3];
    int m_access;
    int m_class;
    char m_24[30];
    char m_isReverse;
} SGraWay;

typedef struct SGraPosition {
    int m_request;
    int m_distance;
    int m_y;
    int m_x;
} SGraPosition;

typedef struct SGraManeuver {
    int m_0;
    int m_distance;
    int m_8;
    int m_startWay;
    int m_endWay;
    int m_20[3];
    int m_type;
} SGraManeuver;

typedef struct SGraManeuvers {
    int m_0[18];
    int m_details[14];
    SGraManeuver m_maneuvers[5];
    int m_308;
} SGraManeuvers;

typedef struct SGraSettings {
    int m_start;
    int m_startLength;
    int m_end;
    int m_endLength;
    int m_amount;
    int m_armLength;
    int m_24;
    int m_28;
    int m_32;
    int m_36;
    int m_distance;
    int m_armAmount;
} SGraSettings;

typedef struct SGraPlot {
    char m_endPart;
    char m_startPart;
    int m_4;
    int m_level;
    int m_startWay;
    int m_endWay;
    int m_targetWay;
    char m_isRoundabout;
    short m_diameter;
    int m_exitWay;
    int m_entryWay;
} SGraPlot;

typedef struct SGraLine {
    int m_way;
    int m_startX;
    int m_startY;
    int m_endX;
    int m_endY;
    short m_flags;
    unsigned char m_nextStart;
    unsigned char m_nextEnd;
    char m_part;
    char m_isTarget;
} SGraLine;

typedef struct SGraWayPoint {
    int m_x;
    int m_y;
    int m_z;
} SGraWayPoint;

typedef struct SGraWayInfo {
    SGraWayPoint m_start;
    int m_way;
    SGraWayPoint m_end;
    int m_28;
    int m_class;
    int m_36[5];
    int m_length;
    int m_60;
    short m_level;
    char m_direction;
} SGraWayInfo;

typedef struct SGraWayLinks {
    char m_0[68];
    short m_amount;
    SGraWay m_ways[12];
} SGraWayLinks;

typedef struct SGraRoute {
    int m_data[222];
} SGraRoute;

typedef struct SGraVector {
    int m_x;
    int m_y;
    int m_length;
} SGraVector;

typedef struct SGraPoint {
    int m_x;
    int m_y;
} SGraPoint;

typedef struct SGraReply SGraReply;

enum { DISTANCE_ORDER = 120, ZOOM_ORDER, SPLIT_ZOOM_ORDER, CANCEL_ORDER };
enum { WAY_MASK = ~0x8001, DIRECTION_MASK = 1, KIND_MASK = 63, WAY_AMOUNT = 200, LINE_AMOUNT = 50 };
enum { MAXIMUM_VECTORS = 200, UNKNOWN_MANEUVER = 32, UNKNOWN_LENGTH = -128 };
enum { ALL_WAYS = 1, REPLACED = 8, NO_CLASS = 0x1c00000, ACCESS_MASK = 0x18 };

#ifdef __cplusplus
extern STraceChannel graWarning __asm__("d_09d669f8");
#endif
extern SGraReply graReply __asm__("d_09da344c");
extern SGraPoint graPoint __asm__("d_09da0cfc");
extern char graPicture[] __asm__("d_09da0d07");
extern char graState[] __asm__("d_09da3424");
extern unsigned char *pictureEnd __asm__("d_09da3c1c");
extern unsigned char *pictureNext __asm__("d_09da3c20");
extern int routeAmount __asm__("d_09da3c2c");
extern int sideAmount __asm__("d_09da3c30");
extern int wayAmount __asm__("d_09da3c34");
extern unsigned char *pictureStart __asm__("d_09da3c24");
extern SGraSettings graSettings __asm__("d_09da3c38");
extern SGraLine graLines[] __asm__("d_09da3c68");
extern int vectorAmount __asm__("d_09da3c28");

extern char *lineDirections __asm__("d_09a605e8");
extern char *lineLengths __asm__("d_09a605ec");
extern char *lineFlags __asm__("d_09a605f0");
extern int *lineWays __asm__("d_09a605f4");
extern short *nextEnds __asm__("d_09a605f8");
extern short *nextStarts __asm__("d_09a605fc");
extern short *lineAngles __asm__("d_09a60600");
extern char *wayFlags __asm__("d_09a60604");
extern char *sideFlags __asm__("d_09a60608");
extern int *routeLengths __asm__("d_09a6060c");
extern char *wayDirections __asm__("d_09a60610");
extern int *ways __asm__("d_09a60614");
extern int *routeWays __asm__("d_09a60618");
extern char *sideDirections __asm__("d_09a6061c");
extern int *sideWays __asm__("d_09a60620");

#ifdef __cplusplus
extern "C"
#endif
void *memset(void *data, int value, unsigned int size);
void debugPrint(const char *format, ...) __asm__("FUN_08e830f0");
void navAssertFailed(int level, const char *file, int line) __asm__("FUN_08e8ba78");
int graSleep(unsigned short ticks) __asm__("FUN_08e880d8");
int convertCoordinates(int from, int x, int y, int to, int *longitude, int *latitude) __asm__("FUN_08e81000");
int firstWay(SGraRoute *route) __asm__("FUN_08ecd214");
int nextWay(SGraRoute *route) __asm__("FUN_08ecd2a8");
int previousWay(SGraRoute *route) __asm__("FUN_08ecd33c");
void openRoute(SGraRoute *route) __asm__("FUN_08ecdb84");
int isInvalidRoute(SGraRoute *route) __asm__("FUN_08ecce40");
int readWayLinks(int way, int direction, SGraWayLinks *links) __asm__("FUN_082700f0");
int readWay(int way, int direction, SGraWayInfo *info) __asm__("FUN_082731a4");
int readWayLength(int way, int direction, SGraWayInfo *info) __asm__("FUN_082731d4");
int wayDistance(const SGraWayPoint *from, const SGraWayPoint *to) __asm__("FUN_0827c6ac");
void initDetails(void *details) __asm__("FUN_082083f4");
int readBasket(int basket, void *data, unsigned int size) __asm__("FUN_08e82bdc");
int findManeuver(unsigned short request, const SGraManeuvers *maneuvers) __asm__("FUN_08f2dabc");
void readPosition(const SGraPoint *point, int *way, int *distance) __asm__("FUN_08f31c18");
int gra_send_position(const SGraPosition *position, int error) __asm__("FUN_08f32690");
SGraOrder *readOrder(SGraReply *reply, unsigned int *size, short *device) __asm__("FUN_08f32260");
void cancelPicture(SGraReply *reply) __asm__("FUN_08f2d9e4");
void *allocateGra(unsigned int size) __asm__("FUN_08f2da88");
void freeGra(void *data) __asm__("FUN_08f2da9c");
void initGraMemory() __asm__("FUN_08f2db20");
void initGraState() __asm__("FUN_08f31b14");
void startIntersectionZoom() __asm__("FUN_08f2d8d0");
int runIntersectionZoom() __asm__("FUN_08f2d9bc");
int initDatabase() __asm__("FUN_08ec0e4c");
int openDatabase() __asm__("FUN_08ec0e3c");
void closeDatabase() __asm__("FUN_0827ceb0");
int registerXacInterface() __asm__("FUN_0827ce48");
int gra_DbmInit() __asm__("FUN_093a4590");
void gra_DbmExit() __asm__("FUN_093a45cc");
int gra_DbmIsAvailable() __asm__("FUN_093a4604");
const char *graVersion() __asm__("FUN_093a1ba4");
const char *graDate() __asm__("FUN_093a1bb8");

int gra_handle_order() __asm__("FUN_093a1bcc");
void gra_iz_task() __asm__("FUN_093a1c78");
int allocateVectors() __asm__("FUN_093a1e40");
int squareRoot(unsigned int value) __asm__("FUN_093a29d4");
int isPassable(const SGraWay *way, int origin) __asm__("FUN_093a2a08");
int addVector(int way, int direction, int length, unsigned int flags) __asm__("FUN_093a2a68");
int collectRoute(const SGraManeuvers *maneuvers, int index, const SGraSettings *settings, SGraRoute *route, SGraPlot *plot)
    __asm__("FUN_093a1f90");
int findRoundabout(SGraPlot *plot, int way, int direction) __asm__("FUN_093a23bc");
int collectWays(SGraPlot *plot, const SGraSettings *settings) __asm__("FUN_093a277c");
int extendWay(int way, int amount, int direction, int length, char flags) __asm__("FUN_093a2b8c");
int addTargetWays(SGraPlot *plot, int length) __asm__("FUN_093a2e18");
int addSideWays(SGraPlot *plot, const SGraSettings *settings) __asm__("FUN_093a2f50");
int gra_plot_iz(const SGraManeuvers *maneuvers, int index, const SGraSettings *settings, SGraLine *lines, int *amount)
    __asm__("FUN_093a34e0");
void writeByte(int value) __asm__("FUN_093a3e2c");
void writeShort(unsigned int value) __asm__("FUN_093a3e70");
void writeInt(unsigned int value) __asm__("FUN_093a3ec0");
void gra_handle_distance_to_maneuver_id(const SGraOrder *order, const SGraPoint *point) __asm__("FUN_093a3f24");
void gra_handle_intersection_description(const SGraOrder *order, char *picture, int size) __asm__("FUN_093a4058");

#endif
