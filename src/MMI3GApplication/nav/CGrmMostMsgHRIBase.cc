/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing */
/* asmtree-syms: strncpy=0x0804b1ac __movstrSI12_i4=0x0804d180 _ZN12CGrmNodeInfoC1ERK13CHRISegmentId=0x0822246c _ZN12CGrmNodeInfoD1Ev=0x08205634 _ZN14CNavCoordinateC1ERKS_=0x08208230 _ZN14CNavCoordinateC1ERK9SNavPoint=0x08208290 */
#include "CGrmMostMsg.h"
#include "CHRINode.h"
#include "CNTMTrail.h"
#include "navTrace.h"

extern "C" char *strncpy(char *to, const char *from, unsigned size);

extern char messageError[] __asm__("d_09b0dad8");
extern const char s_noStart[] __asm__("s_0941ba8c");
extern const char s_noEnd[] __asm__("s_0941bad4");

CNTMTrail *findTrail(CNTMTrailManager *manager, unsigned id) __asm__("FUN_0820ca98");
CNTMTrailManager *trailManager() __asm__("FUN_0820c9d8");
void fillTourDestination(CHRIGuidedTour *node, const void *selection, CGrmNodeInfo *info) __asm__("FUN_08215c1c");
int tourDestinationCount(CHRIGuidedTour *node) __asm__("FUN_08205106");
const char *tourName(CHRIGuidedTour *node) __asm__("FUN_08205118");
int tourSize(CHRIGuidedTour *node) __asm__("FUN_0820512a");
const CNavCoordinate &tourPosition(CHRIGuidedTour *node) __asm__("FUN_0820513c");
int tripNumber(int trip) __asm__("FUN_08201a80");

int CHRISegmentId::tripSegment() const
{
    if (isTrip())
        return m_segment;
    return -1;
}

int CGrmMostMsgHRIBase::trailPosition(int trail, int isEnd, SNavPosition *position)
{
    int isFound = 0;
    CNTMTrail *found = findTrail(trailManager(), trail);
    if (found) {
        int count = found->wayPointCount();
        if (count) {
            int index = isEnd ? count - 1 : 0;
            SWayPoints points;
            if (found->retrieveWayPoints(index, &points) && points.m_count > 0) {
                isFound = 1;
                CNavCoordinate coordinate(*(const SNavPoint *)points.m_points);
                *position = *(const SNavPosition *)&coordinate;
            }
        }
    }
    return isFound;
}

int CGrmMostMsgHRIBase::addTourDestination(CHRIGuidedTour *node, const void *selection)
{
    CGrmNodeInfo info(node->destinationId());
    fillTourDestination(node, selection, &info);
    return addNode(&info);
}

int CGrmMostMsgHRIBase::addTourSegment(CHRIGuidedTour *node, const void *selection)
{
    CGrmNodeInfo info(node->id());
    if (isSelected(selection, 142)) {
        SNavPosition *destination = &info.m_destination;
        CNavCoordinate position(tourPosition(node));
        *destination = *(const SNavPosition *)&position;
        info.m_options.set(142);
    }
    if (isSelected(selection, 129)) {
        info.m_options.set(129);
    }
    if (isSelected(selection, 10) && node->childCount()) {
        info.m_isActive = 1;
        info.m_options.set(10);
    }
    if (isSelected(selection, 33)) {
        info.m_type = 11;
        info.m_options.set(33);
    }
    if (isSelected(selection, 13)) {
        info.m_state = 8;
        info.m_options.set(13);
    }
    if (isSelected(selection, 146)) {
        info.m_tour.m_id = node->tourId();
        info.m_options.set(146);
    }
    if (isSelected(selection, 145)) {
        info.m_tour.m_destination = tourDestinationCount(node);
        info.m_options.set(145);
    }
    if (isSelected(selection, 147)) {
        info.m_options.set(147);
    }
    if (isSelected(selection, 148)) {
        info.m_tour.m_count = tourSize(node);
        info.m_options.set(148);
    }
    if (isSelected(selection, 149)) {
        strncpy(info.m_tour.m_name, tourName(node), sizeof info.m_tour.m_name);
        info.m_options.set(149);
    }
    return addNode(&info);
}

int CGrmMostMsgHRIBase::addTrailSegment(CHRINode *node, const void *selection)
{
    CGrmNodeInfo info(node->id());
    int trail = node->id().trailId();
    if (isSelected(selection, 129)) {
        info.m_options.set(129);
    }
    if (isSelected(selection, 10) && node->childCount()) {
        info.m_isActive = 1;
        info.m_options.set(10);
    }
    if (isSelected(selection, 35) && trail) {
        info.m_options.set(35);
    }
    if (isSelected(selection, 13)) {
        info.m_state = 6;
        info.m_options.set(13);
    }
    if (isSelected(selection, 33)) {
        info.m_type = node->id().nodeType();
        info.m_options.set(33);
    }
    if (isSelected(selection, 20)) {
        if (trailPosition(trail, 0, &info.m_start))
            info.m_options.set(20);
        else
            navTrace(messageError, s_noStart, trail);
    }
    if (isSelected(selection, 21)) {
        if (trailPosition(trail, 1, &info.m_destination))
            info.m_options.set(21);
        else
            navTrace(messageError, s_noEnd, trail);
    }
    return addNode(&info);
}

int CGrmMostMsgHRIBase::addSpecialSegment(const CHRISegmentId *id, const void *selection, int isActive, int length)
{
    CGrmNodeInfo info(*id);
    if (isSelected(selection, 12)) {
        info.m_options.set(12);
    }
    if (isSelected(selection, 10) && isActive) {
        info.m_isActive = 1;
        info.m_options.set(10);
    }
    if (isSelected(selection, 13)) {
        info.m_options.set(13);
    }
    if (isSelected(selection, 33)) {
        info.m_type = id->nodeType();
        if (info.m_type)
            info.m_options.set(33);
    }
    if (isSelected(selection, 14)) {
        int segment = id->tripSegment();
        if (segment == 4)
            info.m_roadType = 512;
        else if (segment >= 5 && segment <= 19)
            info.m_roadType = 256;
        info.m_options.set(14);
    }
    if (isSelected(selection, 129)) {
        info.m_options.set(129);
    }
    if (isSelected(selection, 128) && id->isTrip()) {
        info.m_trip = tripNumber(id->trip());
        info.m_options.set(128);
    }
    if (isSelected(selection, 25)) {
        info.m_length = length;
        info.m_options.set(25);
    }
    return addNode(&info);
}
