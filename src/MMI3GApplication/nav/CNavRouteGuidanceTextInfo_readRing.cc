/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CSNCNavRouteGuidanceImpl.h"

extern const CHBTraceInfo traceReadRingSpeicher __asm__("d_09a768e4");
extern const char textCurrentPosition[] __asm__("s_09414a3c");
extern const char textTurnTo[] __asm__("s_09414a64");
extern const char textNextTurnTo[] __asm__("s_09414a84");
extern const char textNextPosition[] __asm__("s_09414aa8");
extern const char textSignpost[] __asm__("s_09414acc");
extern const char textSignpostDescription[] __asm__("s_09414ae8");
extern const char textRerouteInformation[] __asm__("s_09414b10");
extern const char textLaneDescription[] __asm__("s_09414b38");
extern const char textManeuverDescriptionList[] __asm__("s_09414b5c");
extern const char textUnknown[] __asm__("s_09414b88");

enum {
    ACR_RG_CURRENTPOSITIONINFORESULT = 219,
    ACR_RG_TURNTOINFORESULT = 220,
    ACR_RG_NEXTTURNTOINFORESULT = 221,
    ACR_RG_MANEUVERDESCRIPTIONLISTRESULT = 235,
    ACR_RG_NEXTPOSITIONINFORESULT = 264,
    ACR_RG_SIGNPOSTRESULT = 265,
    ACR_RG_SIGNPOSTDESCRIPTIONRESULT = 266,
    ACR_LR_LANEDESCRIPTIONRESULT = 267,
    ACR_RG_REROUTEINFORMATIONRESULT = 269
};

void CNavRouteGuidanceTextInfo::readRing()
{
    CHBTrace trace(&traceReadRingSpeicher);
    int size = 0;
    const SNavCoreMessage *message = guidanceTextRingSpeicher.peekData(&size, 0);
    if (guidanceTextRingSpeicher.isReadOk() && message) {
        switch (message->m_auftragstyp) {
        case ACR_RG_CURRENTPOSITIONINFORESULT:
            trace.info(textCurrentPosition);
            readRG_CurrentPositionInfo(message);
            break;
        case ACR_RG_TURNTOINFORESULT:
            trace.info(textTurnTo);
            readRG_TurnToInfo(message);
            break;
        case ACR_RG_NEXTTURNTOINFORESULT:
            trace.info(textNextTurnTo);
            readRG_NextTurnToInfo(message);
            break;
        case ACR_RG_NEXTPOSITIONINFORESULT:
            trace.info(textNextPosition);
            readRG_NextPositionInfo(message);
            break;
        case ACR_RG_SIGNPOSTRESULT:
            trace.info(textSignpost);
            readRG_Signpost(message);
            break;
        case ACR_RG_SIGNPOSTDESCRIPTIONRESULT:
            trace.info(textSignpostDescription);
            readRG_SignpostDescription(message);
            break;
        case ACR_RG_REROUTEINFORMATIONRESULT:
            trace.info(textRerouteInformation);
            readRG_RerouteInformation(message);
            break;
        case ACR_LR_LANEDESCRIPTIONRESULT:
            trace.info(textLaneDescription);
            readLR_LaneDescription(message);
            break;
        case ACR_RG_MANEUVERDESCRIPTIONLISTRESULT:
            trace.info(textManeuverDescriptionList);
            readRG_ManeuverDescriptionList(message);
            break;
        default:
            trace.info(textUnknown, message->m_auftragstyp);
            break;
        }
    }
}
