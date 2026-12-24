/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV8CGGRTile=0x09a06b5c _ZN8CGGRTileD1Ev=0x092cf6bc _ZN8CGGRTileD0Ev=0x092cf51c _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZdaPv=0x0807e79c _ZN12CGGRTileDataD1Ev=0x0925a654 _ZN13CGGRStripListD1Ev=0x092f314c */
#include "CGGRTile.h"
#include "CHBString.h"

void hbSyslog(int code, int severity, const char *format, ...) __asm__("FUN_08082e60");
int hbPrintf(const char *format, ...) __asm__("FUN_08048fc4");

extern const char textNotInitialized[] __asm__("s_09a06c80");
extern const char textDestructor[] __asm__("s_09a06cb0");
extern const char textErrorReturned[] __asm__("s_09a06cc4");
extern const char textLine[] __asm__("d_09a06ce8");

CGGRTile::~CGGRTile()
{
    if (!m_isPrepared) {
        hbPrintf(textNotInitialized, this);
        CHBString text;
        text.format(textErrorReturned, fileCGGRTile, 129, textDestructor);
        hbSyslog(0, 1, text.c_str());
        hbPrintf(textLine, text.c_str());
    }
    if (!m_isPrepared)
        hbAssertFailed(131, fileCGGRTile);
    releaseJobs();
    CGGRTileJob *job = m_changedJobs;
    while (job) {
        CGGRTileJob *next = job->next();
        delete job;
        job = next;
    }
    if (m_lineVertices)
        operator delete(m_lineVertices);
    if (m_firstVertex)
        operator delete(m_firstVertex);
    delete[] m_indices;
    releaseBuffers();
    delete m_texturedList;
    m_texturedList = 0;
    delete m_plainList;
    m_plainList = 0;
}

void CGGRTile::loadBuffers(SGGRDrawContext *context)
{
    if (m_texturedList) {
        unsigned count = m_texturedList->size() / 4;
        context->m_graphics->beginList(m_texturedList);
        context->m_device->m_mutex.lock();
        loadTexturedData();
        m_plainBuffer = context->m_graphics->endList();
        context->m_device->m_mutex.unlock();
        delete m_texturedList;
        m_texturedList = 0;
        for (CGGRTileJob *job = m_changedJobs; job; job = job->next()) {
            if (job->pass() == 1)
                job->setTexturedOffset(count);
        }
    }
    if (m_plainList) {
        unsigned count = m_plainList->size() / 16;
        context->m_graphics->beginList(m_plainList);
        context->m_device->m_mutex.lock();
        loadPlainData();
        m_texturedBuffer = context->m_graphics->endList();
        context->m_device->m_mutex.unlock();
        delete m_plainList;
        m_plainList = 0;
        for (CGGRTileJob *job = m_changedJobs; job; job = job->next()) {
            if (!job->pass())
                job->setPlainOffset(count);
        }
    }
}
