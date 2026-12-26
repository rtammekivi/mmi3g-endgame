/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN12CGHeapObjectD2Ev=0x080b6b00 _ZN15CGHeapReferenceD1Ev=0x08cc48ec _ZN19CAtlasSurfaceModuleC1EiRK15CGHeapReference=0x08ca708c _ZN19CAtlasSurfaceModuleD0Ev=0x08ca6f18 _ZN19CAtlasSurfaceModuleD1Ev=0x08ca6fd8 _ZN23CAtlasSoarTerrainModuleC1EiRK15CGHeapReference=0x08ca6930 _ZTV19CAtlasSurfaceModule=0x09815c28 _ZN15CGHeapReferenceC1ERKS_=0x08cc4888 _ZN18CAtlasSurfaceLevelC1E15CGHeapReferenceii=0x08ca73ec */
#include "../hb/CGHydraContainerServer.h"
#include "atlasHeapObjects.h"

extern const CGTraceInfo destroyLevelsInfo __asm__("d_0981612c");
extern const CGTraceInfo destroyInfo __asm__("d_09816144");
extern const CGTraceInfo createInfo __asm__("d_09816150");
extern const CGTraceInfo createTerrainInfo __asm__("d_09815c1c");
extern const char falseCondition[] __asm__("s_09815db8");
extern const char missingLevelText[] __asm__("s_09815dc0");
extern const char destroyErrorText[] __asm__("s_09816070");
extern const char levelErrorText[] __asm__("s_098160d8");
extern const char createErrorText[] __asm__("s_098160f8");
extern const char terrainErrorText[] __asm__("s_09815bd8");

int CAtlasSoarTerrainModule::create(int owner, const CGHeapReference &source, CAtlasModuleSlot &slot)
{
    CGTraceScope scope(&createTerrainInfo);
    CAtlasSoarTerrainModule *module = new (owner, 0) CAtlasSoarTerrainModule(owner, source);
    int isCreated = module != 0;
    if (isCreated) {
        isCreated = module->loadServiceContainer();
        if (!isCreated)
            delete module;
        else
            slot.set(module);
    } else {
        CGTRACE(CGTRACE_WARNING, &createTerrainInfo, (terrainErrorText));
    }
    return isCreated;
}

int CAtlasSurfaceModule::destroySurfaceLevels()
{
    const CGTraceInfo *info = &destroyLevelsInfo;
    CGTraceScope scope(info);
    int isDestroyed = 1;
    for (unsigned i = m_capacity; i < SLOTS; i++) {
        if (m_slots[i].isUsed()) {
            m_slots[i].clear();
        } else {
            CGCHECK(2, info, 211, falseCondition, (missingLevelText));
            isDestroyed = 0;
        }
    }
    return isDestroyed;
}

int CAtlasSurfaceModule::createSurfaceLevels()
{
    CGHydraScope scope;
    if (isFull())
        return 0;
    if (m_capacity >= SLOTS)
        return 0;
    CGHeapReference self(this);
    for (unsigned char i = m_capacity; i < SLOTS; i++) {
        CAtlasSurfaceLevel *level = new (m_owner, 0) CAtlasSurfaceLevel(self, m_owner, i);
        if (!level)
            return 0;
        m_slots[i].set(level);
    }
    return 1;
}

int CAtlasSurfaceModule::loadContainer(int a, int b, long long key)
{
    CGHydraScope scope;
    return m_source.get()->load(a, b, key);
}

CAtlasSurfaceModule::~CAtlasSurfaceModule()
{
    CGTraceScope scope(&destroyInfo);
    if (!destroySurfaceLevels())
        CGCHECK(2, &destroyInfo, 153, falseCondition, (destroyErrorText));
}

int CAtlasSurfaceModule::create(int owner, const CGHeapReference &source, CAtlasModuleSlot &slot)
{
    CGTraceScope scope(&createInfo);
    CAtlasSurfaceModule *module = new (owner, 0) CAtlasSurfaceModule(owner, source);
    int isCreated = module != 0;
    if (isCreated) {
        isCreated = module->loadServiceContainer();
        if (!isCreated) {
            delete module;
        } else {
            isCreated = module->createSurfaceLevels();
            if (!isCreated)
                CGCHECK(2, &createInfo, 109, falseCondition, (levelErrorText));
            else
                slot.set(module);
        }
    } else {
        CGTRACE(CGTRACE_WARNING, &createInfo, (createErrorText));
    }
    return isCreated;
}
