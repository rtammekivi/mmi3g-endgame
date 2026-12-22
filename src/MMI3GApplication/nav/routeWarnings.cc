/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/nav */
struct SWarningState {
    int m_0[6];
    int m_isOffroad;
    int m_28[3];
    int m_isActive;
};

extern char areAvoidsSpoken __asm__("d_0987498f");
extern char areFerriesSpoken __asm__("d_09874990");
extern char isTollSpoken __asm__("d_09874991");
extern char isBorderSpoken __asm__("d_09874992");
extern char isTunnelSpoken __asm__("d_09874993");
extern char isTrainSpoken __asm__("d_09874994");
extern char isSeasonSpoken __asm__("d_09874995");
extern char isUnpavedSpoken __asm__("d_09874996");
extern char isVignetteSpoken __asm__("d_09874997");
extern char isPermitSpoken __asm__("d_09874998");
extern char isAccessSpoken __asm__("d_09874999");
extern char isTimeSpoken __asm__("d_0987499a");
extern char isCarTrainSpoken __asm__("d_0987499b");
extern char isOffroadSpoken __asm__("d_0987499c");
extern SWarningState warningState __asm__("d_09cb7fe8");

void announceRouteFound() __asm__("FUN_082a6d0c");
void announceRouteChange() __asm__("FUN_082a6cf4");
void announceBorder() __asm__("FUN_082a6c94");
void announceToll() __asm__("FUN_082a6cac");
void announceVignette() __asm__("FUN_082a6c1c");
void announceSeason() __asm__("FUN_082a6c4c");
void announcePermit() __asm__("FUN_082a6bbc");
void announceRepeat() __asm__("FUN_082a4798");
void announceTunnel() __asm__("FUN_082a6c7c");
void announceTrain() __asm__("FUN_082a6c64");
void announceAvoids() __asm__("FUN_082a6cdc");
void announceFerries() __asm__("FUN_082a6cc4");
void announceUnpaved() __asm__("FUN_082a6c34");
void announceCarTrain() __asm__("FUN_082a6c04");
void announceOffroad() __asm__("FUN_082a6ba4");
void announceAccess() __asm__("FUN_082a6bec");
void announceTime() __asm__("FUN_082a6bd4");
void announceWarnings(int isGuiding, unsigned int *warnings) __asm__("FUN_082b3334");

static inline int areBoth(int first, int second)
{
    return first & second;
}

void announceWarnings(int isGuiding, unsigned int *warnings)
{
    if (!*warnings)
        return;
    if (areBoth(*warnings >> 1, !isGuiding))
        announceRouteFound();
    if (areBoth(*warnings >> 2, !isGuiding))
        announceRouteChange();
    if (isBorderSpoken && ((*warnings >> 6) & 1) && !isGuiding)
        announceBorder();
    if (isTollSpoken && ((*warnings >> 5) & 1) && !isGuiding)
        announceToll();
    if (isVignetteSpoken && ((*warnings >> 10) & 1) && !isGuiding)
        announceVignette();
    if (isSeasonSpoken && ((*warnings >> 8) & 1) && !isGuiding)
        announceSeason();
    if (isPermitSpoken && ((*warnings >> 16) & 1) && !isGuiding)
        announcePermit();
    if (areBoth(*warnings >> 17, !isGuiding))
        announceRepeat();
    if (isTunnelSpoken && ((*warnings >> 7) & 1) && !isGuiding)
        announceTunnel();
    if (isTrainSpoken && ((*warnings >> 12) & 1) && !isGuiding)
        announceTrain();
    if (areAvoidsSpoken && ((*warnings >> 3) & 1) && !isGuiding)
        announceAvoids();
    if (areFerriesSpoken && ((*warnings >> 4) & 1) && !isGuiding)
        announceFerries();
    if (isUnpavedSpoken && ((*warnings >> 9) & 1) && !isGuiding)
        announceUnpaved();
    if (isCarTrainSpoken && ((*warnings >> 11) & 1) && !isGuiding)
        announceCarTrain();
    if (isOffroadSpoken && (((*warnings >> 30) & 1) || (int)*warnings < 0)) {
        announceOffroad();
        warningState.m_isOffroad = 1;
        warningState.m_isActive = 1;
    }
    if (isAccessSpoken && ((*warnings >> 20) & 1) && !isGuiding)
        announceAccess();
    if (isTimeSpoken && ((*warnings >> 21) & 1) && !isGuiding)
        announceTime();
    *warnings = 1;
}
