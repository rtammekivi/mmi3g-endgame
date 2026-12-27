/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZdlPv=0x0807e414 _ZTV19CGMapNameCollection=0x099fd7f8 _ZTV19CGMapNameTileSource=0x09a00f64 _ZTV19CGMapNameIconSource=0x099fe708 _ZTV19CGMapNameAreaSource=0x099fe718 _ZN19CGMapNameCollectionC1EP11CGMapStylesR25CGMapNamingTileCollectionP17CGMapStyleHandlerPiS6_=0x09281c9c _ZN19CGMapNameTileSourceD2Ev=0x092a187c _ZN7CHBListI18CGMapPlacedTmcSignEC1Ei=0x092817cc _ZN7CHBListI18CGMapPlacedTmcSignED1Ev=0x0927f7ec _ZN7CHBListI15SGMapNameMarkerEC1Ei=0x0928183c _ZN7CHBListI15SGMapNameMarkerED1Ev=0x0927f7b0 _ZN7CHBListI17CGMapPlacedTargetEC1Ei=0x09281928 _ZN7CHBListI17CGMapPlacedTargetED1Ev=0x0927f848 _ZN7CHBListI14SGMapTargetPoiEC1Ei=0x09281c10 _ZN7CHBListI14SGMapTargetPoiED1Ev=0x0816ad6c _ZN7CHBListIP27CGMapNameCollectionListenerEC2Ei=0x08072908 _ZN7CHBListIP27CGMapNameCollectionListenerED2Ev=0x0805f374 _ZN7CHBListI14SGMapNamePlaceEC1Ei=0x092818ac _ZN7CHBListI14SGMapNamePlaceED1Ev=0x08d33c14 _ZN16CGMapVisibleAreaC1Ev=0x093c76f4 _ZN16CGMapVisibleAreaD1Ev=0x093c76e4 _ZN15SGMapNameSourceC1Ev=0x092a336c _ZN15SGMapNameSourceD1Ev=0x092a33c4 _ZN19CGMapNameTextSourceC1Ev=0x092a314c _ZN19CGMapNameTextSourceD1Ev=0x092a3170 _ZN19CGMapNameIconSourceC1Ev=0x092a3108 _ZN19CGMapNameAreaSourceC1Ev=0x092a1f6c _ZN17CGMapStyleFillingD2Ev=0x092a274c _ZN14CGMapNameMutexC1Eii=0x080847d8 _ZN14CGMapNameMutexD1Ev=0x080847ec */
#define MAPNAME_FILE "s_099fddbc"
#include "CGMapNameCollection.h"

class CGMapStyleHandler {
public:
    int poiTypeCount() const { return m_poiTypeCount; }

    int m_0[297];
    int m_poiTypeCount;
};

CGMapNameCollection::CGMapNameCollection(CGMapStyles *styles, CGMapNamingTileCollection &tiles, CGMapStyleHandler *const handler, int *selectedHigh,
                                         int *selectedLow)
    : m_placeIndex(0), m_tmcSigns(0), m_routeTmcSigns(0), m_markers(0), m_markerIndex(0), m_targetIndex(0), m_targets(0), m_newTargets(0),
      m_areTargetsChanged(0), m_pois(0), m_poiIndex(0), m_328(styles), m_visibleTypes(0), m_visibleTypeCount(0), m_listeners(0), m_356(0),
      m_places(0), m_newPlaces(0), m_arePlacesChanged(0), m_selectedTileCount(0), m_tiles(&tiles), m_candidateTileCount(0),
      m_styles(handler), m_minimumRank(0), m_selectedHigh(selectedHigh), m_selectedLow(selectedLow), m_mutex(1, 0), m_language(8), m_listener(0)
{
    m_selectedTiles[0] = 0;
    m_items[0].m_id = 0;
    m_visibleTypeCount = m_styles->poiTypeCount() + 1;
    if (m_visibleTypeCount) {
        m_visibleTypes = new int[m_visibleTypeCount];
        if (m_visibleTypes) {
            for (unsigned i = 0; i < m_visibleTypeCount; i++)
                m_visibleTypes[i] = 1;
        } else {
            m_visibleTypeCount = 0;
        }
    }
    int i;
    for (i = TypeAll - 1; i >= 0; i--)
        m_15700[i] = 1;
    for (i = MaxTiles - 1; i >= 0; i--) {
        m_elementKinds[i] = 0;
        m_candidateTiles[i] = 0;
        m_poiStyles[i] = 0;
        m_poiInfos[i].m_rank = 0;
        m_poiLimits[i].m_left = 0;
        m_signStyles[i] = 0;
        m_lineStyles[i] = 0;
        m_candidates[i] = 0;
        m_areaStyles[i] = 0;
    }
}
