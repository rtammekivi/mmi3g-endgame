/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN14CGRouteOptionsC1Ej=0x0833d394 _ZTV14CGRouteOptions=0x0948bdb8 */
#include "CGRouteOptions.h"

void CGRouteOptions::setCriterion(ERouteCriterion criterion)
{
    switch (criterion) {
    case RC_Fast:
        m_isFast = 1;
        m_isShort = 0;
        m_isScenic = 0;
        m_isDynamic = 0;
        m_isWaypoint = 0;
        m_isOptimal = 0;
        break;
    case RC_Short:
        m_isFast = 0;
        m_isShort = 1;
        m_isScenic = 0;
        m_isDynamic = 0;
        m_isWaypoint = 0;
        m_isOptimal = 0;
        break;
    case RC_DynamicFast:
        m_isFast = 1;
        m_isShort = 0;
        m_isScenic = 0;
        m_isDynamic = 1;
        m_isWaypoint = 0;
        m_isOptimal = 0;
        break;
    case RC_DynamicShort:
        m_isFast = 0;
        m_isShort = 1;
        m_isScenic = 0;
        m_isDynamic = 1;
        m_isWaypoint = 0;
        m_isOptimal = 0;
        break;
    case RC_Scenic:
        m_isFast = 0;
        m_isShort = 0;
        m_isScenic = 1;
        m_isDynamic = 0;
        m_isWaypoint = 0;
        m_isOptimal = 0;
        break;
    case RC_DynamicScenic:
        m_isFast = 0;
        m_isShort = 0;
        m_isScenic = 1;
        m_isDynamic = 1;
        m_isWaypoint = 0;
        m_isOptimal = 0;
        break;
    case RC_Waypoint:
        m_isFast = 0;
        m_isShort = 0;
        m_isScenic = 0;
        m_isDynamic = 0;
        m_isWaypoint = 1;
        m_isOptimal = 0;
        break;
    case RC_Optimal:
        m_isFast = 0;
        m_isShort = 0;
        m_isScenic = 0;
        m_isDynamic = 0;
        m_isWaypoint = 0;
        m_isExtended = 1;
        m_isOptimal = 1;
        break;
    case RC_DynamicOptimal:
        m_isFast = 0;
        m_isShort = 0;
        m_isScenic = 0;
        m_isDynamic = 1;
        m_isWaypoint = 0;
        m_isExtended = 1;
        m_isOptimal = 1;
        break;
    default:
        break;
    }
}

CGRouteOptions::CGRouteOptions(unsigned excluded)
{
    m_extendedFlags = 0;
    m_flags = 1;
    if (excluded & 1)
        setExcludeMotorway(1);
    if ((excluded >> 1) & 1)
        setExcludeFerry(1);
    if ((excluded >> 2) & 1)
        setExcludeToll(1);
    if ((excluded >> 3) & 1)
        setExcludeTunnel(1);
    if ((excluded >> 4) & 1)
        setExcludeLongRoadTrain(1);
    if ((excluded >> 5) & 1)
        setExcludeSlope(1);
    if ((excluded >> 6) & 1)
        setExcludeVignette(1);
    if ((excluded >> 7) & 1)
        setExcludeCarTrain(1);
}

void CGRouteOptions::setAvoidToll(int isSet)
{
    if (isSet)
        m_avoidToll = 1;
    else
        m_avoidToll = 0;
}

void CGRouteOptions::setPreferVignette(int isSet)
{
    m_isExtended = 1;
    if (isSet)
        m_preferVignette = 1;
    else
        m_preferVignette = 0;
}

ERouteCriterion CGRouteOptions::criterion() const
{
    ERouteCriterion criterion = RC_None;
    if (m_isDynamic) {
        if (m_isFast)
            criterion = RC_DynamicFast;
        if (m_isShort)
            criterion = RC_DynamicShort;
        if (m_isScenic)
            criterion = RC_DynamicScenic;
        if (m_isOptimal)
            criterion = RC_DynamicOptimal;
    } else {
        if (m_isFast)
            criterion = RC_Fast;
        if (m_isShort)
            criterion = RC_Short;
        if (m_isScenic)
            criterion = RC_Scenic;
        if (m_isWaypoint)
            criterion = RC_Waypoint;
        if (m_isOptimal)
            criterion = RC_Optimal;
    }
    return criterion;
}
