/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memset=0x0804b7cc */
#include "rgTrace.h"

extern "C" void *memset(void *s, int c, unsigned int n);

struct SAnnouncementPlan {
    int m_0;
    char m_segment[244];
    char m_248[10];
    short m_part;
    char m_260[56];
};

extern bool isSpeechPending __asm__("d_09cb3f5c");
extern char isNavCdSpeechOff __asm__("d_0987499f");
extern char isMuted __asm__("d_09cb88b1");
extern const char s_insertNavCd[] __asm__("s_09461188");

void startSpeech() __asm__("FUN_082a4740");
int say(int announcement, void *data) __asm__("FUN_082a6490");
void clearJob() __asm__("FUN_082b7f08");
int announceNavCd(unsigned int flags, short part) __asm__("FUN_082a65b0");

static inline void clearPending()
{
    isSpeechPending = false;
}

int announceNavCd(unsigned int flags, short part)
{
    int result = 0;
    SAnnouncementPlan plan;
    rgTrace(&traceInfo, s_insertNavCd);
    startSpeech();
    if (flags & 1) {
        if (!isNavCdSpeechOff) {
            char wasMuted = isMuted;
            isMuted = 0;
            memset(&plan, 0, sizeof(plan));
            plan.m_part = part;
            say(69, &plan);
            isMuted = wasMuted;
        }
        result = 1;
        clearPending();
        clearJob();
    }
    return result;
}
