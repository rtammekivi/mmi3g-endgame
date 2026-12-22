/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CGNavDevCtrl.h"
#include "CGNavDevRGInterSectionSM.h"

extern const CHBTraceInfo traceTopicRGInterSection __asm__("d_09d0f800");

void CGNavDevRGInterSectionSM::getIntersectionDescription(const int &messageId, const int &command, const int &type, const int &flags, const CNavGeoPos &corner1, const CNavGeoPos &corner2, const CNavGeoPos &corner3, const CNavGeoPos &corner4)
{
    CHBTrace trace(&traceTopicRGInterSection);
    CGNavDevIntersectionImage *request = controller()->device().functions()->intersectionImage();
    request->setMessageId(messageId);
    request->setCommand(command);
    request->setType(type);
    request->setFlags(flags);
    request->setLongitude1(corner1.getLongitude());
    request->setLatitude1(corner1.getLatitude());
    request->setLongitude2(corner2.getLongitude());
    request->setLatitude2(corner2.getLatitude());
    request->setLongitude3(corner3.getLongitude());
    request->setLatitude3(corner3.getLatitude());
    request->setLongitude4(corner4.getLongitude());
    request->setLatitude4(corner4.getLatitude());
    request->prepare();
    request->send();
    setState(STATE_WAITING_FOR_DESCRIPTION);
}
