/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
/* asmtree-syms: stricmp=0x0804a764 */
struct STraceChannel;

typedef const char *(*NavMenu)(int key);

extern STraceChannel controllerTrace __asm__("d_09a5b6a4");
extern NavMenu currentMenu __asm__("d_09a5c414");
extern char menuText[] __asm__("d_09a5c3d4");
extern const char s_info[] __asm__("s_0992ad14");
extern const char s_softReset[] __asm__("s_0992ad18");
extern const char s_softResetReason[] __asm__("s_0992ad20");
extern const char s_unknown[] __asm__("s_0992ad40");
extern const char s_restart[] __asm__("s_0992ad44");
extern const char s_restartReason[] __asm__("s_0992ad50");
extern const char s_requestSent[] __asm__("s_0992ad64");
extern const char s_gpsReset[] __asm__("s_0992ad74");
extern const char s_notHandled[] __asm__("s_0992ad7c");
extern const char s_gpsResetTrace[] __asm__("s_0992ad84");
extern const char s_gpsResetReason[] __asm__("s_0992adf8");
extern const char s_gpsResetDone[] __asm__("s_0992ae08");

extern "C" int stricmp(const char *a, const char *b);
void controllerLog(STraceChannel *channel, const char *format, ...) __asm__("FUN_08e832b0");
void resetSystem(const char *reason) __asm__("FUN_08e8b9ec");
void requestRestart(const char *reason) __asm__("FUN_08ec9310");
void resetGps(const char *reason, int mode, int minimumTime) __asm__("FUN_08eca1d0");

const char *versionMenu(int key) __asm__("FUN_08f4c0a4");
const char *handleNavCommand(const char *command, int key) __asm__("FUN_08f4c6e4");

const char *handleNavCommand(const char *command, int key)
{
    const char *result;
    if (command) {
        currentMenu = 0;
        menuText[0] = 0;
        if (!stricmp(command + 1, s_info)) {
            currentMenu = versionMenu;
            result = currentMenu('3');
        } else if (!stricmp(command + 1, s_softReset)) {
            resetSystem(s_softResetReason);
            result = s_unknown;
        } else if (!stricmp(command + 1, s_restart)) {
            requestRestart(s_restartReason);
            result = s_requestSent;
        } else if (!stricmp(command + 1, s_gpsReset)) {
            controllerLog(&controllerTrace, s_gpsResetTrace, -1, 476);
            resetGps(s_gpsResetReason, 2, 0);
            result = s_gpsResetDone;
        } else {
            result = s_notHandled;
        }
    } else if (currentMenu) {
        result = currentMenu(key);
    } else {
        result = 0;
    }
    return result;
}
