/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN11CScreenRectC1Ev=0x080bbd60 _Znwj=0x0807e738 _ZN18CGGRBitmapInstanceC1EP7CGImageRK11CScreenRectRK12SGGlobePointfRK14CGSurfaceColorRK12CScreenPointSA_SD_=0x0931e8a8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN11CG2DOverlayD1Ev=0x09321a44 _ZN7CHBListIP11CG2DOverlayEixEi=0x09308258 _ZN7CHBListIP11CG2DOverlayE6resizeEiRKS1_=0x0930b934 _ZN7CHBListIP22CGGRImageInstanceGroupEC1Ev=0x09307304 _ZN7CHBListIP22CGGRImageInstanceGroupED1Ev=0x0930731c _ZN7CHBListIP22CGGRImageInstanceGroupEixEi=0x093080cc _ZN7CHBListIP22CGGRImageInstanceGroupE6resizeEiRKS1_=0x09309954 _ZN7CHBListIP22CGGRImageInstanceGroupE6insertEiiPKS1_=0x0930a588 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEEC1ERKiRKS3_=0x09309830 _ZN11CHBMapEntryIi7CHBListIP22CGGRImageInstanceGroupEED1Ev=0x09308100 */
#include "CG25DRenderer2.h"

void CG25DRenderer2::addBitmap(CGImage *image, const CGSurfaceColor &color, const CScreenPoint &position, float rotation, const CScreenPoint &shadowOffset, const CGSurfaceColor &shadowColor, int originX, int originY, unsigned width, unsigned height, const CScreenPoint &centre)
{
    if (int isMissing = !m_group || !image) {
        hbAssertFailed(837, fileCG25DRenderer2);
        return;
    }
    if (!width)
        width = image->width();
    if (!height)
        height = image->height();
    CScreenSize size(width, height);
    if (isEmpty(m_group->bounds().size()))
        m_group->setPosition(CScreenPoint(position.x() + width / 2, position.y() + height / 2));
    CScreenPoint offset = viewOffset();
    CScreenRect area(position - offset, size);
    SGGlobePoint origin(originX, originY);
    CGGRImageInstance *instance = new CGGRBitmapInstance(image, area, origin, rotation, color, shadowOffset, shadowColor, centre);
    m_group->append(instance);
}

void CG25DRenderer2::drawGroups()
{
    CScreenRect area(CScreenPoint(0, 0), (const CScreenSize &)m_context.m_device->m_size);
    CScreenPoint offset = viewOffset();
    int count = m_groups.count();
    for (int i = 0; i < count; i++) {
        CG2DGroupList &groups = m_groups[i].m_value;
        int groupCount = groups.count();
        for (int j = 0; j < groupCount; j++) {
            CG25DImageInstanceGroup *group = (CG25DImageInstanceGroup *)groups[j];
            if (!m_horizon || group->bounds().y() > m_horizon || (group->priority() != 3 && group->priority() != 7 && group->position().y() > m_horizon))
                group->draw(area, offset, m_context.graphics(), (CGSurfaceQnx *)m_context.m_device);
        }
    }
}

void CG25DRenderer2::clearGroups()
{
    for (int i = m_groups.count() - 1; i >= 0; i--) {
        CG2DGroupList &groups = m_groups[i].m_value;
        int count = groups.count();
        for (int j = 0; j < count; j++)
            delete groups[j];
        groups.resize(0, 0);
    }
    for (int i = 0; i < m_target.m_overlays.count(); i++)
        delete m_target.m_overlays[i];
    m_target.m_overlays.resize(0, 0);
}

void CG25DRenderer2::removeGroup(CGGRImageInstanceGroup *group)
{
    if (group) {
        int index = m_groups.find(group->kind());
        if (index < 0) {
            hbAssertFailed(906, fileCG25DRenderer2);
            return;
        }
        CG2DGroupList &groups = m_groups[index].m_value;
        int found = findGroup(&groups, group);
        if (found >= 0) {
            removeGroups(&groups, found, found);
            delete group;
        }
    }
}
