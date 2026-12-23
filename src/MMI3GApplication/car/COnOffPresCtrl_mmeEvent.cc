/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c unlink=0x0804b1e4 __get_errno_ptr=0x0804acc0 */
#include "COnOffPresCtrl.h"

extern const CHBTraceInfo tiMmeEvent __asm__("d_09d01c44");
extern const char sRestartMmeDone[] __asm__("s_096a7d94");
extern const char sRestartMmeFailed[] __asm__("s_096a7ddc");
extern const char sPersistenceDone[] __asm__("s_096a7e1c");
extern const char sPlayerIsNull[] __asm__("s_096a7e54");
extern const char sDatabaseStored[] __asm__("s_096a7e84");
extern const char sDbDeleteFlag[] __asm__("s_096a7ec4");
extern const char sDeleteFlagFailed[] __asm__("s_096a7ee8");
extern const char sDatabaseNotStored[] __asm__("s_096a7f24");

extern "C" int unlink(const char *path);
extern "C" int *__get_errno_ptr();

struct SPlayerStates {
    char pad[36];
    int restartState;
    int backupState;
    int restartOk;
    int backupOk;
};

struct CPlayer {
    char pad[64];
    SPlayerStates states;
};

void COnOffPresCtrl::processMmeEvent(const SOnOffEvent *e)
{
    CHBTrace t(&tiMmeEvent);
    int state;
    int ok = 0;
    unsigned id = e->id;
    int type = e->type;
    if (id == 0x80000000) {
        if (type == 0x200) {
            if (player) {
                const SPlayerStates &s = player->states;
                state = s.restartState;
                const int &ref = s.restartOk;
                ok = ref;
            }
            if (state == 2) {
                if (ok)
                    t.info(sRestartMmeDone);
            }
        }
        if (!ok)
            t.error(sRestartMmeFailed);
    }
    if (e->id == 0x80000001) {
        t.info(sPersistenceDone);
        bool stored;
        if (player) {
            const SPlayerStates &s = player->states;
            int state = s.backupState;
            const int &ref = s.backupOk;
            int ok = ref;
            stored = false;
            if (state == 2) {
                if (ok)
                    stored = true;
            }
        } else {
            t.warning(sPlayerIsNull);
            stored = false;
        }
        if (stored) {
            t.warning(sDatabaseStored);
            if (unlink(sDbDeleteFlag) != 0)
                t.error(sDeleteFlagFailed, *__get_errno_ptr());
        } else {
            t.error(sDatabaseNotStored);
        }
        handlePersistenceDone(1);
    }
}
