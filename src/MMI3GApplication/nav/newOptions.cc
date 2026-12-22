/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
/* asmtree-syms: memcpy=0x08049910 _ZN12CRouteOptionC1Ev=0x0829b1e0 _ZN12CRouteOptionD1Ev=0x0829b0ec */
#include "rgTrace.h"

extern "C" void *memcpy(void *d, const void *s, unsigned int n);

struct SProfile {
    int m_0;
    signed char m_dynaps;
};

class CRouteOption {
public:
    CRouteOption();
    ~CRouteOption();

    int write(SProfile *profile) __asm__("FUN_0829b140");
    void trace(const char *name) const __asm__("FUN_0829b2c8");
    int isDifferent(const CRouteOption &other) const __asm__("FUN_0829b25c");
    int isCurrent(int counter) const __asm__("FUN_0829b48c");
    void setDynaps(int level) __asm__("FUN_0829b290");
    SProfile *profile() const __asm__("FUN_0829b24c");

    int m_0[7];
};

extern const char s_old[] __asm__("s_0945e354");
extern const char s_new[] __asm__("s_0945e35c");
extern const char s_unchanged[] __asm__("s_0945e364");
extern const char s_mainloop[] __asm__("s_0945e394");
extern const char s_noJob[] __asm__("s_0945e3a0");
extern const char s_checkWay[] __asm__("s_0945e3c0");
extern const char s_break[] __asm__("s_0945e3d4");

int optimizerState() __asm__("FUN_0829d5f4");
CRouteOption *currentProfile() __asm__("FUN_0829b208");
int changeCounter(int profile) __asm__("FUN_08ed36ec");
void setDynaps(const char *cause, int level) __asm__("FUN_082b1e10");
int databaseJob() __asm__("FUN_08ebcbd4");
void setOptimizerState(const char *cause, int state) __asm__("FUN_0829e0e0");
void stopDatabase() __asm__("FUN_082b6ce0");
int breakJob() __asm__("FUN_08ebca54");
void checkNewOptions() __asm__("FUN_0829e2ec");

void checkNewOptions()
{
    if (optimizerState() <= 5)
        return;
    if (currentProfile()->isCurrent(changeCounter(-1)))
        return;
    int isChanged = 0;
    int isReduced = 0;
    CRouteOption option;
    if (option.write((SProfile *)-2)) {
        currentProfile()->trace(s_old);
        option.trace(s_new);
        if (currentProfile()->isDifferent(option)) {
            if (!currentProfile()->profile()->m_dynaps && option.profile()->m_dynaps == 2) {
                currentProfile()->setDynaps(2);
                if (currentProfile()->isDifferent(option))
                    isChanged = 1;
                else
                    isReduced = 1;
            } else {
                isChanged = 1;
            }
        } else {
            rgTrace(&traceInfo, s_unchanged);
            memcpy(currentProfile(), &option, sizeof(option));
            return;
        }
        memcpy(currentProfile(), &option, sizeof(option));
        setDynaps(s_mainloop, currentProfile()->profile()->m_dynaps);
    }
    if (databaseJob() != 53 && !isReduced) {
        rgTrace(&traceInfo, s_noJob);
        isChanged = 1;
    }
    if (isChanged) {
        setOptimizerState(s_checkWay, 0);
        if (databaseJob() == 53) {
            rgTrace(&traceInfo, s_break);
            stopDatabase();
            breakJob();
        }
    }
}
