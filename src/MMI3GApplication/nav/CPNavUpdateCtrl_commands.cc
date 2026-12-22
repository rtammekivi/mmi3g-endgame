/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -fno-optimize-sibling-calls -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/nav */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN14CNavStringListC1Ev=0x080642b0 _ZN14CNavStringListD1Ev=0x0804d4b0 _ZN16CPacketSelectionC1Ev=0x08607c94 _ZN16CPacketSelectionD1Ev=0x08607c60 _ZN10CMediaListC1Ev=0x083d0758 _ZN10CMediaListC1ERKS_=0x084681fc _ZN10CMediaListD1Ev=0x083d093c */
#include "CPNavUpdateCtrl.h"

struct SDebugCommand;
struct SDebugArgument {
    int m_0[4];
};

void readArgument(const SDebugCommand *command, const SDebugArgument *argument, CHBString *value)
    __asm__("FUN_0807c09c");
void terminatePath(CHBString &path) __asm__("FUN_0858aab0");

extern const SDebugCommand finalizeCommand __asm__("d_09ce0cac");
extern const SDebugArgument finalizeName __asm__("d_09ce0c9c");
extern const SDebugArgument finalizePath __asm__("d_09ce0c8c");
extern const SDebugCommand checkCommand __asm__("d_09ce0d40");
extern const SDebugArgument checkFirstName __asm__("d_09ce0d30");
extern const SDebugArgument checkSecondName __asm__("d_09ce0d10");
extern const SDebugArgument checkFirstPath __asm__("d_09ce0d20");
extern const SDebugArgument checkSecondPath __asm__("d_09ce0d00");
extern const CHBString navComponent __asm__("d_09ce0c4c");
extern int isAnswerSuppressed __asm__("d_09a37a7c");
extern CPNavUpdateCtrl *updateCtrl __asm__("d_09a37a80");

int finalizeUpdate() __asm__("FUN_0858b65c");
int finalizeUpdate()
{
    if (updateCtrl != 0) {
        isAnswerSuppressed = 1;
        CPacketSelection selection;
        selection.m_component = CHBString(navComponent);
        CHBString name;
        CHBString path;
        readArgument(&finalizeCommand, &finalizeName, &name);
        readArgument(&finalizeCommand, &finalizePath, &path);
        terminatePath(path);
        selection.m_names.append(name);
        selection.m_paths.append(path);
        updateCtrl->onFinalizeUpdate(selection, 2);
    }
    return 1;
}

int checkUpdate() __asm__("FUN_0858b748");
int checkUpdate()
{
    if (updateCtrl != 0) {
        isAnswerSuppressed = 1;
        CPacketSelection selection;
        selection.m_component = CHBString(navComponent);
        CHBString firstName;
        CHBString secondName;
        CHBString firstDevice;
        CHBString firstPath;
        CHBString secondPath;
        CHBString secondDevice;
        readArgument(&checkCommand, &checkFirstName, &firstName);
        readArgument(&checkCommand, &checkSecondName, &secondName);
        readArgument(&checkCommand, &checkFirstPath, &firstPath);
        readArgument(&checkCommand, &checkSecondPath, &secondPath);
        terminatePath(firstPath);
        terminatePath(secondPath);
        CNavStringList paths;
        if (firstName.length() != 0) {
            selection.m_names.append(firstName);
            selection.m_paths.append(firstPath);
        }
        if (secondName.length() != 0) {
            selection.m_names.append(secondName);
            selection.m_paths.append(secondPath);
        }
        if (selection.m_names.count() != 0)
            updateCtrl->onCheckUpdate(selection, 2);
    }
    return 1;
}

int prepareUpdate() __asm__("FUN_0858ab28");
int prepareUpdate()
{
    isAnswerSuppressed = 1;
    if (updateCtrl != 0)
        updateCtrl->onPrepareUpdate(navComponent, 2);
    return 1;
}
