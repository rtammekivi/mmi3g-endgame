/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN13CGNavDevValueC1Ev=0x0833ca18 _ZN13CGNavDevValueD1Ev=0x0833caf4 _ZN14CGNavDevValuesC1Ei=0x08d99a08 _ZN14CGNavDevValuesD1Ev=0x08100ca8 _ZN19CGNavDevDetailInfosC1Ei=0x08d97e60 _ZN19CGNavDevDetailInfosD1Ev=0x08d97e04 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 strtol=0x0804a400 */
#include "CGNavDevCtrl.h"
#include "CGNavDevLISM.h"

extern const char s_receivedProcessValueListGetHandle[] __asm__("s_0984b268");
extern const char s_element[] __asm__("s_0984b290");
extern const char s_detailinfoPoiData[] __asm__("s_0984b2a8");
extern const char s_canTParseValueListResultElement[] __asm__("s_0984b2d0");
extern const CHBTraceInfo traceNavigationTopicLI __asm__("d_09d0f830");


extern "C" int strtol(const char *text, char **end, int base);
void CGNavDevLISM::processValueListGet(CGNavDevValueListGet *command)
{
    CHBTrace trace(&traceNavigationTopicLI);
    if (trace.isEnabled(64))
        trace.debug(s_receivedProcessValueListGetHandle, command->requestHandle());
    int i;
    const CGNavDevValueList *list = command->result();
    for (i = 0; i < list->m_texts.count(); i++) {
        if (trace.isEnabled(64)) {
            const int count = list->m_texts.size();
            const char *element = list->m_texts.at(i).c_str();
            const int attribute = list->m_attributes.at(i);
            trace.debug(s_element, i, count, element, attribute);
        }
    }
    int hasPreviousPage = (list->m_flags & 0x40) > 0;
    int hasNextPage = (list->m_flags & 0x20) > 0;
    CGNavDevValues values(20);
    for (int index = 0; index < list->m_texts.count(); index++) {
        CGNavDevValue value;
        CGNavDevDetailInfos details(10);
        CHBString name;
        if (navParseDetails(list->m_texts.at(index), name, details)) {
            value.m_hasDetail = 0;
            value.m_name = name;
            value.m_count = 0;
            value.m_distance = 0;
            value.m_20 = 0;
            value.m_criterion = 0;
            value.m_position.setLatitude(0);
            value.m_position.setLongitude(0);
            value.m_hasNumber = 0;
            value.m_number = 0;
            value.m_town = CHBString();
            value.m_street = CHBString();
            value.m_64 = 0;
            for (i = 0; i < details.count(); i++) {
                if (trace.isEnabled(64))
                    trace.debug(s_detailinfoPoiData, i, navCriterionName(details.at(i).criterion()), details.at(i).criterion(), details.at(i).isPoi(), details.at(i).data().c_str());
                switch (details.at(i).criterion()) {
                case NAV_LD_DETAIL:
                case 0x500:
                    value.m_hasDetail = 1;
                    break;
                case NAV_LD_TOWN:
                    value.m_town = details.at(i).data();
                    break;
                case NAV_LD_STREET:
                    value.m_street = details.at(i).data();
                    break;
                case NAV_LD_GEO_POS:
                    navParseGeoPos(details.at(i).data(), value.m_position);
                    break;
                case 0x103:
                    value.m_count = strtol(details.at(i).data().c_str(), 0, 10);
                    break;
                case NAV_LD_RADIUS:
                    value.m_distance = strtol(details.at(i).data().c_str(), 0, 10);
                    value.m_distance *= 10;
                    break;
                case 0x107:
                    value.m_44 = details.at(i).data();
                    break;
                case 0x11a:
                    value.m_52 = strtol(details.at(i).data().c_str(), 0, 10);
                    break;
                case 0x11b:
                    value.m_56 = details.at(i).data();
                    break;
                case 0x208:
                    value.m_64 = strtol(details.at(i).data().c_str(), 0, 10);
                    break;
                }
                if (details.at(i).isPoi() == 1)
                    value.m_criterion = details.at(i).criterion();
                if (details.at(i).hasNumber() == 1) {
                    value.m_hasNumber = 1;
                    value.m_number = details.at(i).number();
                }
            }
        } else {
            trace.error(s_canTParseValueListResultElement, list->m_texts.at(index).c_str());
            value.m_name = list->m_texts.at(index);
            value.m_hasDetail = 0;
        }
        value.m_isNavigable = (list->m_attributes.at(index) & 0x80) > 0;
        values.append(value);
    }
    controller()->responseLI_GetValueListResult(0, values, hasNextPage, hasPreviousPage, command->requestHandle());
    return;
}
