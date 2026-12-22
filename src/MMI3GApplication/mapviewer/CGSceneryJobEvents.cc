/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdlPv=0x0807e414 _ZN16CGGRJobEventBaseC2Ev=0x08075b40 _ZN16CGGRJobEventBaseD2Ev=0x08075b64 _ZTV21CGSceneryTileJobEvent=0x09830b1c _ZN21CGSceneryTileJobEventC2ERK25CGSceneryContainerPointerI18CGSceneryContainerE=0x08d182fc _ZN21CGSceneryTileJobEventD2Ev=0x08d18338 _ZN21CGSceneryTileJobEventD1Ev=0x08d19010 _ZN21CGSceneryTileJobEventD0Ev=0x08d19090 _ZTV22CGSceneryImageJobEvent=0x09830b54 _ZN22CGSceneryImageJobEventC2ERK25CGSceneryContainerPointerI23CGSceneryImageContainerE=0x08d18418 _ZN22CGSceneryImageJobEventD2Ev=0x08d18454 _ZN22CGSceneryImageJobEventD1Ev=0x08d19118 _ZN22CGSceneryImageJobEventD0Ev=0x08d19198 */
#pragma interface

#include "CGSceneryContainerPointer.h"

class CGGRJobEventBase {
public:
    CGGRJobEventBase();
    virtual ~CGGRJobEventBase();
    virtual void discard();
    virtual void send();
    virtual void run();

private:
    int m_event[4];
};

class CGSceneryTileJobEvent : public CGGRJobEventBase {
public:
    CGSceneryTileJobEvent(const CGSceneryContainerPointer<CGSceneryContainer> &container);
    virtual ~CGSceneryTileJobEvent();

protected:
    CGSceneryContainerPointer<CGSceneryContainer> m_container;
};

class CGSceneryImageJobEvent : public CGGRJobEventBase {
public:
    CGSceneryImageJobEvent(const CGSceneryContainerPointer<CGSceneryImageContainer> &container);
    virtual ~CGSceneryImageJobEvent();

protected:
    CGSceneryContainerPointer<CGSceneryImageContainer> m_container;
};

CGSceneryTileJobEvent::CGSceneryTileJobEvent(const CGSceneryContainerPointer<CGSceneryContainer> &container) : m_container(container)
{
}

CGSceneryTileJobEvent::~CGSceneryTileJobEvent()
{
}

CGSceneryImageJobEvent::CGSceneryImageJobEvent(const CGSceneryContainerPointer<CGSceneryImageContainer> &container) : m_container(container)
{
}

CGSceneryImageJobEvent::~CGSceneryImageJobEvent()
{
}
