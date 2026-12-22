/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CHBBinaryDataC1EP15CHBBinaryBufferi=0x0832c6f0 _ZN12CHBSqlResultC1Ei=0x08323508 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CHBSqlJobEventC2EiiRK12CHBSqlResultRK9CHBString=0x08320ed4 _ZN9CHBSqlJobC2EiiP14CHBSqlDatabase=0x08321cc0 strlen=0x0804cc08 _ZN16CHBSqlStringListC1ERKS_=0x0806c508 _ZN16CHBSqlStringListD1Ev=0x0804d4b0 _ZN16CHBSqlStringListD2Ev=0x0804d4b0 _ZN15CHBSqlStatementC1EP14CHBSqlDatabase=0x083239c8 _ZN15CHBSqlStatementD1Ev=0x08323a54 _ZN10CHBSqlTextD1Ev=0x0832ca78 _ZN15CHBSqlValueListD1Ev=0x083288a0 _ZN11CHBSqlValueD1Ev=0x08305d40 _ZN11CHBSqlValueC1ERK15CHBSqlValueList=0x08328f10 _ZN17CHBSqlTransactionC1EP14CHBSqlDatabase=0x08321df4 _ZN17CHBSqlTransactionD1Ev=0x08321e48 _ZN15CHBSqlRecordsetC1Ev=0x083238b8 _ZN15CHBSqlRecordsetD1Ev=0x08323884 _ZN25CHBSqlSerializedRecordsetC1Ev=0x08322004 _ZN25CHBSqlSerializedRecordsetD1Ev=0x08322154 _ZN12CHBSqlSchemaC1Ev=0x08324248 _ZN12CHBSqlSchemaD1Ev=0x0831942c _ZN17CHBSqlCommandListC1ERKS_=0x08309d88 _ZN13CHBSqlIntListC1Ei=0x080728b0 __movstrSI12_i4=0x0804d180 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV25CHBSqlSerializedRecordset=0x09488a10 _ZN25CHBSqlSerializedRecordsetC1ERKS_=0x08322710 _ZN25CHBSqlSerializedRecordsetC1ER15CHBSqlRecordsetii=0x083233bc _ZNK25CHBSqlSerializedRecordset9valueTypeEi=0x08322302 _ZNK25CHBSqlSerializedRecordset6isNullEi=0x08322322 _ZNK25CHBSqlSerializedRecordset7toInt64Ei=0x08322418 _ZNK25CHBSqlSerializedRecordset8toStringEi=0x08322494 _ZNK25CHBSqlSerializedRecordset10columnNameEi=0x08322a80 _ZN25CHBSqlSerializedRecordset4nextEv=0x083228d4 _ZN10CHBSqlCellC1Ej=0x08322624 _ZN10CHBSqlCellD1Ev=0x08321fb8 memcpy=0x08049910 memset=0x0804b7cc _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN12CHBBinaryPtrD1Ev=0x083221e0 _ZN12CHBBinaryPtrC1EP15CHBBinaryBuffer=0x0832253c _ZN12CHBBinaryRefC1EP15CHBBinaryBuffer=0x08322db8 _ZN12CHBBinaryRefD1Ev=0x08322df4 _ZN13CHBBinaryDataC1Ev=0x0832c774 _ZN13CHBBinaryDataC1ERKS_=0x0832c758 _ZN13CHBBinaryDataD1Ev=0x0832ca78 _ZN7CHBListIiEC1Ei=0x08322794 _ZN7CHBListIiEC1ERKS0_=0x083226c4 _ZN7CHBListIiE6appendERKi=0x08323008 _ZN7CHBListIiE6resizeEiRKi=0x08322d28 _ZN7CHBListI9CHBStringEC1Ei=0x0806c468 _ZN7CHBListI9CHBStringEC1ERKS1_=0x0806c508 _ZNK7CHBListI9CHBStringEixEi=0x0806c590 _ZN7CHBListI9CHBStringE6appendERKS0_=0x08064d54 _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN7CHBListIjEC1Ei=0x08069378 _ZN7CHBListIjEC1ERKS0_=0x080bbb08 _ZN7CHBListIjEixEi=0x0806baf8 _ZN7CHBListIjE6appendERKj=0x0806bec8 _ZN7CHBListIjE6resizeEiRKj=0x0814b1e0 _ZN14CHBSqlJobQueryC1EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318be4 _ZN14CHBSqlJobQueryC2EiiP14CHBSqlDatabaseRK9CHBStringRK16CHBSqlStringListRK14CHBSqlRowRange=0x08318c38 _ZTV14CHBSqlJobQuery=0x09487b74 __sdivsi3_i4=0x08048e3c __udivsi3_i4=0x0804a33c __udivdi3_i4=0x0804c428 memmove=0x0804929c _ZN18CGSignPostRoadIconC1Ev=0x08336b2c _ZN18CGSignPostRoadIconD1Ev=0x08336b4c _ZN17CGSignPostElementC1ERKS_=0x08336968 _ZTV17CGSignPostElement=0x0948a870 atexit=0x0804bfac __tcf_0=0x08336b8c _ZGVZNK14CGSignPostItem11elementTextEiE4none=0x09cd8d74 _ZZNK14CGSignPostItem11elementTextEiE4none=0x09cd8d7c */
#include "CGSignPostItem.h"
#include "CHBTrace.h"

