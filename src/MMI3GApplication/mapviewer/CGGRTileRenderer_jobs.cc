/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _Znwj=0x0807e738 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14SGGRLevelRangeC1Ev=0x092b2040 _ZN16CGGRTextureImageC1Eiii=0x092cf0a0 */
#include "CGGRTileRenderer.h"

extern const CHBTraceInfo traceDrawLayers __asm__("d_09d890a0");
extern const CHBTraceInfo traceCollectJobs __asm__("d_09d890ac");
extern const unsigned char noTexturePixels[] __asm__("d_09a0290c");

enum { GL_ALPHA = 0x1906, GL_UNSIGNED_BYTE = 0x1401 };

void CGGRTileJobHeap::reset(int capacity)
{
    if (m_capacity != capacity) {
        m_capacity = capacity;
        delete[] m_data;
        m_data = new CGGRTileJobPointer[m_capacity];
    }
    m_count = 0;
}

int CGGRTileJobHeap::parentOf(int index) const
{
    return index > 0 ? (index - 1) / 2 : -1;
}

void CGGRTileJobHeap::push(CGGRTileJobPointer job)
{
    if (m_count >= m_capacity)
        hbAssertFailed(129, fileCGGRTileRenderer);
    int index = m_count;
    while (index) {
        int parent = parentOf(index);
        if (!isEarlier(job, m_data[parent]))
            break;
        set(m_data[parent], index);
        index = parent;
    }
    set(job, index);
    m_count++;
}

int CGGRTileJobHeap::earlierChildOf(int index) const
{
    int child = firstChildOf(index);
    if (child >= m_count)
        return -1;
    int nextChild = child + 1;
    if (nextChild >= m_count)
        return child;
    return isEarlier(m_data[child], m_data[nextChild]) ? child : nextChild;
}

void CGGRTileJobHeap::pop()
{
    if (m_count <= 0)
        hbAssertFailed(152, fileCGGRTileRenderer);
    m_count--;
    int index = 0;
    for (;;) {
        int child = earlierChildOf(index);
        if (child == -1 || !isEarlier(m_data[child], m_data[m_count]))
            break;
        set(m_data[child], index);
        index = child;
    }
    set(m_data[m_count], index);
}

CGGRTextureImage *CGGRTileRenderer::noTexture()
{
    if (!m_noTexture) {
        m_noTexture = new CGGRTextureImage(1, 1, 1);
        m_noTexture->load(16, 1024, noTexturePixels, GL_ALPHA, GL_ALPHA, GL_UNSIGNED_BYTE);
    }
    return m_noTexture;
}

void CGGRTileRenderer::drawLayers(CGGRDrawContext *context)
{
    CHBTrace trace(&traceDrawLayers);
    CGGRLayerJob *layer = m_firstLayer;
    SGGRLevelRange levels;
    for (; layer; layer = layer->next()) {
        const SGGRLevelRange &range = layer->range();
        levels.m_minimum = minimum(levels.m_minimum, range.m_minimum);
        levels.m_maximum = maximum(levels.m_maximum, range.m_maximum);
    }
    for (context->m_level = levels.m_minimum; context->m_level <= levels.m_maximum; context->m_level++) {
        for (layer = m_firstLayer; layer; layer = layer->next()) {
            if (!layer->draw(context))
                return;
        }
    }
}

void CGGRTileRenderer::drawJobs(CGGRTileJob *job)
{
    if (!job)
        return;
    unsigned priority = job->priority();
    do {
        drawJob(job);
        job = job->next();
    } while (job && job->priority() == priority);
    if (job) {
        if (job->priority() <= priority)
            hbAssertFailed(590, fileCGGRTileRenderer);
        m_jobs.push(job);
    }
}

void CGGRTileRenderer::collectJobs()
{
    CHBTrace trace(&traceCollectJobs);
    unsigned count = m_tiles.count();
    m_jobs.reset(count);
    for (unsigned i = 0; i < count; i++) {
        CGGRTileJob *job = m_tiles[i]->m_jobs;
        if (job)
            m_jobs.push(job);
    }
}

void CGGRTileRenderer::collectJobs(CGGRTileJobList &jobs)
{
    CHBTrace trace(&traceCollectJobs);
    unsigned count = m_tiles.count();
    m_jobs.reset(count + jobs.count());
    for (unsigned i = 0; i < count; i++) {
        if (m_tiles[i]->m_isChanged) {
            CGGRTileJob *job = m_tiles[i]->m_changedJobs;
            if (job)
                m_jobs.push(job);
        }
    }
    for (int i = 0; i < jobs.count(); i++)
        m_jobs.push(jobs[i]);
}

void CGGRTileRenderer::drawNextJobs()
{
    m_firstLayer = 0;
    m_lastLayer = 0;
    CGGRTileJob *job = m_jobs.top();
    m_jobs.pop();
    if (!job) {
        hbAssertFailed(565, fileCGGRTileRenderer);
    }
    if (job) {
        unsigned priority = job->priority();
        drawJobs(job);
        while (!m_jobs.isEmpty() && m_jobs.top()->priority() == priority) {
            CGGRTileJob *next = m_jobs.top();
            m_jobs.pop();
            drawJobs(next);
        }
    }
}

void CGGRTileRenderer::setTiles(const CGGRTileList &tiles)
{
    m_tiles.clear();
    for (int i = 0; i < tiles.count(); i++) {
        if (tiles[i] && tiles[i]->m_isEmpty != 1)
            m_tiles.append(tiles[i]);
    }
}
