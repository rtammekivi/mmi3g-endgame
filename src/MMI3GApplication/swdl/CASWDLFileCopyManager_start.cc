/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN14CASWDLFileCopyC1ERiS0_S0_=0x0864d49c _ZN17CSwdlStringVectorD1Ev=0x0860caa4 _ZN18CAGetFFSDataTargetC1Ev=0x086e6200 _ZN18CAGetFFSDataTargetD1Ev=0x086e6554 _ZN18CASWDLFileCopyInfoC1Ev=0x08640b4c _ZN18CASWDLFileCopyInfoD1Ev=0x0861fbf0 _ZN24CASWDLFileCopyInfoVectorC1Ev=0x08640d80 _ZN24CASWDLFileCopyInfoVectorD1Ev=0x08640ccc _ZN7CHBListI9CHBStringE5clearEv=0x0806e1c4 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _Znwj=0x0807e738 */
#include "CASWDLFileCopyManager.h"
#include "CASWDLFileCopyEvent.h"

extern const CHBString copyThreadName __asm__("d_09ce3628");
extern const CHBString checkThreadName __asm__("d_09ce3624");
extern const CHBString remountThreadName __asm__("d_09ce3620");

unsigned short startCopyThread(CASWDLFileCopy *&copy, const CASWDLFileCopyInfoVector &infos, int *const &stopping,
                               int *const &failed, const char *name) __asm__("FUN_086434c4");
unsigned short startCheckThread(CASWDLFileCopy *&copy, const char *name) __asm__("FUN_08643518");
unsigned short startRemountThread(CASWDLFileCopy *&copy, const char *name) __asm__("FUN_08643540");

void *operator new(unsigned size) throw();

extern const char sSourceFile[] __asm__("s_095b09e4");

void CASWDLFileCopyManager::addInstalledModules()
{
    const CASWDLInstalledModuleVector &modules = CASWDownloadCtrlDataContainer::instance()->fileCopyInfos()->modules();
    CSwdlStringVector names = deviceNames();
    for (int i = 0; i < modules.count(); i++) {
        const CASWDLInstalledModule &module = modules[i];
        if (names.indexOf(module.m_device) == -1) {
            CASWDLFileCopyInfo info;
            info.m_device = module.m_device.c_str();
            info.m_module = module.m_module.c_str();
            info.m_1ac = 3;
            info.m_14c = module.m_version.c_str();
            info.m_18 = module.m_version.c_str();
            info.m_1c = module.m_version.c_str();
            info.m_144 = installedVersion(CHBString(module.m_path.c_str()), module.m_isDirectory, CHBString(module.m_device.c_str()));
            info.m_hardware = module.m_hardware;
            info.m_isDirectory = module.m_isDirectory;
            readCompatibilityFile(CHBString(module.m_path.c_str()), info);
            m_infos->append(info);
        }
    }
}

int CASWDLFileCopyManager::startCopy(int isRetry)
{
    if (!m_infos)
        hbAssertFailed(1880, sSourceFile);
    if (m_copyThread != CSwdlNoThread)
        hbCancelThread(m_copyThread);
    if (m_checkThread != CSwdlNoThread)
        hbCancelThread(m_checkThread);
    if (m_remountThread != CSwdlNoThread)
        hbCancelThread(m_remountThread);
    CASWDLFileCopyInfoVector infos;
    m_copyInfos.clear();
    CAGetFFSDataTarget source;
    for (int i = 0; i < m_infos->count(); i++) {
        CASWDLFileCopyInfo &info = (*m_infos)[i];
        if (info.m_1ac == 0 && info.m_18c == 0 && info.m_140 == 0) {
            if (!info.m_184) {
                infos.append(info);
            } else {
                m_68 = 1;
                m_copyInfos.append(info);
            }
        }
    }
    if (m_copyInfos.count() == 0 && infos.count() == 0)
        return 0;
    subscribe();
    m_2c8 = 0;
    if (isRetry || infos.count() == 0) {
        m_64 = 1;
        m_remountIndex = 0;
        m_remountMode = 0;
        m_remounted.clear();
        if (m_2c4 != 0) {
            remountNext();
        } else {
            m_2c8 = 1;
            m_timer.start(10000, 1);
        }
    } else {
        if (preSpeechJob(infos)) {
            m_78 = 0;
            m_74 = 0;
            m_copy->m_finished = 0;
            m_copy->m_restart = 0;
            if ((m_copyThread = startCopyThread(m_copy, infos, &m_stopping, &m_78, copyThreadName.c_str())) == CSwdlNoThread)
                hbAssertFailed(1972, sSourceFile);
            if ((m_checkThread = startCheckThread(m_copy, checkThreadName.c_str())) == CSwdlNoThread)
                hbAssertFailed(1976, sSourceFile);
            if ((m_remountThread = startRemountThread(m_copy, remountThreadName.c_str())) == CSwdlNoThread)
                hbAssertFailed(1980, sSourceFile);
        }
    }
    m_70 = 1;
    return 1;
}

static inline CASWDLFileCopy *pointerOf(CASWDLFileCopy *const &copy)
{
    return copy;
}

int CASWDLFileCopyManager::start()
{
    if (!m_infos || m_infos->count() == 0)
        return 0;
    if (!m_copy) {
        m_copy = new CASWDLFileCopy(m_stopping, m_78, m_74);
        if (!pointerOf(m_copy))
            hbAssertFailed(713, sSourceFile);
    }
    remountTarget();
    for (int i = 0; i < m_infos->count(); i++) {
        if ((*m_infos)[i].m_1ac == 0) {
            m_64 = 0;
            m_68 = 0;
            if (!startCopy(0))
                return 0;
            return 1;
        }
    }
    return 0;
}
