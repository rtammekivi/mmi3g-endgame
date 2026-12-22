/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
#include "navManeuvers.h"

struct SManeuverAction {
    char m_0[1504];
    int m_action;
};

struct SManeuverConfig {
    int m_action;
    int m_flags;
    void (*m_function)(SManeuverAction *maneuver, int argument);
};

struct SWayDetector {
    int m_isFound;
    int m_isRead;
    unsigned int m_way;
};

struct SVectorInfo {
    char m_0[12];
    int m_position;
    char m_10[52];
};


extern int s_wayTrace[] __asm__("d_09a32f08");

extern const char manconfigFollowadrDisabled[] __asm__("s_0946ab40");
extern const char manconfigPrepareadrDisabled[] __asm__("s_0946ab60");
extern const char manconfigMainadrDisabled[] __asm__("s_0946ab80");
extern const char manconfigNowadrDisabled[] __asm__("s_0946ab9c");
extern const char noVectinfoDOnIpdDetectLx[] __asm__("s_0947b804");

int hasFlag(const int *flags, int flag) __asm__("FUN_082d2a12");
void *announcementsOf(SManeuverAction *maneuver) __asm__("FUN_082ad9dc");
void disableAnnouncement(void *announcements, int flag) __asm__("FUN_0828b5d4");
int readVector(unsigned int way, SVectorInfo *info) __asm__("FUN_0829bdb0");
void copyPosition(int *to, const int *from) __asm__("FUN_082c2ecc");
int positionKind(const int *position) __asm__("FUN_082c4814");

int configureManeuver(void *self, const SManeuverConfig *config, SManeuverAction *maneuver, int argument) __asm__("FUN_082d2a28");
void detectWay(SWayDetector *self) __asm__("FUN_082e9de8");

int configureManeuver(void *self, const SManeuverConfig *config, SManeuverAction *maneuver, int argument)
{
    if (config) {
        while (config->m_action) {
            if (config->m_action == maneuver->m_action || config->m_action == 31) {
                if (hasFlag(&config->m_flags, 1)) {
                    disableAnnouncement(announcementsOf(maneuver), 1);
                    rgTrace(s_infoTrace, manconfigFollowadrDisabled);
                }
                if (hasFlag(&config->m_flags, 2)) {
                    disableAnnouncement(announcementsOf(maneuver), 2);
                    rgTrace(s_infoTrace, manconfigPrepareadrDisabled);
                }
                if (hasFlag(&config->m_flags, 4)) {
                    disableAnnouncement(announcementsOf(maneuver), 4);
                    rgTrace(s_infoTrace, manconfigMainadrDisabled);
                }
                if (hasFlag(&config->m_flags, 8)) {
                    disableAnnouncement(announcementsOf(maneuver), 8);
                    rgTrace(s_infoTrace, manconfigNowadrDisabled);
                }
                if (config->m_function)
                    config->m_function(maneuver, argument);
            }
            config++;
        }
    }
    return 0;
}

void detectWay(SWayDetector *self)
{
    if (self->m_way) {
        SVectorInfo info;
        int error = readVector((self->m_way & 0xffff7ffe) | 1, &info);
        if (error) {
            rgTrace(s_wayTrace, noVectinfoDOnIpdDetectLx, error, self->m_way);
            return;
        }
        self->m_isRead = 1;
        int position;
        copyPosition(&position, &info.m_position);
        int *const place = &position;
        if (positionKind(place) == 5 || positionKind(place) == 0)
            self->m_isFound = 1;
    }
}
