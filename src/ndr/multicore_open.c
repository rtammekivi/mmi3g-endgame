/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-rerun-cse-after-loop -fweb */
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/slog.h>

extern int consoleFd __asm__("d_0809a918");
extern int consoleChar __asm__("d_080997e8");
extern int mcStop __asm__("d_0809a91c");
extern int mcOpenWarned __asm__("d_0809a924");
extern int mcRootWarned __asm__("d_0809a928");
unsigned mcNow(void) __asm__("FUN_0806f120");
const char *mcRoot(void) __asm__("FUN_0806d77c");
unsigned mcRootLen(void) __asm__("FUN_0806d794");
const char *mcName(void) __asm__("FUN_0806d858");
const char *aclineExec(const char *line, char key) __asm__("FUN_0806d5bc");
void multicoreLog(int module, int kind, const char *fmt, ...) __asm__("FUN_0806ee38");

const char *aclineCommand(char *cmd) __asm__("FUN_080898c8");
const char *aclineCommand(char *cmd)
{
    int line = 1;
    const char acline[] = "acline";
    const char ackey[] = "ackey";
    if (cmd == 0)
        return "No command specified";
    while (*cmd == ' ')
        cmd++;
    if (*cmd == 'x') {
        char *p = cmd + 1;
        while (*p == ' ')
            p++;
        if (strnicmp(p, acline, 6) == 0)
            cmd = p + 6;
        else if (strnicmp(p, ackey, 5) == 0) {
            cmd = p + 5;
            line = 0;
        }
    } else {
        if (strnicmp(cmd, acline, 6) == 0)
            cmd += 6;
        else if (strnicmp(cmd, ackey, 5) == 0) {
            cmd += 5;
            line = 0;
        }
    }
    while (*cmd == ' ')
        cmd++;
    {
        const char *r;
        if (line) {
            r = aclineExec(cmd, 0);
            multicoreLog(48, 2, "~BSS: acline '%s' -> '%s'\n", cmd, r ? r : "");
        } else {
            r = aclineExec(0, *cmd);
            multicoreLog(48, 2, "~BSS: ackey '%c' -> '%s'\n", *cmd, r ? r : "");
        }
        return r;
    }
}

int openConsole(unsigned until) __asm__("FUN_08089a24");
int openConsole(unsigned until)
{
    unsigned now = mcNow();
    const char *path = "/hbsystem/multicore/navi/dbglvl";
    char buf[64];
    const char *root = mcRoot();
    if (root != 0) {
        unsigned len = mcRootLen();
        if (len == 0 || len + 13 > 64) {
            if (mcRootWarned == 0) {
                slogf(10000, 4, "%s GNLoggerActive Opened file name root to big %s len =  %u", mcName(), root, len);
                mcRootWarned = 1;
            }
            return -1;
        }
        memcpy(buf, root, len);
        memcpy(buf + len, "/navi/dbglvl", 13);
        path = buf;
    }
    while (consoleFd < 0 && mcStop == 0 && until > now) {
        consoleFd = open(path, O_NONBLOCK, 0);
        if (consoleFd < 0) {
            consoleChar = 0;
            delay(100);
            if (mcOpenWarned == 0) {
                mcOpenWarned = 1;
                slogf(10000, 4, "%s Can not open multicored debug level %s", mcName(), path);
            }
            now = mcNow();
        } else {
            if (consoleFd > 255) {
                slogf(10000, 4, "%s open multicored debug level %s gives too large fd %d", mcName(), path, consoleFd);
                close(consoleFd);
                consoleFd = -1;
                delay(until - mcNow());
                return consoleFd;
            }
            slogf(10000, 4, "%s opened multicored debug level %s fd %d", mcName(), path, consoleFd);
            break;
        }
    }
    return consoleFd;
}
