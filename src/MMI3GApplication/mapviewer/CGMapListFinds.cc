/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZNK9CGMapListI15CGRoutePositionE8findLastERKS0_=0x0933f2f8 _ZNK9CGMapListI19CGSurfaceTextureKeyE8findLastERKS0_=0x093485a4 */
struct CGRoutePosition {
    int operator==(const CGRoutePosition &other) const
    {
        return m_kind == other.m_kind && m_route[0] == other.m_route[0] && m_route[1] == other.m_route[1] &&
               m_route[2] == other.m_route[2] && m_route[3] == other.m_route[3];
    }

    int m_route[4];
    unsigned char m_kind;
};

struct CGSurfaceTextureKey {
    int operator==(const CGSurfaceTextureKey &other) const { return other.m_level == m_level && other.m_tile == m_tile; }

    int m_level;
    unsigned long long m_tile;
};

template <class T> struct CGMapList {
    int findLast(const T &value) const;

    int m_count;
    int m_capacity;
    T *m_data;
};

template <class T> int CGMapList<T>::findLast(const T &value) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        while (--i != -1 && !(m_data[i] == value))
            ;
    }
    return i;
}

template int CGMapList<CGRoutePosition>::findLast(const CGRoutePosition &value) const;
template int CGMapList<CGSurfaceTextureKey>::findLast(const CGSurfaceTextureKey &value) const;
