/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN15CGMapViewCameraC1Ev=0x08d30aa4 __fpscr_values=0x09a61230 */
#pragma interface

double absolute(double value) __asm__("FUN_08048d78");

struct CGGeoPoint {
    double m_x;
    double m_y;
};

struct CGMapSize {
    CGMapSize(const CGMapSize &other) : m_width(other.m_width), m_height(other.m_height) {}

    int m_width;
    int m_height;
};

struct CGMapRect {
    const CGMapSize &size() const { return m_size; }

    int m_x;
    int m_y;
    CGMapSize m_size;
};

struct CGMapScale {
    ~CGMapScale() {}

    float m_x;
    float m_y;
};

class CGRCamera {
public:
    CGMapScale scale() const __asm__("FUN_09335788");
    const CGMapSize &size() const __asm__("FUN_09335774");
    float pixelsPerUnit(float scale) const __asm__("FUN_0933502c");
    const CGMapRect &viewport() const { return m_viewport; }

private:
    int m_0[40];
    CGMapRect m_viewport;
};

class CGMapView {
public:
    const CGRCamera &camera() const { return m_camera; }

private:
    char m_0[0x9bb0];
    CGRCamera m_camera;
};

class CGMapZoomLevels {
public:
    int count() const { return m_count; }
    const double &operator[](int index) const __asm__("FUN_08d36d88");

private:
    int m_count;
    int m_4[5];
};

struct CGMapViewCamera {
    CGMapViewCamera();

    CGGeoPoint m_center;
    int m_16[2];
    short m_rotation;
    float m_scale;
};

class CGMapViewImpl {
public:
    CGMapViewCamera regionAround(const CGGeoPoint &first, const CGGeoPoint &second, const double factor, const unsigned border) const
        __asm__("FUN_08d4641c");

private:
    int m_0[168];
    CGMapView *m_view;
    int m_676[10];
    CGMapZoomLevels m_zoomLevels;
};

CGMapViewCamera CGMapViewImpl::regionAround(const CGGeoPoint &first, const CGGeoPoint &second, const double factor,
                                            const unsigned border) const
{
    CGMapViewCamera region;
    const CGMapRect &viewport = m_view->camera().viewport();
    const CGMapScale scale = m_view->camera().scale();
    const CGMapSize size = m_view->camera().size();
    double horizontal = (float)(viewport.size().m_width - border) * scale.m_x;
    horizontal /= size.m_width;
    double vertical = (float)viewport.size().m_height * scale.m_y;
    vertical /= size.m_height;
    const double x = absolute(first.m_x - second.m_x) * factor / horizontal;
    const double y = absolute(first.m_y - second.m_y) * factor / vertical;
    const double needed = !(y > x) ? x : y;
    for (int i = 0; i < m_zoomLevels.count(); i++) {
        if (m_zoomLevels[i] > needed) {
            region.m_scale = m_zoomLevels[i];
            break;
        }
    }
    const double offset = border * 0.5 / m_view->camera().pixelsPerUnit(region.m_scale);
    region.m_center.m_x = (first.m_x + second.m_x) * 0.5 - offset;
    region.m_center.m_y = (first.m_y + second.m_y) * 0.5;
    return region;
}