extern const CHBTraceInfo traceInfo __asm__("d_09cd8d68");
extern const char dumpFormat[] __asm__("s_0948aaa0");
extern const char turnTo[] __asm__("s_0948aac8");
extern const char from[] __asm__("s_0948aad0");
extern const char signPostTypeFormat[] __asm__("s_0948aad8");
extern const char itemTypeFormat[] __asm__("s_0948aaf8");
extern const char streetNameFormat[] __asm__("s_0948ab18");
extern const char roadTypeFormat[] __asm__("s_0948ab38");
extern const char yes[] __asm__("s_0948ab58");
extern const char no[] __asm__("s_0948ab5c");
extern const char hasRoadIconFormat[] __asm__("s_0948ab60");
extern const char prefixFormat[] __asm__("s_0948ab80");
extern const char postfixFormat[] __asm__("s_0948aba0");
extern const char compassFormat[] __asm__("s_0948abc0");
extern const char streetNumberFormat[] __asm__("s_0948abe0");
extern const char normalInfoFormat[] __asm__("s_0948ac00");
extern const char exitNumberFormat[] __asm__("s_0948ac20");

const char *roadTypeName(ESignPostRoadType type) __asm__("FUN_08336a70");
const char *itemTypeName(ESignPostItemType type) __asm__("FUN_08336ba8");

CGSignPostElement::CGSignPostElement(const CGSignPostElement &element)
    : m_type(element.m_type), m_text(element.m_text)
{
}

int CGSignPostItem::hasElement(int type) const
{
    int found = 0;
    int count = m_elements.m_count;
    for (int i = 0; i < count; i++) {
        if (type == m_elements[i].type()) {
            found = 1;
            break;
        }
    }
    return found;
}

const CHBString &CGSignPostItem::elementText(int type) const
{
    static CHBString none;
    int index = -1;
    int count = m_elements.m_count;
    for (int i = 0; i < count; i++) {
        if (type == m_elements[i].type()) {
            index = i;
            break;
        }
    }
    if (index != -1)
        return m_elements[index].text();
    return none;
}

int CGSignPostItem::getRoadIcon(CGSignPostRoadIcon &icon) const
{
    int isFound = 0;
    icon.m_streetNumber.truncate(0);
    icon.m_compass.truncate(0);
    icon.m_postfix.truncate(0);
    icon.m_prefix.truncate(0);
    icon.m_state.truncate(0);
    int count = m_elements.m_count;
    for (int i = 0; i < count; i++) {
        switch (m_elements[i].type()) {
        case SPET_STREETNUMBER:
            icon.m_streetNumber = m_elements[i].text();
            break;
        case SPET_COMPASS:
            icon.m_compass = m_elements[i].text();
            break;
        case SPET_POSTFIX:
            icon.m_postfix = m_elements[i].text();
            break;
        case SPET_ROADICON:
            icon.m_prefix = m_elements[i].text();
            isFound = !icon.m_prefix.isEmpty() ? 1 : 0;
            break;
        case SPET_STATE:
            icon.m_state = m_elements[i].text();
            break;
        case SPET_SUFFIX:
            icon.m_suffix = m_elements[i].text();
            break;
        }
    }
    return isFound;
}

