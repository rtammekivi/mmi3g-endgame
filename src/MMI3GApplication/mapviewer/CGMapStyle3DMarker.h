#ifndef CGMAPSTYLE3DMARKER_H
#define CGMAPSTYLE3DMARKER_H

#pragma interface
#include "CGMapStylePoint.h"

struct SGMapStyleModel {
    unsigned m_from;
    unsigned m_to;
    unsigned m_model;
};

class CG3DModel {
public:
    CG3DModel(const void *data, int size);
    ~CG3DModel();
    void *operator new(unsigned size) throw() __asm__("FUN_0807e738");

private:
    int m_reserved[41];
};

class CGMap3DModelArchive {
public:
    const void *find(unsigned model, int *size) __asm__("FUN_08d1f420");
};

class CGMapStyleCarsor3D {
public:
    virtual ~CGMapStyleCarsor3D();
    void update(int isStyleChanged) __asm__("FUN_09274024");
    void update(int isStyleChanged, int isScaleChanged) __asm__("FUN_09274024");

private:
    CGMap3DModelArchive *archive() { return (CGMap3DModelArchive *)m_context->m_images; }

    unsigned m_modelCount;
    const SGMapStyleModel *m_models;
    const unsigned *m_model;
    const SGMapStyleLight *m_light;
    CGMapPointContext *m_context;
    CG3DModel *m_object;
};

class CGMapStyleCrosshair3D {
public:
    virtual ~CGMapStyleCrosshair3D();
    void update(int isStyleChanged) __asm__("FUN_09274204");
    void update(int isStyleChanged, int isScaleChanged) __asm__("FUN_09274204");

private:
    CGMap3DModelArchive *archive() { return (CGMap3DModelArchive *)m_context->m_images; }

    unsigned m_modelCount;
    const SGMapStyleModel *m_models;
    const unsigned *m_model;
    const SGMapStyleLight *m_light;
    CGMapPointContext *m_context;
    CG3DModel *m_object;
};

#endif
