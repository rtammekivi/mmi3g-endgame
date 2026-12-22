#ifndef CG3DJVSEGMENTFACTORY_H
#define CG3DJVSEGMENTFACTORY_H

#pragma interface

struct CGManeuverTile;
class CG3dJVScene;
class CGMapSymbolicJVStyleDB;

class CG3dJVSegmentFactory {
public:
    CG3dJVSegmentFactory() __asm__("FUN_080c58a0");
    int create(const CGManeuverTile *tile, unsigned short maneuver, CG3dJVScene *scene,
               const CGMapSymbolicJVStyleDB *style) __asm__("FUN_080c5c3c");

private:
    int addSegments(const CGManeuverTile *tile, unsigned short maneuver, CG3dJVScene *scene,
                    const CGMapSymbolicJVStyleDB *style, int isSecond, int isReversed) __asm__("FUN_080c58b4");

    int m_0;
};

#endif
