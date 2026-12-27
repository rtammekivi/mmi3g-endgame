/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN7CHBListI9CHBStringEC1Ev=0x080642b0 _ZN7CHBListI9CHBStringED1Ev=0x0804d4b0 _ZN7CHBListI9CHBStringEixEi=0x080643b4 _ZN9CHBStringD1Ev=0x08077774 */
#include "CGNavDevCtrl.h"

template <> CHBList<CHBString>::CHBList();
template <> CHBList<CHBString>::~CHBList();
template <> CHBString &CHBList<CHBString>::operator[](int i);

extern const char s_responseRT2GetSegmentationResultResultcodeMoreElements[] __asm__("s_098444f4");
extern const char s_format[] __asm__("s_09844538");
extern const char s_responseRTGetSpecialListResultResultcode[] __asm__("s_0984453c");
extern const char s_setRTStreetSegmentList[] __asm__("s_0984456c");
extern const char s_format2[] __asm__("s_098444ec");
extern const char s_setRTStreetList[] __asm__("s_09844588");
extern const char s_setRTDestinationAttributeListL1[] __asm__("s_0984459c");
extern const char s_setRT2GuidedTours[] __asm__("s_098445c0");
extern const char s_setRT2Previous[] __asm__("s_098445e0");
extern const char s_setRT2Blocks[] __asm__("s_098445fc");
extern const char s_setRT2Ways[] __asm__("s_09844614");
extern const char s_setRT2Route[] __asm__("s_0984462c");
extern const CHBTraceInfo traceInterfaceSGNavRTOutList __asm__("d_09d0f5e4");

void CGNavDevCtrl::responseRT2_GetSegmentationResult(const int &result, const CGNavDevSegments &segments, int hasMoreElements, int requestHandle)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_responseRT2GetSegmentationResultResultcodeMoreElements, result, hasMoreElements);
    for (int i = 0; i < segments.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    selectRequest(requestHandle);
    CGNavDevStub::responseRT2_GetSegmentationResult(result, segments, hasMoreElements);
}

void CGNavDevCtrl::responseRT_GetSpecialListResult(const int &result, const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_responseRTGetSpecialListResultResultcode, result);
    for (int i = 0; i < segments.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    CGNavDevStub::responseRT_GetSpecialListResult(result, segments);
}

void CGNavDevCtrl::setRT_StreetSegmentList(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRTStreetSegmentList);
    for (int i = 0; i < segments.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format2, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT_StreetSegmentList(segments);
}

void CGNavDevCtrl::setRT_StreetList(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRTStreetList);
    for (int i = 0; i < segments.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format2, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT_StreetList(segments);
}

void CGNavDevCtrl::setRT_DestinationAttributeListL1(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRTDestinationAttributeListL1);
    for (int i = 0; i < segments.count(); i++) {
        if (trace.isEnabled(64))
            trace.debug(s_format2, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT_DestinationAttributeListL1(segments);
}

void CGNavDevCtrl::setRT2_GuidedTours(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRT2GuidedTours, segments.count());
    for (int i = 0; i < segments.count(); i++) {
        bool isShort = true;
        if (trace.isEnabled(8)) {
            isShort = false;
            CHBList<CHBString> lines;
            segments.at(i).dump(lines);
            for (int j = 0; j < lines.count(); j++)
                trace.info(s_format, lines[j].c_str());
        }
        if (isShort && trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT2_GuidedTours(segments);
}

void CGNavDevCtrl::setRT2_Previous(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRT2Previous, segments.count());
    for (int i = 0; i < segments.count(); i++) {
        bool isShort = true;
        if (trace.isEnabled(8)) {
            isShort = false;
            CHBList<CHBString> lines;
            segments.at(i).dump(lines);
            for (int j = 0; j < lines.count(); j++)
                trace.info(s_format, lines[j].c_str());
        }
        if (isShort && trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT2_Previous(segments);
}

void CGNavDevCtrl::setRT2_Blocks(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRT2Blocks, segments.count());
    for (int i = 0; i < segments.count(); i++) {
        bool isShort = true;
        if (trace.isEnabled(8)) {
            isShort = false;
            CHBList<CHBString> lines;
            segments.at(i).dump(lines);
            for (int j = 0; j < lines.count(); j++)
                trace.info(s_format, lines[j].c_str());
        }
        if (isShort && trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT2_Blocks(segments);
}

void CGNavDevCtrl::setRT2_Ways(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRT2Ways, segments.count());
    for (int i = 0; i < segments.count(); i++) {
        bool isShort = true;
        if (trace.isEnabled(8)) {
            isShort = false;
            CHBList<CHBString> lines;
            segments.at(i).dump(lines);
            for (int j = 0; j < lines.count(); j++)
                trace.info(s_format, lines[j].c_str());
        }
        if (isShort && trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT2_Ways(segments);
}

void CGNavDevCtrl::setRT2_Route(const CGNavDevSegments &segments)
{
    CHBTrace trace(&traceInterfaceSGNavRTOutList);
    if (trace.isEnabled(64))
        trace.debug(s_setRT2Route, segments.count());
    for (int i = 0; i < segments.count(); i++) {
        bool isShort = true;
        if (trace.isEnabled(8)) {
            isShort = false;
            CHBList<CHBString> lines;
            segments.at(i).dump(lines);
            for (int j = 0; j < lines.count(); j++)
                trace.info(s_format, lines[j].c_str());
        }
        if (isShort && trace.isEnabled(64))
            trace.debug(s_format, segments.at(i).toString().c_str());
    }
    CGNavDevStub::setRT2_Route(segments);
}
