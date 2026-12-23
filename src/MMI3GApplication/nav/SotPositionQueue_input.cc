/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc memcpy=0x08049910 */
#include "SotNavigation.h"

struct SotTime {
    char m_0[14];
};

union SotMatchData {
    char m_isValid;
    SotMatchMessage m_message;
    SMapMatches m_matches;
};

extern const char s_nullPointer[] __asm__("s_099255a8");

extern "C" void *memcpy(void *target, const void *source, unsigned int size);
int getUniversalTime(SotTime *time) __asm__("FUN_08e841d4");
int isTimeSet(const SotTime *time) __asm__("FUN_08e84320");
int getSeconds(const SotTime *time) __asm__("FUN_08e8436c");
const SotMatchMessage *getMatch(const SotInput *input) __asm__("FUN_08f3ac00");
void readMatchedPosition(SNavPosition *position, const SotMatchData *match, const SotDrivePosition *drive)
    __asm__("FUN_08f3e474");
void setSimulated(SNavPosition *position, int isSimulated) __asm__("FUN_08f3aac0");
void setPredicted(SNavPosition *position, int isPredicted) __asm__("FUN_08f3aad2");

void SotPositionQueue::readInput()
{
    SotTime time;
    SotMatchData match;
    SotDrivePosition drive;
    SNavPosition *current = &m_current;
    if (!m_navigation) {
        sotTrace(&sotError, s_nullPointer, 139);
        return;
    }
    memcpy(&match, getMatch(m_navigation->input()), sizeof(match));
    memcpy(&drive, m_navigation->input()->position(), sizeof(drive));
    if (!match.m_isValid)
        return;
    if (!getUniversalTime(&time) && isTimeSet(&time)) {
        current->m_time = getSeconds(&time);
        if (!checkPosition(current->m_time, &match.m_message.m_point))
            current = &m_predicted;
    }
    if (!current) {
        sotTrace(&sotError, s_nullPointer, 158);
        return;
    }
    readMatchedPosition(current, &match, &drive);
    setSimulated(current, drive.m_state != SotDrivePosition::Simulated);
    setPredicted(current, match.m_matches.m_72 != 0 || match.m_matches.m_78 == 'R');
    current->m_ticks = drive.m_ticks;
    current->m_rightTicks = drive.m_rightTicks;
    current->m_leftTicks = drive.m_leftTicks;
    current->m_52 = drive.m_48;
    current->m_country = drive.m_country;
    current->m_region = drive.m_region;
    current->m_60 = match.m_message.m_16[0];
    if (match.m_message.m_count == 0) {
        current->m_segment = 0;
        current->m_isReverse = 0;
    } else {
        current->m_segment = match.m_message.m_matches[0].m_twid;
        current->m_isReverse = match.m_message.m_matches[0].m_direction;
    }
    current->m_speed = drive.m_speed;
    current->m_heading = drive.m_heading;
    current->m_68 = drive.m_52;
    if (m_isPredicting)
        m_plot.predict(&match.m_matches, &drive, current);
    if (current->m_time) {
        if (m_ring.isEmpty()) {
            m_ring.append(&m_predicted);
        } else {
            current->countUp();
            if (m_ring.isFull())
                m_ring.removeFirst();
            m_ring.append(current);
        }
    }
}
