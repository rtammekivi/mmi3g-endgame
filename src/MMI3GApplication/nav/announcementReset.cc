/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SAnnouncementState {
    int m_0[7];
    int m_phase;
    int m_symbol;
    int m_36[11];
    int m_distance;
    short m_id;
};

extern SAnnouncementState announcementState __asm__("d_09cb8d9c");
extern int guidancePhase __asm__("d_09cb8888");
extern int positionMode __asm__("d_09cafd3c");
extern char isTunnel __asm__("d_09cb88b4");
extern char isFerry __asm__("d_09cb88b3");
extern char isOffroad __asm__("d_09cb88b2");
extern char isFerryShown __asm__("d_098749ab");

void startSpeech() __asm__("FUN_082a4740");
int activateSpeech() __asm__("FUN_082a7c44");
void resetSpeech() __asm__("FUN_082a7b84");
void clearAnnouncements() __asm__("FUN_082ad6e4");
void flushSpeech() __asm__("FUN_082a7ad0");
int isOffroadShown() __asm__("FUN_082b458c");
int isDigitizing() __asm__("FUN_082b4554");
int isOffmap() __asm__("FUN_082b453c");
int positionQuality() __asm__("FUN_08ebcbd4");
void resetAnnouncements(unsigned int kind, int id, int distance, int isFlushed) __asm__("FUN_082a8330");

void resetAnnouncements(unsigned int kind, int id, int distance, int isFlushed)
{
    startSpeech();
    if (distance <= 0) {
        activateSpeech();
    } else {
        if (distance <= 99)
            distance = 100;
        if ((kind >> 1) & 1) {
            resetSpeech();
            clearAnnouncements();
            announcementState.m_phase = 41;
            announcementState.m_symbol = 0;
            switch (guidancePhase) {
            case 1:
            case 2:
                if (positionMode != 3) {
                    if (isOffroadShown())
                        announcementState.m_symbol = 32;
                    else if (isFerry || isOffroad)
                        announcementState.m_symbol = 33;
                    else if (isTunnel)
                        announcementState.m_symbol = 34;
                    else if (isDigitizing())
                        announcementState.m_symbol = 32;
                } else {
                    if (isOffroad && positionQuality() > 50)
                        announcementState.m_symbol = 33;
                    else if (isOffroadShown())
                        announcementState.m_symbol = 32;
                    else if (isFerryShown && (isFerry || isOffroad))
                        announcementState.m_symbol = 33;
                }
                break;
            }
            if (isOffmap())
                announcementState.m_symbol = 30;
            announcementState.m_id = id;
            announcementState.m_distance = distance / 100 * 100;
        }
    }
    if (isFlushed)
        flushSpeech();
}
