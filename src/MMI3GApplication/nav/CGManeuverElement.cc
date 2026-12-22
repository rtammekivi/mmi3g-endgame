/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN17CGManeuverElementC1E18EManeuverEventTypehh=0x0833f9b8 _ZN17CGManeuverElementC1ERKS_=0x0833f9d2 */
#include "CHBString.h"

extern const char elementFormat[] __asm__("s_0948c488");
extern const char noSymbol[] __asm__("s_0948c198");
extern const char noInfo[] __asm__("s_0948c168");
extern const char directionToDestination[] __asm__("s_0948c178");
extern const char arrived[] __asm__("s_0948c158");
extern const char nearDestination[] __asm__("s_0948c1c8");
extern const char arrivedDestinationOffmap[] __asm__("s_0948c1a8");
extern const char offRoad[] __asm__("s_0948c1e0");
extern const char offMap[] __asm__("s_0948c1f0");
extern const char noRoute[] __asm__("s_0948c148");
extern const char calcRoute[] __asm__("s_0948c220");
extern const char recalcRoute[] __asm__("s_0948c20c");
extern const char followStreet[] __asm__("s_0948c234");
extern const char changeLane[] __asm__("s_0948c248");
extern const char turn[] __asm__("s_0948c200");
extern const char turnOnMainroad[] __asm__("s_0948c270");
extern const char exitRight[] __asm__("s_0948c25c");
extern const char exitLeft[] __asm__("s_0948c288");
extern const char serviceRoadRight[] __asm__("s_0948c298");
extern const char serviceRoadLeft[] __asm__("s_0948c130");
extern const char fork2[] __asm__("s_0948c478");
extern const char fork3[] __asm__("s_0948c2ec");
extern const char roundaboutTrsRight[] __asm__("s_0948c2fc");
extern const char roundaboutTrsLeft[] __asm__("s_0948c2d0");
extern const char squareTrsRight[] __asm__("s_0948c330");
extern const char squareTrsLeft[] __asm__("s_0948c318");
extern const char uturn[] __asm__("s_0948c348");
extern const char exitRoundaboutTrsRight[] __asm__("s_0948c358");
extern const char exitRoundaboutTrsLeft[] __asm__("s_0948c2b0");
extern const char prepareTurn[] __asm__("s_0948c3ac");
extern const char prepareRoundabout[] __asm__("s_0948c390");
extern const char prepareSquare[] __asm__("s_0948c3c0");
extern const char prepareUTurn[] __asm__("s_0948c3d8");
extern const char exitRightRampUp[] __asm__("s_0948c378");
extern const char exitRightRampDown[] __asm__("s_0948c414");
extern const char reservedForFutureExtensionsBegin[] __asm__("s_0948c3ec");
extern const char reservedForSidestreetsBegin[] __asm__("s_0948c430");
extern const char reservedForSidestreetsEnd[] __asm__("s_0948c454");

enum EManeuverEventType {
    RG_MET_NoSymbol = 0,
    RG_MET_NoInfo = 1,
    RG_MET_DirectionToDestination = 2,
    RG_MET_Arrived = 3,
    RG_MET_NearDestination = 4,
    RG_MET_ArrivedDestinationOffmap = 5,
    RG_MET_OffRoad = 6,
    RG_MET_OffMap = 7,
    RG_MET_NoRoute = 8,
    RG_MET_CalcRoute = 9,
    RG_MET_RecalcRoute = 10,
    RG_MET_FollowStreet = 11,
    RG_MET_ChangeLane = 12,
    RG_MET_Turn = 13,
    RG_MET_TurnOnMainroad = 14,
    RG_MET_ExitRight = 15,
    RG_MET_ExitLeft = 16,
    RG_MET_ServiceRoadRight = 17,
    RG_MET_ServiceRoadLeft = 18,
    RG_MET_Fork_2 = 19,
    RG_MET_Fork_3 = 20,
    RG_MET_RoundaboutTrsRight = 21,
    RG_MET_RoundaboutTrsLeft = 22,
    RG_MET_SquareTrsRight = 23,
    RG_MET_SquareTrsLeft = 24,
    RG_MET_Uturn = 25,
    RG_MET_ExitRoundaboutTrsRight = 26,
    RG_MET_ExitRoundaboutTrsLeft = 27,
    RG_MET_PrepareTurn = 28,
    RG_MET_PrepareRoundabout = 29,
    RG_MET_PrepareSquare = 30,
    RG_MET_PrepareUTurn = 31,
    RG_MET_ExitRightRampUp = 32,
    RG_MET_ExitRightRampDown = 33,
    RG_MET_ReservedForFutureExtensionsBegin = 34,
    RG_MET_ReservedForSidestreetsBegin = 128,
    RG_MET_ReservedForSidestreetsEnd = 255
};

