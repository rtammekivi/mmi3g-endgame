/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _Znwj=0x0807e738 memcpy=0x08049910 _ZN18CG3dJVSymbolicExitC1Ei=0x080c5f38 _ZN19CG3dJVSymbolicFork2C1Ev=0x080ccfe4 _ZN24CG3dJVSymbolicTripleExitC1Ev=0x080ca3dc _ZN18CG3dJVSymbolicForkC1Ei=0x080cbb04 _ZN16CGManeuverSymbolC1Ev=0x080cf588 */
extern "C" void *memcpy(void *destination, const void *source, unsigned size);

#include "CG3dJVSegmentFactory.h"
#include "CG3dJVScene.h"
#include "CG3dJVSymbolicExit.h"
#include "CG3dJVSymbolicFork2.h"
#include "CGManeuverTile.h"

int CG3dJVSegmentFactory::addSegments(const CGManeuverTile *tile, unsigned short maneuver, CG3dJVScene *scene,
                                      const CGMapSymbolicJVStyleDB *const style, int, int isReversed)
{
    int isAdded = 0;
    const unsigned char index = tile->findManeuver(maneuver);
    if (index != CGManeuverTile::NoManeuver) {
        const CGManeuverSymbol *symbol = tile->symbol(maneuver);
        const int street = tile->streetOf(index);
        if (street >= 0 && street < tile->m_streetAmount) {
            if (symbol->m_type == CGManeuverSymbol::Exit) {
                CG3dJVSymbolicExit *segment = new CG3dJVSymbolicExit(1);
                if (segment && segment->calculate(tile, street, isReversed, style)) {
                    segment->m_8 = tile->maneuver(index);
                    scene->add(segment);
                    isAdded = segment->addTo(&scene->m_drawList);
                }
            }
            if (symbol->m_type == CGManeuverSymbol::Fork2) {
                CG3dJVSymbolicFork2 *segment = new CG3dJVSymbolicFork2;
                if (segment && segment->calculate(tile, street, isReversed, style)) {
                    segment->m_8 = tile->maneuver(index);
                    scene->add(segment);
                    isAdded = segment->addTo(&scene->m_drawList);
                }
            }
            if (symbol->m_type == CGManeuverSymbol::FirstTripleExit || symbol->m_type == CGManeuverSymbol::FirstTripleExit + 1) {
                CG3dJVSymbolicTripleExit *segment = new CG3dJVSymbolicTripleExit;
                if (segment && segment->calculate(tile, symbol, isReversed, style,
                                                  symbol->m_type == CGManeuverSymbol::FirstTripleExit)) {
                    segment->m_8 = tile->maneuver(0);
                    scene->add(segment);
                    isAdded = segment->addTo(&scene->m_drawList);
                }
            }
            if (symbol->m_type == CGManeuverSymbol::FirstFork || symbol->m_type == CGManeuverSymbol::FirstFork + 1) {
                CG3dJVSymbolicFork *segment = new CG3dJVSymbolicFork(1);
                if (segment && segment->calculate(tile, street, isReversed, style,
                                                  symbol->m_type == CGManeuverSymbol::FirstFork, 0)) {
                    segment->m_8 = tile->maneuver(index);
                    scene->add(segment);
                    isAdded = segment->addTo(&scene->m_drawList);
                }
            }
            if (symbol->m_type == CGManeuverSymbol::FirstSplit || symbol->m_type == CGManeuverSymbol::FirstSplit + 1) {
                CG3dJVSymbolicFork *segment = new CG3dJVSymbolicFork(0);
                if (segment && segment->calculate(tile, street, isReversed, style,
                                                  symbol->m_type == CGManeuverSymbol::FirstSplit, 0)) {
                    segment->m_8 = tile->maneuver(index);
                    scene->add(segment);
                    isAdded = segment->addTo(&scene->m_drawList);
                }
            }
            if (symbol->m_type == CGManeuverSymbol::FirstDoubleExit || symbol->m_type == CGManeuverSymbol::FirstDoubleExit + 1) {
                CG3dJVSymbolicFork *segment = new CG3dJVSymbolicFork(0);
                if (segment && segment->calculate(tile, street, isReversed, style,
                                                  symbol->m_type == CGManeuverSymbol::FirstDoubleExit, 1)) {
                    segment->m_8 = tile->maneuver(index);
                    scene->add(segment);
                    isAdded = segment->addTo(&scene->m_drawList);
                }
            }
        }
    }
    return isAdded;
}

static inline int isTunnel(const CGManeuverTile *tile, unsigned short maneuver)
{
    int isTunnel = 0;
    const unsigned char index = tile->findManeuver(maneuver);
    if (index <= 1) {
        const int street = tile->streetOf(index);
        if (street >= 0 && street < tile->m_streetAmount)
            isTunnel = tile->street(street).isTunnel();
    }
    return isTunnel;
}

int CG3dJVSegmentFactory::create(const CGManeuverTile *tile, unsigned short maneuver, CG3dJVScene *scene,
                                 const CGMapSymbolicJVStyleDB *style)
{
    int isCreated = 0;
    scene->clear();
    m_0 = 0;
    const unsigned char index = tile->findManeuver(maneuver);
    if (index != CGManeuverTile::NoManeuver) {
        isCreated = addSegments(tile, maneuver, scene, style, 0, tile->street(tile->streetOf(index)).isLink());
        if (isCreated) {
            scene->m_maneuver = tile->maneuver(index);
            const CGManeuverSymbol *symbol = tile->symbol(tile->maneuver(index));
            if (symbol->m_type == CGManeuverSymbol::FirstTripleExit || symbol->m_type == CGManeuverSymbol::FirstTripleExit + 1) {
                scene->m_maneuver = tile->maneuver(0);
                scene->m_nextManeuver = tile->maneuver(1);
            }
            if (symbol->m_type == CGManeuverSymbol::FirstDoubleExit || symbol->m_type == CGManeuverSymbol::FirstDoubleExit + 1) {
                CGManeuverSymbol other;
                if (index == 0)
                    memcpy(&other, tile->symbol(tile->maneuver(1)), CGManeuverSymbol::Size);
                scene->m_nextManeuver = tile->maneuver(1);
                if ((symbol->m_type == CGManeuverSymbol::FirstDoubleExit
                     && (other.m_type != CGManeuverSymbol::Fork2 || other.side() != 1))
                    || (symbol->m_type == CGManeuverSymbol::FirstDoubleExit + 1
                        && (other.m_type != CGManeuverSymbol::Fork2 || other.side() != 2)))
                    scene->m_nextManeuver = 0;
            }
            scene->m_type = symbol->m_type;
            scene->m_isTunnel = isTunnel(tile, scene->m_maneuver);
            scene->m_isNextTunnel = isTunnel(tile, scene->m_nextManeuver);
        }
    }
    return isCreated;
}
