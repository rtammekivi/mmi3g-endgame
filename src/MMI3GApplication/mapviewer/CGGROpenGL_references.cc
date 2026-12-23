/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _ZN7CHBListI22CGGRDisplayListPointerED1Ev=0x092d6950 */
#include "CHBList.h"

unsigned atomic_sub_value(volatile unsigned *value, unsigned amount) __asm__("FUN_0804aac8");
void atomic_sub(volatile unsigned *value, unsigned amount) __asm__("FUN_0804bb68");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char fileCGGROpenGL[] __asm__("d_09a070a0");

class CGGRReleaseListener {
public:
    virtual void released() = 0;
};

class CGGRSharedDisplayList {
public:
    void release()
    {
        if (!m_references)
            hbAssertFailed(211, fileCGGROpenGL);
        CGGRReleaseListener *listener = m_listener;
        if (listener) {
            if (!isStillReferenced())
                listener->released();
        } else {
            atomic_sub(&m_references, 1);
        }
    }

private:
    int isStillReferenced() { return atomic_sub_value(&m_references, 1) != 1; }

    unsigned m_references;
    int m_4[4];
    CGGRReleaseListener *m_listener;
};

class CGGRDisplayListPointer {
public:
    ~CGGRDisplayListPointer()
    {
        if (m_list)
            m_list->release();
    }

private:
    CGGRSharedDisplayList *m_list;
};

template CHBList<CGGRDisplayListPointer>::~CHBList();