class CGManeuverElement {
public:
    CGManeuverElement(EManeuverEventType type, unsigned char direction, unsigned char angle);
    CGManeuverElement(const CGManeuverElement &element);
    const char *typeName(EManeuverEventType type) const __asm__("FUN_0833f7b0");
    CHBString toString() const __asm__("FUN_0833fa30");

private:
    EManeuverEventType m_type;
    unsigned char m_direction;
    unsigned char m_angle;
};

const char *CGManeuverElement::typeName(EManeuverEventType type) const
{
    const char *name;
    switch (type) {
    case RG_MET_NoSymbol:
        name = noSymbol;
        break;
    case RG_MET_NoInfo:
        name = noInfo;
        break;
    case RG_MET_DirectionToDestination:
        name = directionToDestination;
        break;
    case RG_MET_Arrived:
        name = arrived;
        break;
    case RG_MET_NearDestination:
        name = nearDestination;
        break;
    case RG_MET_ArrivedDestinationOffmap:
        name = arrivedDestinationOffmap;
        break;
    case RG_MET_OffRoad:
        name = offRoad;
        break;
    case RG_MET_OffMap:
        name = offMap;
        break;
    case RG_MET_NoRoute:
        name = noRoute;
        break;
    case RG_MET_CalcRoute:
        name = calcRoute;
        break;
    case RG_MET_RecalcRoute:
        name = recalcRoute;
        break;
    case RG_MET_FollowStreet:
        name = followStreet;
        break;
    case RG_MET_ChangeLane:
        name = changeLane;
        break;
    case RG_MET_Turn:
        name = turn;
        break;
    case RG_MET_TurnOnMainroad:
        name = turnOnMainroad;
        break;
    case RG_MET_ExitRight:
        name = exitRight;
        break;
    case RG_MET_ExitLeft:
        name = exitLeft;
        break;
    case RG_MET_ServiceRoadRight:
        name = serviceRoadRight;
        break;
    case RG_MET_ServiceRoadLeft:
        name = serviceRoadLeft;
        break;
    case RG_MET_Fork_2:
        name = fork2;
        break;
    case RG_MET_Fork_3:
        name = fork3;
        break;
    case RG_MET_RoundaboutTrsRight:
        name = roundaboutTrsRight;
        break;
    case RG_MET_RoundaboutTrsLeft:
        name = roundaboutTrsLeft;
        break;
    case RG_MET_SquareTrsRight:
        name = squareTrsRight;
        break;
    case RG_MET_SquareTrsLeft:
        name = squareTrsLeft;
        break;
    case RG_MET_Uturn:
        name = uturn;
        break;
    case RG_MET_ExitRoundaboutTrsRight:
        name = exitRoundaboutTrsRight;
        break;
    case RG_MET_ExitRoundaboutTrsLeft:
        name = exitRoundaboutTrsLeft;
        break;
    case RG_MET_PrepareTurn:
        name = prepareTurn;
        break;
    case RG_MET_PrepareRoundabout:
        name = prepareRoundabout;
        break;
    case RG_MET_PrepareSquare:
        name = prepareSquare;
        break;
    case RG_MET_PrepareUTurn:
        name = prepareUTurn;
        break;
    case RG_MET_ExitRightRampUp:
        name = exitRightRampUp;
        break;
    case RG_MET_ExitRightRampDown:
        name = exitRightRampDown;
        break;
    case RG_MET_ReservedForFutureExtensionsBegin:
        name = reservedForFutureExtensionsBegin;
        break;
    case RG_MET_ReservedForSidestreetsBegin:
        name = reservedForSidestreetsBegin;
        break;
    case RG_MET_ReservedForSidestreetsEnd:
        name = reservedForSidestreetsEnd;
        break;
    default:
        name = noSymbol;
        break;
    }
    return name;
}

CGManeuverElement::CGManeuverElement(EManeuverEventType type, unsigned char direction, unsigned char angle)
    : m_type(type), m_direction(direction), m_angle(angle)
{
}

CGManeuverElement::CGManeuverElement(const CGManeuverElement &element)
    : m_type(element.m_type), m_direction(element.m_direction), m_angle(element.m_angle)
{
}

CHBString CGManeuverElement::toString() const
{
    CHBString text;
    text.format(elementFormat, typeName(m_type), m_angle, m_direction);
    return text;
}
