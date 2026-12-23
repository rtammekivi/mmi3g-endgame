/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-optimize-sibling-calls -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN16CGMapObjectImageC1Ev=0x092a30a4 _ZN20CGMapTileDataPointerC1Ev=0x0925a5d0 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapName.h"

class CGMapTileDataPointer {
public:
    CGMapTileDataPointer();

private:
    void *m_data;
};

class CGMapObjectImage {
public:
    CGMapObjectImage();

private:
    int m_0;
    unsigned long long m_tile;
    int m_type;
    CGMapTileDataPointer m_data;
    CGMapNameRect m_rect;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    int m_56;
    int m_60;
    int m_64;
};

CGMapObjectImage::CGMapObjectImage()
    : m_0(0), m_tile(0), m_type(4), m_rect(SGMapNamePoint(0, 0), SGMapNameSize(0, 0)), m_36(0), m_40(0), m_44(0), m_48(0), m_52(0), m_56(0),
      m_60(0), m_64(0)
{
}
