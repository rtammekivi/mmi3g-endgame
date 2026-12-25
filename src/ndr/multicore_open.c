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
