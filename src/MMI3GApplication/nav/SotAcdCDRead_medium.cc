/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/nav */
#include "SotAcdCDRead.h"

struct SCdDirectory;
struct SCdIterator;

extern SCdDirectory cdRoot __asm__("d_09d76478");
extern SCdIterator cdIterator __asm__("d_09d76444");
extern const char s_readError[] __asm__("s_09928af4");
extern const char s_unexpectedState[] __asm__("s_09928b20");
extern const char s_nullPointer[] __asm__("s_09928b48");
extern const char s_noRoot[] __asm__("s_09928bc0");
extern const char s_iteratorFailed[] __asm__("s_09928c00");

int getMessageState(int type, int *state) __asm__("FUN_08e8bcc0");
int openCdRoot(SCdDirectory *root) __asm__("FUN_08e8bf1c");
int initCdIterator(SCdIterator *iterator, SCdDirectory *root) __asm__("FUN_08e8c9e4");

int SotAcdCDRead::pollJob()
{
    int error;
    int state = getMessageState(5, &error);
    switch (state) {
    case 4:
        return JobDone;
    case 5:
        sotTrace(&sotError, s_readError, error);
        return Failed;
    case 1:
    case 2:
    case 3:
        return JobRunning;
    case 0:
        return Idle;
    default:
        sotTrace(&sotError, s_unexpectedState, state);
        return Failed;
    }
}

int SotAcdCDRead::openMedium()
{
    if (!m_config) {
        sotTrace(&sotError, s_nullPointer, 934);
        return 0;
    }
    if (m_config->isReady() || m_config->isForeign()) {
        if (openCdRoot(&cdRoot)) {
            sotTrace(&sotError, s_noRoot);
            return 0;
        }
        if (initCdIterator(&cdIterator, &cdRoot)) {
            sotTrace(&sotError, s_iteratorFailed);
            return 0;
        }
    }
    return 1;
}
