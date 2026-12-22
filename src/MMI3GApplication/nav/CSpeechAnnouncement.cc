/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms: _ZN19CSpeechAnnouncementC1Ev=0x082f1968 _ZN23CSpeechAnnouncementBaseC2Ev=0x082f1638 _ZTV19CSpeechAnnouncement=0x0947c588 memset=0x0804b7cc strcpy=0x08048cd0 strlen=0x0804cc08 strncpy=0x0804b1ac */
#include "CSpeechAnnouncement.h"

extern "C" void *fillMemory(void *memory, int value, unsigned size) __asm__("memset");
extern "C" unsigned strlen(const char *text);
extern "C" char *strncpy(char *target, const char *source, unsigned size);
extern "C" char *strcpy(char *target, const char *source);

CSpeechAnnouncement::CSpeechAnnouncement()
{
    m_maneuver = 0;
    m_nextManeuver = 0;
    m_distanceUnit = 0;
    m_36 = 0;
    m_destination = 0;
    m_52 = 0;
    m_54 = 0;
    m_100 = 0;
    m_104 = 0;
    m_116 = 0;
    m_120 = 0;
    m_124 = 0;
    m_compass = 0;
    m_132 = 0;
    m_136 = 0;
    m_140 = 0;
    clearLists();
}

void CSpeechAnnouncement::reset()
{
    m_maneuver = 0;
    m_nextManeuver = 0;
    m_distanceUnit = 0;
    m_36 = 0;
    m_destination = 0;
    m_52 = 0;
    m_54 = 0;
    m_100 = 0;
    m_104 = 0;
    m_116 = 0;
    m_120 = 0;
    m_124 = 0;
    m_compass = 0;
    m_132 = 0;
    m_136 = 0;
    m_140 = 0;
    clearLists();
}

void CSpeechAnnouncement::clearLists()
{
    int i;
    for (i = 0; i < 3; i++)
        m_status[i] = 0;
    for (i = 0; i < 2; i++) {
        m_direction[i] = 0;
        m_44[i] = 0;
        m_92[i] = 1;
        m_56[i] = 0;
    }
    m_text[0] = 0;
    fillMemory(m_108, 0, sizeof(m_108));
    fillMemory(m_112, 0, sizeof(m_112));
    fillMemory(m_144, 0, sizeof(m_144));
    fillMemory(m_148, 0, sizeof(m_148));
}

void CSpeechAnnouncement::addManeuver(int maneuver)
{
    if (!m_maneuver)
        m_maneuver = maneuver;
    else if (!m_nextManeuver && maneuver != m_maneuver)
        m_nextManeuver = maneuver;
}

void CSpeechAnnouncement::addStatus(int status)
{
    if (!m_status[0])
        m_status[0] = status;
    else if (!m_status[1] && status != m_status[0])
        m_status[1] = status;
    else if (!m_status[2] && status != m_status[0] && status != m_status[1])
        m_status[2] = status;
}

int CSpeechAnnouncement::setText(const char *text)
{
    if (!text) {
        m_text[0] = 0;
        return 0;
    }
    if (strlen(text) > sizeof(m_text) - 1) {
        strncpy(m_text, text, sizeof(m_text) - 1);
        m_text[sizeof(m_text) - 1] = 0;
        return 0;
    }
    strcpy(m_text, text);
    return 1;
}

bool CSpeechAnnouncement::isConjunction() const
{
    switch (m_status[0]) {
    case SSYS_VERB_SOFORT_WIEDER:
    case SSYS_VERB_SOFORT:
    case SSYS_VERB_DANACH_WIEDER:
    case SSYS_VERB_DANACH:
    case SSYS_VERB_DEMNAECHST_WIEDER:
    case SSYS_VERB_DEMNAECHST:
        return true;
    default:
        return false;
    }
}
