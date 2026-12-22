/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN13CNaviPositionC1Ev=0x08340410 _ZN13CNaviPositionC1ERKiS1_=0x080c0750 _ZN13CNaviPositionC1ERKS_=0x08340424 _ZN13CNaviPositionD1Ev=0x0834043a _ZN16CLocationElementC1Ev=0x08340884 _ZN16CLocationElementD1Ev=0x08340920 _ZN19CLocationDescriptorC1Ev=0x08343ed8 _ZN19CLocationDescriptorC1ERKS_=0x08343194 _ZN19CLocationDescriptorD1Ev=0x080ff20c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CStreetInfoList.h"

extern const char textReserved[] __asm__("s_0948c524");
extern const char textStreetName[] __asm__("s_0948c530");
extern const char textExitNumber[] __asm__("s_0948c518");
extern const char textNormalInfo[] __asm__("s_0948c53c");
extern const char textStreetNo[] __asm__("s_0948c548");
extern const char textStreetDir[] __asm__("s_0948c50c");
extern const char textStreetPost[] __asm__("s_0948c55c");
extern const char textStreetPre[] __asm__("s_0948c568");
extern const char textCountry[] __asm__("s_0948c554");
extern const char textState[] __asm__("s_0948c594");
extern const char textUnknownStreet[] __asm__("s_0948c574");
extern const char textNoStreetname[] __asm__("s_0948c584");
extern const char textMotorway[] __asm__("s_0948c500");
extern const char textMotorwayExit[] __asm__("s_0948c5bc");
extern const char textNationalRoad[] __asm__("s_0948c5cc");
extern const char textNationalRoadExit[] __asm__("s_0948c5a8");
extern const char textEURoad[] __asm__("s_0948c5e8");
extern const char textEURoadExit[] __asm__("s_0948c5dc");
extern const char textRegionalroad[] __asm__("s_0948c5f0");
extern const char textLocalRoad[] __asm__("s_0948c59c");
extern const char textFreeway[] __asm__("s_0948c60c");
extern const char textFreewayExit[] __asm__("s_0948c614");
extern const char textStateRoute[] __asm__("s_0948c600");
extern const char textInterstate[] __asm__("s_0948c62c");
extern const char textTurnTo[] __asm__("s_0948c624");
extern const char textFromInfo[] __asm__("s_0948c638");
extern const char textUnknownType[] __asm__("s_0948c644");
extern const char formatStreetInfo[] __asm__("s_0948c654");
extern const char textSpace[] __asm__("d_0948c664");
extern const char formatMessageId[] __asm__("s_0948c668");
extern const char textSeparator[] __asm__("s_0948c670");

const char *CStreetInfo::typeName(int type) const
{
    switch (type) {
    case Reserved:
        return textReserved;
    case StreetName:
        return textStreetName;
    case ExitNumber:
        return textExitNumber;
    case NormalInfo:
        return textNormalInfo;
    case StreetNo:
        return textStreetNo;
    case StreetDir:
        return textStreetDir;
    case StreetPost:
        return textStreetPost;
    case StreetPre:
        return textStreetPre;
    case Country:
        return textCountry;
    case State:
        return textState;
    case UnknownStreet:
        return textUnknownStreet;
    case NoStreetname:
        return textNoStreetname;
    case Motorway:
        return textMotorway;
    case MotorwayExit:
        return textMotorwayExit;
    case NationalRoad:
        return textNationalRoad;
    case NationalRoadExit:
        return textNationalRoadExit;
    case EURoad:
        return textEURoad;
    case EURoadExit:
        return textEURoadExit;
    case Regionalroad:
        return textRegionalroad;
    case LocalRoad:
        return textLocalRoad;
    case Freeway:
        return textFreeway;
    case FreewayExit:
        return textFreewayExit;
    case StateRoute:
        return textStateRoute;
    case Interstate:
        return textInterstate;
    case TurnTo:
        return textTurnTo;
    case FromInfo:
        return textFromInfo;
    default:
        return textUnknownType;
    }
}

CHBString CStreetInfo::toString() const
{
    CHBString text;
    text.format(formatStreetInfo, typeName(m_type), m_type, m_text.c_str());
    return text;
}

int CStreetInfoMessage::getRoadClass() const
{
    int roadClass = 1;
    int searching = 1;
    for (int i = 0; i < count() && searching; i++) {
        if ((*this)[i].m_type > 0x2000 && (*this)[i].m_type <= 0x2080) {
            searching = 0;
            switch ((*this)[i].m_type) {
            case CStreetInfo::NoStreetname:
                roadClass = 1;
                break;
            case CStreetInfo::Motorway:
                roadClass = 2;
                break;
            case CStreetInfo::MotorwayExit:
                roadClass = 3;
                break;
            case CStreetInfo::NationalRoad:
                roadClass = 4;
                break;
            case CStreetInfo::NationalRoadExit:
                roadClass = 5;
                break;
            case CStreetInfo::EURoad:
                roadClass = 6;
                break;
            case CStreetInfo::EURoadExit:
                roadClass = 7;
                break;
            case CStreetInfo::StateRoute:
                roadClass = 10;
                break;
            case CStreetInfo::Interstate:
                roadClass = 11;
                break;
            case CStreetInfo::UnknownStreet:
                roadClass = 0;
                break;
            case CStreetInfo::Regionalroad:
                roadClass = 8;
                break;
            case CStreetInfo::LocalRoad:
                roadClass = 9;
                break;
            }
        }
    }
    return roadClass;
}

CHBString CStreetInfoMessage::getText(int type) const
{
    CHBString text;
    int searching = 1;
    for (int i = 0; i < count() && searching; i++) {
        if ((*this)[i].m_type == type) {
            searching = 0;
            text = (*this)[i].m_text;
        }
    }
    return text;
}

void CStreetInfoMessage::getDescription(CStreetDescription &description) const
{
    description.m_exitNumber = getText(CStreetInfo::ExitNumber);
    description.m_streetNumber = getText(CStreetInfo::StreetNo);
    description.m_direction = getText(CStreetInfo::StreetDir);
    description.m_country = getText(CStreetInfo::Country);
    description.m_state = getText(CStreetInfo::State);
    description.m_roadClass = getRoadClass();
    CHBString prefix = getText(CStreetInfo::StreetPost);
    CHBString name = getText(CStreetInfo::StreetName);
    CHBString info = getText(CStreetInfo::NormalInfo);
    description.m_street = prefix;
    if (info.length() != 0) {
        description.m_street.append(CHBString(textSpace));
        description.m_street.append(info);
    } else if (name.length() != 0) {
        description.m_street.append(CHBString(textSpace));
        description.m_street.append(name);
    }
}

CHBString CStreetInfoMessage::toString() const
{
    CHBString text;
    text.format(formatMessageId, m_id);
    for (int i = 0; i < m_count; i++) {
        text.append((*this)[i].toString());
        text.append(textSeparator);
    }
    return text;
}

int CStreetInfoMessage::operator==(const CStreetInfoMessage &other) const
{
    int equal = 0;
    if (m_id == other.m_id && infos() == other.infos())
        equal = 1;
    return equal;
}
