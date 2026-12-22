/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 */
#include "CBrowserMediaMgr.h"

extern const char sourceFile[] __asm__("s_09657dd8");
extern const char textEmpty[] __asm__("d_09657b8c");
extern const CHBTraceInfo traceMountPathByMediumType __asm__("d_09cfc968");
extern const char msgMountPath[] __asm__("s_09657ca8");
extern const char msgNoMountPath[] __asm__("s_09657ce4");

CHBString CBrowserMediaMgr::mountPathByMediumType(int type)
{
    CHBTrace trace(&traceMountPathByMediumType);
    const CBrowserMediumList &media = m_media;
    for (int i = 0; i < media.count(); i++) {
        const CBrowserMedium &medium = media[i];
        if (medium.type() == type) {
            if (trace.isEnabled(64))
                trace.debug(msgMountPath, type, medium.mountPath().c_str());
            return medium.mountPath();
        }
    }
    trace.info(msgNoMountPath, type);
    return CHBString(textEmpty);
}

extern const CHBTraceInfo traceMediumIdByMountPath __asm__("d_09cfc974");
extern const char msgIdByMountPath[] __asm__("s_09657d18");
extern const char msgNoIdByMountPath[] __asm__("s_09657d4c");

int CBrowserMediaMgr::mediumIdByMountPath(CHBString mountPath)
{
    CHBTrace trace(&traceMediumIdByMountPath);
    const CBrowserMediumList &media = m_media;
    for (int i = 0; i < media.count(); i++) {
        const CBrowserMedium &medium = media[i];
        if (mountPath.find(medium.mountPathFilter()) != mountPath.end()) {
            if (trace.isEnabled(64))
                trace.debug(msgIdByMountPath, mountPath.c_str(), medium.id());
            return medium.id();
        }
    }
    if (trace.isEnabled(64))
        trace.debug(msgNoIdByMountPath, mountPath.c_str());
    return -1;
}

extern const CHBTraceInfo traceMediumIdByMediumType __asm__("d_09cfc980");
extern const char msgIdByMediumType[] __asm__("s_09657d7c");
extern const char msgNoIdByMediumType[] __asm__("s_09657dac");

int CBrowserMediaMgr::mediumIdByMediumType(int type)
{
    CHBTrace trace(&traceMediumIdByMediumType);
    const CBrowserMediumList &media = m_media;
    for (int i = 0; i < media.count(); i++) {
        const CBrowserMedium &medium = media[i];
        if (medium.type() == type) {
            if (trace.isEnabled(64))
                trace.debug(msgIdByMediumType, type, medium.id());
            return medium.id();
        }
    }
    if (trace.isEnabled(64))
        trace.debug(msgNoIdByMediumType, type);
    return -1;
}

extern const CHBTraceInfo traceMediumIndex __asm__("d_09cfc9a4");

int CBrowserMediaMgr::mediumIndex(int id)
{
    CHBTrace trace(&traceMediumIndex);
    const CBrowserMediumList &media = m_media;
    if (media.count() <= 0)
        hbAssertFailed(128, sourceFile);
    for (int i = 0; i < media.count(); i++) {
        if (media[i].id() == id)
            return i;
    }
    return -1;
}
