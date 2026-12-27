/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-builtin */
#include "navManeuvers.h"

struct CRGMultipleManeuverCalc {
    void *m_route;
    char m_4[3036];
    int m_times[1];
};

extern int s_request[] __asm__("d_09cb8888");
extern const char killMan[] __asm__("s_094679ac");
extern const char zfcmanKillManTimes[] __asm__("s_094679b8");

void deleteManeuver(CRGMultipleManeuverCalc *const self, int number) __asm__("FUN_082c4f90");
void deleteManeuversFrom(CRGMultipleManeuverCalc *self, int number) __asm__("FUN_082c5c30");
void checkPair(CRGMultipleManeuverCalc *self, int index) __asm__("FUN_082c5104");
int calculateManeuver(CRGMultipleManeuverCalc *self, int index, int mode, int position) __asm__("FUN_082c58b0");
int calculateTimes(void *times, const int *request, SManeuver *maneuver) __asm__("FUN_082c73e8");
void removeManeuver(CRGMultipleManeuverCalc *self, int index, int mode) __asm__("FUN_082c5d20");

void removeManeuver(CRGMultipleManeuverCalc *self, int index, int mode)
{
    rgTrace(s_maneuverTrace, killMan, index);
    int passed = s_maneuvers[index]->m_passed;
    int position = s_maneuvers[index]->m_endIndex;
    int passedLength = s_maneuvers[index]->m_passedLength;
    int length = 0;
    int isKept = mode != 0;
    int hasPrevious = index > 1;
    if (isKept & hasPrevious) {
        passed = s_maneuvers[index - 1]->m_endIndex;
        length = s_maneuvers[index]->m_length;
    }
    deleteManeuver(self, index);
    if (!s_maneuvers[index]->m_state)
        calculateManeuver(self, index, 1, position);
    if (s_maneuvers[index]->m_state) {
        s_maneuvers[index]->m_passed = passed;
        s_maneuvers[index]->m_index = position;
        s_maneuvers[index]->m_passedLength = passedLength;
        s_maneuvers[index]->m_length += length;
        if (isManeuverActive(s_maneuvers[index])) {
            int error = calculateTimes(self->m_times, s_request, s_maneuvers[index]);
            if (error) {
                rgTrace(s_errorTrace, zfcmanKillManTimes, error);
                deleteManeuversFrom(self, index);
            }
            if (hasPrevious > 0)
                checkPair(self, index);
        }
    }
}
