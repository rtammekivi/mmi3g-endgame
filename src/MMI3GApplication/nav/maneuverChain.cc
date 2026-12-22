/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "maneuverRecord.h"

class CSpeechJob;
struct SGuidanceList;
struct SVoiceState;

struct SPlannedManeuver {
    int m_0[9];
};

struct SSpeechState {
    char m_0[26];
    short m_heading;
    char m_28[24];
    int m_street;
    int m_56;
    int m_nextStreet;
    int m_64;
};

extern SSpeechState speechState __asm__("d_09cb8d9c");
extern SPlannedManeuver plannedManeuvers[] __asm__("d_09cb8e20");
extern int currentDistance __asm__("d_09cafe54");

int streetOf(CSpeechJob *job, int kind) __asm__("FUN_0828bed4");
const CTwid *segment(const CRGSegInfo *street) __asm__("FUN_0821e91c");
SGuidanceList *guidanceList() __asm__("FUN_082c4948");
SManeuverRecord *firstManeuver(SGuidanceList *list, int isOpen) __asm__("FUN_082c4a0c");
SManeuverRecord *nextManeuver(SGuidanceList *list, int kind, SManeuverRecord *maneuver) __asm__("FUN_082c498c");
int announceBoth(int kind, int part, SManeuverRecord *maneuver, SManeuverRecord *next) __asm__("FUN_082a8af8");
int announceLast(CSpeechJob *job, SManeuverRecord *maneuver) __asm__("FUN_082a5430");
void planManeuver(SManeuverRecord *maneuver, int *distance, SPlannedManeuver *plan) __asm__("FUN_0828c068");
SVoiceState *voiceState() __asm__("FUN_082a7b24");
const short *turnAngle(const SManeuverRecord *maneuver) __asm__("FUN_0821e948");
void setTurnAngle(SVoiceState *state, const short *angle) __asm__("FUN_082a43f8");
void planManeuvers(CSpeechJob *job, SManeuverRecord *maneuver, int isNew) __asm__("FUN_082a897c");

void planManeuvers(CSpeechJob *job, SManeuverRecord *maneuver, int isNew)
{
    if (isNew) {
        if (speechState.m_street >= 0)
            speechState.m_street = streetOf((CSpeechJob *)maneuver, 1);
        speechState.m_nextStreet = 0;
        if (!isLast(maneuver)) {
            int street = segment(&maneuver->m_next)->m_id;
            if (!street)
                street = maneuver->m_to.m_twid;
            speechState.m_nextStreet = street;
        }
        speechState.m_64 = 0;
    }
    int distance = currentDistance;
    memset(plannedManeuvers, 0, 180);
    unsigned int count = 0;
    SManeuverRecord *current = firstManeuver(guidanceList(), 1);
    if (current) {
        for (;;) {
            SManeuverRecord *next = nextManeuver(guidanceList(), 0, current);
            if (!count && (!next || next->m_route <= 1))
                break;
            if (!current->m_announced) {
                if (next)
                    announceBoth(4, 0, current, next);
                else
                    current->m_announced = announceLast(job, current);
            }
            planManeuver(current, &distance, &plannedManeuvers[count]);
            count++;
            if (count > 4)
                break;
            if (!next || next->m_route != 4)
                break;
            current = next;
        }
    }
    SVoiceState *state = voiceState();
    setTurnAngle(state, turnAngle(maneuver));
    speechState.m_heading = *(const short *)(maneuver->m_from.m_30 + 22);
}
