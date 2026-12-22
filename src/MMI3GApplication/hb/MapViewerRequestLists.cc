/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdaPv=0x0807e79c _ZN7CHBListI22MapViewerPoiVisibilityEC1Ei=0x09058274 _ZN7CHBListI20MapViewerFlagSettingEC1Ei=0x090582a8 _ZN7CHBListI20MapViewerFlagSettingEC1ERKS1_=0x090585cc _Z10hbListCopyI20MapViewerFlagSettingEvPT_PKS1_i=0x090583fc _ZN20MapViewerFlagSettingC1Ev=0x09052bf4 _ZN20MapViewerFlagSettingC1ERKS_=0x09052c02 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CHBList.h"

struct MapViewerPoiVisibility {
    int m_category;
    int m_visible;
};

struct MapViewerFlagSetting {
    MapViewerFlagSetting();
    MapViewerFlagSetting(const MapViewerFlagSetting &other);

    int m_view;
    int m_flag;
    int m_value;
    int m_enabled;
};

template CHBList<MapViewerPoiVisibility>::CHBList(int capacity);

template <> CHBList<MapViewerFlagSetting>::CHBList(int capacity)
    : m_data((hbListInit(this, capacity), new MapViewerFlagSetting[m_capacity])), m_default()
{
}

template CHBList<MapViewerFlagSetting>::CHBList(const CHBList &other);
