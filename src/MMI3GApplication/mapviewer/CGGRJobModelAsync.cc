/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znwj=0x0807e738 _ZdlPv=0x0807e414 _ZN9CGGRImageD1Ev=0x092f3bc8 _ZN11CGGRJobBaseD2Ev=0x092f2fa4 _ZN14CGGRImageQueueD0Ev=0x09320b60 _ZTV14CGGRImageQueue=0x09a0e0e4 _ZN11CGGRLineJobC1Eiiiiiiiiii=0x09328648 _ZN12CGGRImageJobC1Eiiiii=0x09328b04 _ZN16CGGRPositionJobsC1ERK14CGGRJobVector=0x09321914 _ZN16CGGRPositionJobsD1Ev=0x09321a44 _ZN12CGGRJobListC1Ev=0x093218b4 _ZN11CGGRJobListC1Ev=0x093218b4 _ZN11CGGRJobListD1Ev=0x093218ec _ZN17CGGRPositionedJobD1Ev=0x09321800 _ZN10CGGRJobAreaC1ERK11CGGRJobPairS2_=0x080bc2a0 _ZN11CGGRJobAreaC1ERK11CGGRJobPairS2_=0x080bc2a0 */
#include "CGGRJobModelAsync.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_CGGRJobModelAsync_cpp[] __asm__("s_09a0e220");

CGGRImageQueue::~CGGRImageQueue()
{
    CGGRImage *image = m_first;
    while (image) {
        CGGRImage *next = image->m_next;
        delete image;
        image = next;
    }
}

void CGGRJobModel::addImage(int image, int x, int y, int width, int height)
{
    m_queue->add(new CGGRImageJob(image, x, y, width, height));
}

void CGGRJobModel::addLine(int line, int x, int y, int width, int height, int left, int top, int right, int bottom, int color)
{
    m_queue->add(new CGGRLineJob(line, x, y, width, height, left, top, right, bottom, color));
}

void CGGRJobModel::updateJob(int id, int x, int y, int width, int height)
{
    int index;
    CGGRJob *job = findJob(id, index);
    if (!job) {
        hbAssertFailed(126, s_CGGRJobModelAsync_cpp);
        return;
    }
    job->update(x, y, width, height);
    replaceJob(job, index);
}

void CGGRPositionedJob::draw(const CGGRJobPair &offset, int target, int state) const
{
    CGGRJobArea area(CGGRJobPair(m_position.m_x + offset.m_x, m_position.m_y + offset.m_y), m_size);
    do {
        drawImageArea(target, state, m_image, area, m_scale, m_color, 1);
    } while (0);
}

CGGRPositionJobs::CGGRPositionJobs(const CGGRJobVector &position) : m_position(position), m_shownImage(0)
{
}

CGGRPositionJobs::~CGGRPositionJobs()
{
    for (int i = 0, count = m_images.count(); i < count; i++)
        delete m_images.at(i);
    for (int i = 0, count = m_texts.count(); i < count; i++)
        delete m_texts.at(i);
}

void CGGRPositionJobs::addText(CGGRPositionedJob *job)
{
    if (job)
        m_texts.append(job);
}

void CGGRPositionJobs::addImage(CGGRPositionedJob *job)
{
    if (job)
        m_images.append(job);
}
