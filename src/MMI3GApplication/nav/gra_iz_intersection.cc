/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin -Isrc/MMI3GApplication/nav */
#include "gra_iz.h"

typedef int (*GraPictureCallback)(int device, unsigned short request, int length, char *picture);

struct SGraCallbacks {
    void *m_0;
    GraPictureCallback m_sendZoom;
    GraPictureCallback m_sendSplitZoom;
};

extern SGraCallbacks graCallbacks __asm__("d_09d694f0");
extern int graDevice __asm__("d_09d694ec");
extern const char s_file[] __asm__("s_09a24118");
extern const char s_noCallback[] __asm__("s_09a24214");
extern const char s_requested[] __asm__("s_09a2425c");
extern const char s_prepared[] __asm__("s_09a24288");
extern const char s_plotFailed[] __asm__("s_09a242c0");
extern const char s_unknownManeuver[] __asm__("s_09a242ec");
int graTime() __asm__("FUN_08e882c4");

static inline int isJoinedTo(int line, int next, int mask)
{
    int isJoined = !(graLines[next].m_flags & 1);
    return (graLines[line].m_flags & mask) ? !isJoined : isJoined;
}

void gra_handle_intersection_description(const SGraOrder *order, char *picture, int size)
{
    SGraManeuvers maneuvers;
    int amount;
    int startX;
    int startY;
    int endX;
    int endY;
    initDetails(maneuvers.m_details);
    int length = 0;
    int start;
    unsigned int count = 0;
    if (order->m_kind != ZOOM_ORDER && order->m_kind != SPLIT_ZOOM_ORDER)
        navAssertFailed(0, s_file, 1832);
    if (!graCallbacks.m_sendZoom || !graCallbacks.m_sendSplitZoom) {
        rgTrace(&graWarning, s_noCallback);
        return;
    }
    start = graTime();
    readBasket(7, &maneuvers, sizeof(maneuvers));
    int index = findManeuver(order->m_request, &maneuvers);
    rgTrace(&graWarning, s_requested, order->m_request, index);
    while (count < 5 && maneuvers.m_maneuvers[count].m_startWay && maneuvers.m_maneuvers[count].m_endWay)
        count++;
    if (index >= 0 && order->m_size && order->m_size <= count) {
        graSettings.m_start = 66;
        graSettings.m_startLength = 500;
        graSettings.m_end = 66;
        graSettings.m_amount = order->m_size;
        graSettings.m_24 = 20;
        graSettings.m_36 = 1;
        graSettings.m_32 = 10;
        graSettings.m_distance = 250;
        graSettings.m_armAmount = 10;
        if (graSettings.m_amount == 1) {
            graSettings.m_armLength = 100;
            graSettings.m_28 = 100;
            if (maneuvers.m_maneuvers[index].m_type == 2 || maneuvers.m_maneuvers[index].m_type == 3)
                graSettings.m_end = 0;
            else
                graSettings.m_endLength = 200;
        } else {
            graSettings.m_armLength = 50;
            graSettings.m_28 = 50;
            graSettings.m_endLength = 100;
        }
        int error = gra_plot_iz(&maneuvers, index, &graSettings, graLines, &amount);
        if (error == 0) {
            pictureStart = (unsigned char *)picture;
            pictureNext = (unsigned char *)picture;
            pictureEnd = (unsigned char *)picture + size;
            writeInt(amount);
            for (int i = 0; i < amount; i++) {
                int nextStart = graLines[i].m_nextStart;
                int nextEnd = graLines[i].m_nextEnd;
                int startMask = 2;
                int endMask = 4;
                unsigned short attributes = 0;
                startX = graLines[i].m_startX;
                startY = graLines[i].m_startY;
                endX = graLines[i].m_endX;
                endY = graLines[i].m_endY;
                if (order->m_kind == ZOOM_ORDER) {
                    convertCoordinates(3, startX, startY, 5, &startX, &startY);
                    convertCoordinates(3, endX, endY, 5, &endX, &endY);
                }
                writeInt(startY);
                writeInt(startX);
                writeInt(endY);
                writeInt(endX);
                writeInt(graLines[i].m_way);
                writeShort(0);
                if (!(graLines[i].m_flags & 1)) {
                    int next = nextStart;
                    nextStart = nextEnd;
                    nextEnd = next;
                    startMask = 4;
                    endMask = 2;
                }
                switch ((graLines[i].m_flags >> 3) & 3) {
                case 1:
                case 3:
                    if (graLines[i].m_flags & 1)
                        break;
                    attributes = 0x1000;
                    break;
                case 2:
                    attributes = 0x2000;
                    break;
                case 0:
                    attributes = 0x3000;
                    break;
                }
                if (graLines[i].m_flags & 0x8000)
                    attributes |= 0x4000;
                if (graLines[i].m_flags & 0x800)
                    attributes |= 0x800;
                attributes |= (graLines[i].m_flags & 0xe0) << 3;
                attributes |= ((graLines[i].m_flags >> 8) & 7) << 4;
                attributes |= ((graLines[i].m_flags >> 13) & 3) << 2;
                attributes |= isJoinedTo(i, nextStart, startMask) << 1;
                attributes |= isJoinedTo(i, nextEnd, endMask);
                if (graLines[i].m_isTarget)
                    attributes |= 0x8000;
                writeShort(attributes);
                int part = graLines[i].m_part;
                if (!(graLines[i].m_flags & 1))
                    part = -part;
                if (part == 0 && (graLines[i].m_flags & 0x1000))
                    writeByte(-128);
                else
                    writeByte((char)part);
                writeByte((char)nextStart);
                writeByte((char)nextEnd);
            }
            unsigned char *next = pictureNext;
            if (pictureEnd >= next) {
                length = next - pictureStart;
                rgTrace(&graWarning, s_prepared, order->m_request, (graTime() - start) * 10, amount);
            }
        } else {
            rgTrace(&graWarning, s_plotFailed, error);
        }
    } else {
        rgTrace(&graWarning, s_unknownManeuver, order->m_request, count);
    }
    if (order->m_kind == ZOOM_ORDER)
        graCallbacks.m_sendZoom(graDevice, order->m_request, length, picture);
    else
        graCallbacks.m_sendSplitZoom(graDevice, order->m_request, length, picture);
}
