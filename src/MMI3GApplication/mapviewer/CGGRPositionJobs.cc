/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGRJobModelAsync.h"

int CGGRPositionJobs::draw(const CGGRJobTransform &view, int target, int state)
{
    CGGRJobVector position = view.transform(m_position);
    const CGGRJobPair &offset = CGGRJobPair((int)position.m_x, (int)position.m_y);
    int hasNext = 0;
    if (m_images.count() > 0) {
        m_images.at(m_shownImage)->draw(offset, target, state);
        hasNext = showNextImage();
    }
    int count = m_texts.count();
    for (int i = 0; i < count; i++)
        m_texts.at(i)->draw(offset, target, state);
    return hasNext;
}
