/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV22CGGRImageInstanceGroup=0x09a0dc20 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN9CHBStringD1Ev=0x08077774 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 _ZN7CHBListIP17CGGRImageInstanceED1Ev=0x0931ec30 _ZNK7CHBListIP17CGGRImageInstanceEixEi=0x0931ed20 _ZN7CHBListIP17CGGRImageInstanceE6insertEiiPKS1_=0x0931f2e4 printf=0x08048fc4 _ZdlPv=0x0807e414 _ZN22CGGRImageInstanceGroupD1Ev=0x0931f1c4 _ZN22CGGRImageInstanceGroupD2Ev=0x0931f22c _ZN22CGGRImageInstanceGroupD0Ev=0x0931f154 */
#include "CGGRImageInstance.h"

extern const CHBTraceInfo traceGet __asm__("d_09d8a5b8");
extern const char fileCGGRImageInstanceGroup[] __asm__("s_09a0dc7c");
extern const char textGetFailed[] __asm__("d_09a0dc30");
extern const char textError[] __asm__("s_09a0dc58");
extern const char textLine[] __asm__("d_09a0dc98");
extern const char textInstance[] __asm__("s_09a0dc9c");

enum { SmallestAddress = 100 };

inline int isOverlapping(const CScreenRect &a, const CScreenRect &b)
{
    return a.x() <= b.right() && a.y() <= b.bottom() && a.right() >= b.x() && a.bottom() >= b.y();
}

CGGRImageInstanceGroup::~CGGRImageInstanceGroup()
{
    enter();
    int count = m_instances.count();
    for (int i = 0; i < count; i++)
        delete at(i);
}

void CGGRImageInstanceGroup::intersect(const CScreenRect &area)
{
    CScreenRect visible = m_bounds & area;
    m_isHidden = visible.isEmpty();
}

CGGRImageInstance *CGGRImageInstanceGroup::at(int index) const
{
    CGGRImageInstance *instance = m_instances[index];
    if ((unsigned)instance < SmallestAddress) {
        CHBTrace trace(&traceGet);
        {
            CHBString message;
            message.format(textError, fileCGGRImageInstanceGroup, 197, textGetFailed);
            hbErrorLog(0, 1, message.c_str());
            printf(textLine, message.c_str());
        }
        int count = m_instances.count();
        for (int i = 0; i < count; i++)
            trace.info(textInstance, i, m_instances[i]);
        *(int *)1 = 0;
    }
    return instance;
}

int CGGRImageInstanceGroup::isOverlapping(const CGGRImageInstanceGroup &other)
{
    enter();
    if (!::isOverlapping(m_bounds, other.bounds())) {
        leave();
        return 0;
    }
    int instanceCount = count();
    int otherCount = other.count();
    for (int i = 0; i < instanceCount; i++) {
        CGGRImageInstance *instance = at(i);
        if (!instance) {
            hbAssertFailed(167, fileCGGRImageInstanceGroup);
        } else {
            for (int j = 0; j < otherCount; j++) {
                CGGRImageInstance *otherInstance = other.at(j);
                const CScreenRect &area = instance->bounds();
                if (::isOverlapping(area, otherInstance->bounds())) {
                    leave();
                    return 1;
                }
            }
        }
    }
    leave();
    return 0;
}

void CGGRImageInstanceGroup::drawShadows(CGImageFactory *factory, const CScreenRect &area, const CScreenPoint &offset, CGAGLQnx *const graphics, CGSurfaceQnx *surface)
{
    enter();
    CScreenRect moved(m_bounds.origin() + offset, m_bounds.size());
    if (!((area & moved).isEmpty() > 0)) {
        int instanceCount = count();
        for (int i = 0; i < instanceCount; i++) {
            CGGRImageInstance *instance = at(i);
            if (instance && (instance->shadowOffset().x() || instance->shadowOffset().y()))
                instance->drawShadow(factory, offset, graphics, surface);
        }
    }
    leave();
}

void CGGRImageInstanceGroup::draw(const CScreenRect &area, const CScreenPoint &offset, CGAGLQnx *graphics, CGSurfaceQnx *surface)
{
    enter();
    CScreenRect moved(m_bounds.origin() + offset, m_bounds.size());
    if (!((area & moved).isEmpty() > 0)) {
        int instanceCount = count();
        for (int i = 0; i < instanceCount; i++) {
            CGGRImageInstance *instance = at(i);
            if (instance)
                instance->draw(offset, graphics, surface);
        }
    }
    leave();
}

void CGGRImageInstanceGroup::append(CGGRImageInstance *instance)
{
    enter();
    if (instance) {
        m_instances.insert(m_instances.count(), 1, &instance);
        m_bounds.unite(instance->bounds());
    }
    leave();
}
