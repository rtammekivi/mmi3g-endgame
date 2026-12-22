/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN8CGRegionC1Ev=0x080bbd60 _ZN14CGMapRegionJobC1Eii=0x081231f4 _ZTV14CGMapRegionJob=0x093ebd84 */
#pragma interface

class CGRegion {
public:
    CGRegion();
    int unite(const CGRegion &region) __asm__("FUN_080bbd40");

private:
    int m_bounds[4];
};

class CGMapRegionJob {
public:
    CGMapRegionJob(int owner, int priority);
    virtual ~CGMapRegionJob();

private:
    CGRegion m_region;
    int m_owner;
    int m_priority;
};

CGMapRegionJob::CGMapRegionJob(int owner, int priority) : m_owner(owner), m_priority(priority)
{
    m_region.unite(CGRegion());
}
