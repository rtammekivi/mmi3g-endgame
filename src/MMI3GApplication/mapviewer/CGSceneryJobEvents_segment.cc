/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGGRJobEventBaseC2Ev=0x08075b40 _ZTV22CGScenerySegmentJobEvent=0x09a01438 _ZN24CGScenerySegmentJobEventC1ERK19SGScenerySegmentJob=0x092a550c _ZTV24CGScenerySegmentJobEvent=0x09a01438 __movstrSI12_i4=0x0804d180 _ZN14CGSceneryRangeC1ERKS_=0x08121ba0 */
class CGGRJobEventBase {
public:
    CGGRJobEventBase();
    virtual ~CGGRJobEventBase();

private:
    int m_0[4];
};

struct SGSceneryVertex {
    int m_x;
    int m_y;
    int m_z;
};

class CGSceneryRange {
public:
    CGSceneryRange(const CGSceneryRange &other);

private:
    int m_0[4];
};

struct SGScenerySegmentJob {
    SGSceneryVertex m_from;
    SGSceneryVertex m_to;
    CGSceneryRange m_range;
};

class CGScenerySegmentJobEvent : public CGGRJobEventBase {
public:
    CGScenerySegmentJobEvent(const SGScenerySegmentJob &job);
    virtual ~CGScenerySegmentJobEvent();

private:
    SGScenerySegmentJob m_job;
};

CGScenerySegmentJobEvent::CGScenerySegmentJobEvent(const SGScenerySegmentJob &job) : m_job(job)
{
}