CGSignPostRoadIcon CGSignPostItem::roadIcon() const
{
    CGSignPostRoadIcon icon;
    getRoadIcon(icon);
    return icon;
}

int CGSignPostItem::hasRoadIcon() const
{
    int found = 0;
    int count = m_elements.m_count;
    for (int i = 0; i < count; i++) {
        if (m_elements[i].type() == SPET_ROADICON) {
            found = 1;
            break;
        }
    }
    return found;
}

int CGSignPostItem::isTurnTo() const
{
    int isTurn = 1;
    int count = m_elements.m_count;
    for (int i = 0; i < count; i++) {
        if (m_elements[i].type() == SPET_TURNTO) {
            isTurn = 1;
            break;
        }
        if (m_elements[i].type() == SPET_FROM) {
            isTurn = 0;
            break;
        }
    }
    return isTurn;
}

ESignPostRoadType CGSignPostItem::roadType() const
{
    ESignPostRoadType road = RT_Undefined;
    int count = m_elements.m_count;
    for (int i = 0; i < count; i++) {
        switch (m_elements[i].type()) {
        case SPET_MOTORWAY:
            road = RT_None;
            break;
        case SPET_MOTORWAYEXIT:
            road = RT_Motorway;
            break;
        case SPET_NATIONALROAD:
            road = RT_MotorwayExit;
            break;
        case SPET_NATIONALROADEXIT:
            road = RT_NationalRoad;
            break;
        case SPET_EUROPEANROAD:
            road = RT_NationalRoadExit;
            break;
        case SPET_EUROPEANROADEXIT:
            road = RT_EuropeanRoad;
            break;
        case SPET_REGIONALROAD:
            road = RT_EuropeanRoadExit;
            break;
        case SPET_INTERSTATE:
            road = RT_StateRoute;
            break;
        case SPET_INTERSTATEEXIT:
            road = RT_InterState;
            break;
        case SPET_ROADTYPE:
            road = RT_None;
            break;
        case SPET_LOCALROAD:
            road = RT_RegionalRoad;
            break;
        case SPET_STATEROUTE:
            road = RT_LocalRoad;
            break;
        case SPET_FREEWAYEXIT:
            road = RT_FreewayExit;
            break;
        case SPET_FREEWAYINTERSECTION:
            road = RT_FreewayIntersection;
            break;
        default:
            continue;
        }
        break;
    }
    return road;
}

void CGSignPostItem::dump() const
{
    CHBTrace trace(&traceInfo);
    trace.info(dumpFormat, elementCount());
    trace.info(signPostTypeFormat, isTurnTo() ? turnTo : from);
    trace.info(itemTypeFormat, itemTypeName(itemType()));
    if (roadType()) {
        trace.info(streetNameFormat, streetName().c_str());
        trace.info(roadTypeFormat, roadTypeName(roadType()));
        trace.info(hasRoadIconFormat, hasRoadIcon() ? yes : no);
        if (hasRoadIcon()) {
            CGSignPostRoadIcon icon = roadIcon();
            trace.info(prefixFormat, icon.m_prefix.c_str());
            trace.info(postfixFormat, icon.m_postfix.c_str());
            trace.info(compassFormat, icon.m_compass.c_str());
            trace.info(streetNumberFormat, icon.m_streetNumber.c_str());
        }
    }
    CHBString text;
    text = normalInfo();
    if (!text.isEmpty())
        trace.info(normalInfoFormat, text.c_str());
    text = exitNumber();
    if (!text.isEmpty())
        trace.info(exitNumberFormat, text.c_str());
}
