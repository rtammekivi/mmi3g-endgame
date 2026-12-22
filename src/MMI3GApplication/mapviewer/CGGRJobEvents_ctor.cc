/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
/* asmtree-syms: memset=0x0804b7cc _ZN15CGGRMatrixStackC1Ev=0x092a61ac _ZN16CGGRJobEventBaseC2Ev=0x08075b40 _ZN21CGGRBuildVBODataEventC1ERKi=0x092d9d7c _ZTV21CGGRBuildVBODataEvent=0x09a07eac _ZN18CGGRSegmentJobBaseC2Ei=0x0931f7a4 _ZN14CGGRSegmentJobC1Ei=0x0931b228 _ZTV14CGGRSegmentJob=0x09a0d97c _ZN18CGGlobeTextureBaseC2Ev=0x092e8fb4 _ZN18CGGlobeTextureNameC1Ev=0x08099b5c _ZN19CGGlobeTextureEntryC1Ev=0x092e8ff0 */
#pragma interface

class CGGRJobEventBase {
public:
    CGGRJobEventBase();
    virtual void event0();

private:
    int m_event[4];
};

class CGGRBuildVBODataEvent : public CGGRJobEventBase {
public:
    CGGRBuildVBODataEvent(const int &job);
    virtual void event0();

private:
    int m_job;
};

CGGRBuildVBODataEvent::CGGRBuildVBODataEvent(const int &job) : m_job(job)
{
}

extern "C" void *memset(void *data, int value, unsigned size);

class CGGRMatrixStack {
public:
    CGGRMatrixStack();

private:
    int m_depth;
    int m_mode;
    int m_dirty;
    int m_matrices[4];
};

CGGRMatrixStack::CGGRMatrixStack() : m_depth(0), m_mode(0), m_dirty(0)
{
    memset(m_matrices, 0, sizeof(m_matrices));
}

class CGGRSegmentJobBase {
public:
    CGGRSegmentJobBase(int kind);
    virtual void execute();

private:
    int m_base[5];
};

class CGGRSegmentJob : public CGGRSegmentJobBase {
public:
    CGGRSegmentJob(int segment);
    virtual void execute();

private:
    int m_segment;
};

CGGRSegmentJob::CGGRSegmentJob(int segment) : CGGRSegmentJobBase(0), m_segment(segment)
{
}

class CGGlobeTextureBase {
public:
    CGGlobeTextureBase();

private:
    int m_texture[8];
};

class CGGlobeTextureName {
public:
    CGGlobeTextureName();

private:
    int m_name;
};

class CGGlobeTextureEntry : public CGGlobeTextureBase {
public:
    CGGlobeTextureEntry();

private:
    CGGlobeTextureName m_name;
};

CGGlobeTextureEntry::CGGlobeTextureEntry()
{
}
