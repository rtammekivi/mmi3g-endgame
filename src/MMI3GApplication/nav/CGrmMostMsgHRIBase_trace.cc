/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: _ZN16CSegmentNameTextC1Ev=0x08e7cad4 _ZTV16CSegmentNameText=0x0986f5cc _ZNK16CSegmentNameTextcvPKcEv=0x08e7ca9c _ZN14CPositionTraceC1EPci=0x08229968 _ZN10CTextTraceC1EPc=0x08ea05ec */
#include "CGrmMostMsg.h"
#include "navTrace.h"

extern char messageInfo[] __asm__("d_09b9e6cc");
extern const char s_root[] __asm__("s_0941bb1c");
extern const char s_segment[] __asm__("s_0941bb48");
extern const char s_way[] __asm__("s_0941bc18");
extern const char s_maneuver[] __asm__("s_0941bce0");
extern const char s_detailed[] __asm__("s_0941bd50");
extern const char s_short[] __asm__("s_0941bd54");
extern const char s_none[] __asm__("s_0941bd58");
extern const char s_tmc[] __asm__("s_0941bd5c");
extern const char s_startPosition[] __asm__("s_0941bd90");
extern const char s_lastEntryPosition[] __asm__("s_0941bdcc");
extern const char s_endPosition[] __asm__("s_0941be0c");
extern const char s_destinationPosition[] __asm__("s_0941be48");
extern const char s_endType[] __asm__("s_0941be84");
extern const char s_destination[] __asm__("s_0941bec0");
extern const char s_shortPosition[] __asm__("s_0941bec4");
extern const char s_startType[] __asm__("s_0941bf00");

const char *maneuverName(int maneuver) __asm__("FUN_0821e7f8");
const char *directionName(short direction) __asm__("FUN_0821e8f8");

class CSegmentNameText {
public:
    CSegmentNameText();
    virtual operator const char *() const;

private:
    char m_text[260];
};

class CTextTrace {
public:
    CTextTrace(char *trace);

private:
    int m_data[334];
};

class CTmcText {
public:
    int size() const __asm__("FUN_08206160");
    void trace(CTextTrace &trace) const __asm__("FUN_08ea0c24");
};

class CTmcTexts {
public:
    unsigned count() const __asm__("FUN_0820536c");
    const CTmcText *at(unsigned index) const __asm__("FUN_0820537c");
};

class CPositionTrace {
public:
    CPositionTrace(char *trace, int isEnabled);
    CPositionTrace(const CPositionTrace &other);

    void line(const SNavPosition &from, const SNavPosition &to, int color) __asm__("FUN_08229aac");
    void point(const SNavPosition &position, int size, int color) __asm__("FUN_08229a5c");
    void text(const SNavPosition &position, const char *text, int color) __asm__("FUN_08229a0c");

private:
    int m_isEnabled;
    char *m_trace;
};

