/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c strlen=0x0804cc08 strcpy=0x08048cd0 memset=0x0804b7cc spawnp=0x0804c1dc waitpid=0x08048e74 strerror=0x080491bc __get_errno_ptr=0x0804acc0 __movstrSI12_i4=0x0804d180 */
#include "CHBTrace.h"

extern "C" {
unsigned strlen(const char *text);
char *strcpy(char *to, const char *from);
void *memset(void *data, int value, unsigned size);
int spawnp(const char *file, int count, const int *files, const struct SpawnAttributes *attributes, const char *const *arguments, const char *const *environment);
int waitpid(int process, int *status, int options);
const char *strerror(int error);
int *__get_errno_ptr();
}

struct SpawnAttributes {
    unsigned m_flags;
    int m_4[21];
};

struct SpawnFiles {
    int m_files[3];
};

enum { SPAWN_NOZOMBIE = 0x2000, WAIT_NO_HANG = 1, COMMAND_SIZE = 0xf000 };

int executeCommand(const char *command) __asm__("FUN_085d08d4");

extern const CHBTraceInfo traceSystem __asm__("d_09ce1780");
extern const SpawnFiles standardFiles __asm__("s_0958b75c");
extern const char sCommandLength[] __asm__("s_0958b738");
extern const char sCommandEmpty[] __asm__("s_0958b768");
extern const char sShell[] __asm__("s_0958b778");
extern const char sShellOption[] __asm__("s_0958b77c");
extern const char sExecute[] __asm__("s_0958b780");
extern const char sSpawnError[] __asm__("s_0958b79c");
extern const char sWaitError[] __asm__("s_0958b7bc");

int executeCommand(const char *command)
{
    short error = 0;
    CHBTrace trace(&traceSystem);
    unsigned length = strlen(command);
    if (length == 0 || length >= COMMAND_SIZE) {
        trace.error(sCommandLength);
        return -1;
    }
    char text[COMMAND_SIZE];
    SpawnFiles files = standardFiles;
    const char *arguments[4];
    SpawnAttributes attributes;
    memset(&attributes, 0, sizeof attributes);
    strcpy(text, command);
    if (text[length - 1] == '&') {
        if ((int)(length - 1) <= 0) {
            trace.error(sCommandEmpty);
            return -1;
        }
        attributes.m_flags = SPAWN_NOZOMBIE;
        text[length - 1] = 0;
    }
    memset(arguments, 0, sizeof arguments);
    arguments[0] = sShell;
    arguments[1] = sShellOption;
    arguments[2] = command;
    arguments[3] = 0;
    trace.info(sExecute, sShell, sShellOption, command);
    int process = spawnp(arguments[0], 3, files.m_files, &attributes, arguments, 0);
    if (process < 0) {
        error = *__get_errno_ptr();
        trace.error(sSpawnError, error, strerror(error));
        return -1;
    }
    int result = waitpid(process, 0, WAIT_NO_HANG);
    if (result == -1) {
        error = *__get_errno_ptr();
        trace.error(sWaitError, result, error, strerror(error));
    }
    return 0;
}
