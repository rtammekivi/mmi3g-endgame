/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN16CSceneryIteratorC2Ev=0x093c2dd0 _ZN16CSceneryIteratorD2Ev=0x093c2ddc _ZTV21CAtlasSceneryIterator=0x099f2204 _ZN21CAtlasSceneryIteratorC1EPK22SAtlasSceneryContainer=0x09247328 _ZN21CAtlasSceneryIteratorD1Ev=0x09247374 _ZN21CAtlasSceneryIteratorD0Ev=0x0924739c */
#include "CAtlasSceneryIterator.h"

typedef __SIZE_TYPE__ size_t;
void *operator new(size_t size) throw();

extern const CGnTraceContext traceCreate __asm__("d_099f2844");
extern const char s_iteratorNotNull[] __asm__("s_099f2488");
extern const char s_canNotInstantiate[] __asm__("s_099f249c");

CAtlasSceneryIterator::CAtlasSceneryIterator(const SAtlasSceneryContainer *container)
    : m_container(container), m_model(-1), m_scenery(0, 0), m_objectIndex(0), m_object(0, 0), m_primitiveIndex(0),
      m_primitive(0, 0), m_materialIndex(0), m_material(0, 0)
{
    CGnTraceNull trace;
}

CAtlasSceneryIterator::~CAtlasSceneryIterator()
{
    CGnTraceNull trace;
    m_model = -1;
    m_objectIndex = 0;
    m_primitiveIndex = 0;
    m_materialIndex = 0;
}

bool CAtlasSceneryIterator::create(const SAtlasSceneryContainer *container, int model,
                                   const CAtlasSceneryPointer &object, CAtlasSceneryIterator *&iterator)
{
    iterator = new CAtlasSceneryIterator(container);
    if (!iterator) {
        GN_LIGHT_ASSERT(iterator, &traceCreate, GnError, 91, s_iteratorNotNull, (s_canNotInstantiate));
        return false;
    }
    iterator->m_model = model;
    iterator->m_scenery = object;
    return true;
}
