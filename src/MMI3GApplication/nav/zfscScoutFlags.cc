/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

enum {
    SCOUT_RUNNING = 0x02,
    SCOUT_DONE = 0x04,
    SCOUT_EXTRA = 0x08,
    SCOUT_2 = 0x10,
    SCOUT_TMC = 0x80
};

extern const unsigned char scoutFlags[] __asm__("d_0945fc38");
extern int currentScout __asm__("d_09cb05d4");
extern const char s_scoutIsTmc[] __asm__("s_0946080c");
extern const char s_scoutIsExtra[] __asm__("s_09460834");
extern const char s_scoutIsBackground[] __asm__("s_09460848");
extern const char s_scoutDone[] __asm__("s_09460874");
extern const char s_scoutRunning[] __asm__("s_09460884");
extern const char s_scoutWay2Used[] __asm__("s_09460c4c");
extern const char s_scoutIsScout2[] __asm__("s_09460c60");

int zfsc_check_scout(int scout, const char *caller) __asm__("FUN_082a2d78");
int zfsc_scout_istmc(int scout) __asm__("FUN_082a2db4");
int zfsc_scout_isextra(int scout) __asm__("FUN_082a2e28");
int zfsc_scout_issct_bg(int scout) __asm__("FUN_082a2e64");
int zfsc_scout_done() __asm__("FUN_082a2f18");
int zfsc_scout_running() __asm__("FUN_082a2f58");
int zfsc_scout_issct2(int scout) __asm__("FUN_082a38fc");
int zfsc_scout_weg2used() __asm__("FUN_082a3894");

int zfsc_scout_istmc(int scout)
{
    if (!zfsc_check_scout(scout, s_scoutIsTmc))
        return 0;
    return (scoutFlags[scout] & SCOUT_TMC) != 0;
}

int zfsc_scout_isextra(int scout)
{
    if (!zfsc_check_scout(scout, s_scoutIsExtra))
        return 0;
    return (scoutFlags[scout] & SCOUT_EXTRA) != 0;
}

int zfsc_scout_issct_bg(int scout)
{
    if (!zfsc_check_scout(scout, s_scoutIsBackground))
        return 0;
    return (scoutFlags[scout] & (SCOUT_EXTRA | SCOUT_2)) != 0;
}

int zfsc_scout_done()
{
    if (!zfsc_check_scout(currentScout, s_scoutDone))
        return 0;
    return (scoutFlags[currentScout] & SCOUT_DONE) != 0;
}

int zfsc_scout_running()
{
    if (!zfsc_check_scout(currentScout, s_scoutRunning))
        return 0;
    return (scoutFlags[currentScout] & SCOUT_RUNNING) != 0;
}

int zfsc_scout_weg2used()
{
    if (!zfsc_check_scout(currentScout, s_scoutWay2Used))
        return 0;
    if (!(scoutFlags[currentScout] & (SCOUT_RUNNING | SCOUT_DONE)))
        return 0;
    return (scoutFlags[currentScout] & (SCOUT_EXTRA | SCOUT_2)) != 0;
}

int zfsc_scout_issct2(int scout)
{
    if (!zfsc_check_scout(scout, s_scoutIsScout2))
        return 0;
    return (scoutFlags[scout] & SCOUT_2) != 0;
}
