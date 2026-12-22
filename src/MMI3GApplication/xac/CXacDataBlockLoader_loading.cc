/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fomit-frame-pointer -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra -Isrc/MMI3GApplication/xac */
/* asmtree-syms: _ZN13CXacDataBlockC1EP6CXacDbiP22CHeapObjectBasePointerit=0x08cf4568 _ZN14CBlockIteratorC1EPKvj=0x080b625e */
#include "CXacDb.h"
#include "CBlockIterator.h"

extern const CGnTraceContext traceLoadObject __asm__("d_0982cd70");
extern const char s_isRead[] __asm__("s_0982cbc8");
extern const char s_readFailed[] __asm__("s_0982cbcc");
extern const char s_noFileSize[] __asm__("s_0982cbf0");
extern const char s_empty[] __asm__("s_0982cc3c");
extern const char s_hasSize[] __asm__("s_0982cc40");
extern const char s_suspiciousSize[] __asm__("s_0982cc4c");
extern const char s_allocationFailed[] __asm__("s_0982cca4");
extern const char s_noMemory[] __asm__("s_0982ccd8");
extern const char s_block[] __asm__("s_0982ccf0");
extern const char s_waitFailed[] __asm__("s_0982ccf4");
extern const char s_startFailed[] __asm__("s_0982cd38");

Bool CXacDataBlockLoader::loadObject(CHeapObjectBasePointer *const pointer, void *context)
{
    CGnTraceScope trace(&traceLoadObject);
    Bool isLoaded = false;
    if (m_size < 0) {
        if (m_subType == XacMultiBlockNames || m_subType == XacMultiLayer1) {
            m_size = m_database->getFileLoader()->getSize(m_fileName);
        } else {
            char header[20];
            isLoaded = CXacFileJob::readFromFile(m_database->getFileLoader(), m_database->getManagement(), m_fileName,
                                                 sizeof(header), m_offset, header);
            if (isLoaded) {
                CBlockIterator iterator(header + 16, 0);
                m_size = iterator.readUInt32() + 20;
            } else {
                GN_ASSERT(&traceLoadObject, GnError, 51, s_isRead, (s_readFailed));
            }
        }
    }
    if (m_size <= 0) {
        GN_TRACE(&traceLoadObject, GnError, (s_noFileSize, m_subType, m_fileName, m_offset));
        if (m_size <= 0)
            GN_ASSERT(&traceLoadObject, GnError, 59, s_hasSize, (s_empty));
        return false;
    }
    if (m_size > 5000000) {
        GN_TRACE(&traceLoadObject, GnError, (s_suspiciousSize, m_size, m_subType, m_fileName, m_offset));
        return false;
    }
    CXacDataBlock *block =
        new (m_database->getManagement(), m_size + CXacDataBlock::getAdditionalSize(m_featureAmount, m_subType))
            CXacDataBlock(m_database, m_subType, pointer, m_size, m_featureAmount);
    if (!block) {
        GN_TRACE(&traceLoadObject, GnError, (s_allocationFailed, m_size));
        GN_ASSERT(&traceLoadObject, GnError, 78, s_block, (s_noMemory));
        return false;
    }
    GN_DISABLED_TRACE(&traceLoadObject);
    block->addReference();
    CHeapJobBase *job = CXacFileJob::create(m_database->getFileLoader(), m_fileName, m_offset, m_size,
                                            block->getData());
    if (job)
        isLoaded = pointer->startLoading(job, m_database->getManagement(), block);
    if (isLoaded) {
        isLoaded = pointer->waitForLoading(m_database->getManagement());
        pointer->lock();
        if (!isLoaded)
            GN_TRACE(&traceLoadObject, GnError, (s_waitFailed));
    } else {
        GN_TRACE(&traceLoadObject, GnError, (s_startFailed));
        block->release();
    }
    return isLoaded;
}
