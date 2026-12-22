#ifndef CG3DJVSCENE_H
#define CG3DJVSCENE_H

#pragma interface

#include "CG3dJVDrawList.h"

class CG3dJVScene;

class CG3dJVObject {
public:
    CG3dJVObject();
    virtual void release();
    virtual void draw(CG3dJVScene *scene, const void *style);

    CG3dJVObject *m_next;
    int m_8;
    int m_isDrawn;
};

class CG3dJVScene {
public:
    CG3dJVScene();
    virtual void slot0();
    void clear() __asm__("FUN_080beea8");
    void draw(CG3dJVScene *scene, const void *style, const void *options) __asm__("FUN_080bef04");
    void add(CG3dJVObject *object) __asm__("FUN_080bef68");

private:
    CG3dJVDrawList m_drawList;
    CG3dJVObject *m_objects;
    unsigned short m_width;
    unsigned short m_height;
    int m_358;
    int m_35c;
    int m_360;
    int m_364;
};

#endif
