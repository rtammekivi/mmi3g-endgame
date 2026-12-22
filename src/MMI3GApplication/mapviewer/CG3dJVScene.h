#ifndef CG3DJVSCENE_H
#define CG3DJVSCENE_H

#pragma interface

#include "CG3dJVDrawList.h"

class CG3dJVLaneState;
class CG3dJVScene;
class CGMapSymbolicJVStyleDB;

class CG3dJVSegmentBase {
public:
    CG3dJVSegmentBase();
    virtual void release();
    virtual void draw(const CGMapSymbolicJVStyleDB *style, const void *options);
    virtual void drawBorder(const CGMapSymbolicJVStyleDB *style);
    virtual void slot3();
    virtual void slot4();
    virtual CGLineStipple *lanes();
    virtual int hasLanes() const;
    virtual int addTo(CG3dJVDrawList *drawList) const;
    virtual const CG3dJVLaneState *laneState() const;
    virtual int isMirrored() const;
    virtual int isCalculated() const;
    void drawLanes(CG3dPolyline *line, const CGLineStipple *center, const CGLineStipple *lanes, unsigned short amount,
                   CGLineStipple *border, int hasCenter) __asm__("FUN_080c5734");

    CG3dJVSegmentBase *m_next;
    unsigned short m_8;
    int m_isDrawn;
};

class CG3dJVScene {
public:
    CG3dJVScene();
    virtual int laneAmount(unsigned short maneuver) const;
    void clear() __asm__("FUN_080beea8");
    void draw(const CGMapSymbolicJVStyleDB *style, const void *material, const void *options) __asm__("FUN_080bef04");
    void add(CG3dJVSegmentBase *object) __asm__("FUN_080bef68");

    int isNextManeuver(unsigned short id) const { return id == m_nextManeuver; }

    int hasManeuver(unsigned short id) const
    {
        return m_isValid
            && ((unsigned char)id == (unsigned char)m_maneuver || (unsigned char)id == (unsigned char)m_nextManeuver);
    }

    CG3dJVDrawList m_drawList;
    CG3dJVSegmentBase *m_objects;
    unsigned short m_maneuver;
    unsigned short m_nextManeuver;
    int m_isTunnel;
    int m_isNextTunnel;
    unsigned m_type;
    int m_isValid;
};

#endif