void CGrmMostMsgHRIBase::traceNode(const CGrmNodeInfo *node)
{
    if (node->m_id.kind() == 0) {
        CSegmentNameText text;
        node->m_id.print((CSegmentText &)text);
        navTrace(messageInfo, s_root, m_name, node->m_id.kind(), (const char *)text, node->m_id.tourId(),
                 node->m_isActive, node->m_type);
    } else if (node->m_id.kind() == 1) {
        CSegmentNameText text;
        node->m_id.print((CSegmentText &)text);
        navTrace(messageInfo, s_segment, m_name, node->m_id.kind(), (const char *)text, node->m_id.tourId(),
                 node->m_isActive, node->m_type, node->m_state, node->m_timeZone,
                 (unsigned char)node->m_roadAttribute, node->m_street, node->m_id.entry(), node->m_id.exit(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 node->m_exitTwid & CGrmNodeInfo::eTwidId, node->m_exitTwid & CGrmNodeInfo::eTwidDirection,
                 node->m_28, node->m_32, node->m_28 - node->m_32, node->m_junctionDistance, node->m_maneuverDistance,
                 node->m_startTime, node->m_endTime, ((const CNavCoordinate &)node->m_destination).m_longitude,
                 ((const CNavCoordinate &)node->m_destination).m_latitude, node->m_names[0], node->m_names[1],
                 node->m_names[2], node->m_names[3]);
    } else if ((unsigned)node->m_id.kind() <= 4 || node->m_id.kind() == 6) {
        navTrace(messageInfo, s_way, m_name, node->m_id.kind(), node->m_id.tourId(), node->m_isActive, node->m_type,
                 node->m_state, node->m_timeZone, (unsigned char)node->m_roadAttribute, node->m_street,
                 node->m_id.entry(), node->m_id.exit(), node->m_entryTwid & CGrmNodeInfo::eTwidId,
                 node->m_entryTwid & CGrmNodeInfo::eTwidDirection, node->m_exitTwid & CGrmNodeInfo::eTwidId,
                 node->m_exitTwid & CGrmNodeInfo::eTwidDirection, node->m_28, node->m_32, node->m_28 - node->m_32,
                 node->m_junctionDistance, node->m_maneuverDistance, node->m_startTime, node->m_endTime,
                 ((const CNavCoordinate &)node->m_destination).m_longitude,
                 ((const CNavCoordinate &)node->m_destination).m_latitude, node->m_names[0], node->m_names[1],
                 node->m_names[2], node->m_names[3]);
    } else if (node->m_id.kind() == 16) {
        navTrace(messageInfo, s_maneuver, m_name, node->m_id.kind(), node->m_id.entry(), node->m_id.exit(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 node->m_exitTwid & CGrmNodeInfo::eTwidId, node->m_exitTwid & CGrmNodeInfo::eTwidDirection,
                 maneuverName(node->m_maneuver[5]), directionName((const short &)node->m_maneuver[6]), node->m_28,
                 node->m_32, node->m_28 - node->m_32, node->m_street, node->m_exit);
    } else if (node->m_id.kind() == 17) {
        CSegmentNameText text;
        node->m_id.print((CSegmentText &)text);
        navTrace(messageInfo, s_tmc, m_name, (const char *)text, node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 node->m_28,
                 isSelected(&node->m_options, 44) ? s_detailed : isSelected(&node->m_options, 43) ? s_short : s_none);
        if (node->m_tour.m_texts) {
            for (unsigned short i = 0; i < node->m_tour.m_texts->count(); i++) {
                if (node->m_tour.m_texts->at(i)->size() > 0) {
                    CTextTrace trace(messageInfo);
                    node->m_tour.m_texts->at(i)->trace(trace);
                }
            }
        }
    }
    CPositionTrace positions(messageInfo, 1);
    if (node->m_3864 && node->m_id.kind() == 5) {
        navTrace(messageInfo, s_startPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_start).m_longitude,
                 ((const CNavCoordinate &)node->m_start).m_latitude);
        navTrace(messageInfo, s_lastEntryPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_4060).m_longitude,
                 ((const CNavCoordinate &)node->m_4060).m_latitude);
        navTrace(messageInfo, s_endPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_4096).m_longitude,
                 ((const CNavCoordinate &)node->m_4096).m_latitude);
        navTrace(messageInfo, s_destinationPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_destination).m_longitude,
                 ((const CNavCoordinate &)node->m_destination).m_latitude);
        navTrace(messageInfo, s_endType, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 node->m_endType);
        positions.line(node->m_start, node->m_4096, 6);
        positions.line(node->m_4096, node->m_destination, 10);
        positions.point(node->m_destination, 16, 2);
        positions.text(node->m_destination, s_destination, 2);
    }
    if (node->m_3860 && node->m_id.kind() == 5) {
        navTrace(messageInfo, s_startPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_start).m_longitude,
                 ((const CNavCoordinate &)node->m_start).m_latitude);
        navTrace(messageInfo, s_endPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_4108).m_longitude,
                 ((const CNavCoordinate &)node->m_4108).m_latitude);
        navTrace(messageInfo, s_shortPosition, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 ((const CNavCoordinate &)node->m_4084).m_longitude,
                 ((const CNavCoordinate &)node->m_4084).m_latitude);
        navTrace(messageInfo, s_startType, m_name, node->m_id.kind(), node->m_id.entry(),
                 node->m_entryTwid & CGrmNodeInfo::eTwidId, node->m_entryTwid & CGrmNodeInfo::eTwidDirection,
                 node->m_startType);
    }
}
