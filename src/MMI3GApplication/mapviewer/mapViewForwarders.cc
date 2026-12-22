/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

class CGMapJVPosition {
};

class CGMapJVScene {
public:
    void setPosition(int target, const CGMapJVPosition &position) __asm__("FUN_080bf7c4");

private:
    char m_scene[636];
};

class CGMapJVRenderer {
public:
    void setPosition(int target) __asm__("FUN_080bbe40");

private:
    char m_renderer[1636];
    CGMapJVScene m_scene;
    CGMapJVPosition m_position;
};

void CGMapJVRenderer::setPosition(int target)
{
    m_scene.setPosition(target, m_position);
}

class CGMapJVSurface {
public:
    virtual void surface0();
    virtual void surface1();
    virtual void surface2();
    virtual void surface3();
    virtual void surface4();
    virtual void surface5();
    virtual void surface6();
    virtual void surface7();
    virtual void surface8();
    virtual void surface9();
    virtual void surface10();
    virtual void surface11();
    virtual void surface12();
    virtual void surface13();
    virtual void surface14();
    virtual void update();
};

class CGMapJVView {
public:
    void updateSurface() __asm__("FUN_080c0a5a");

private:
    char m_view[1672];
    CGMapJVSurface *m_surface;
};

void CGMapJVView::updateSurface()
{
    if (m_surface)
        m_surface->update();
}

class CGMapScreen {
public:
    void refresh() __asm__("FUN_08d2247c");
};

struct SGMapScrollMode {
    int m_mode;
};

class CGMapViewerContext {
public:
    void refreshScreen() __asm__("FUN_08121ad8");
    void setScrollMode(const SGMapScrollMode &mode) __asm__("FUN_08122ec4");

private:
    char m_context[124];
    CGMapScreen *m_screen;
    char m_state[88];
    SGMapScrollMode m_scrollMode;
};

void CGMapViewerContext::refreshScreen()
{
    m_screen->refresh();
}

void CGMapViewerContext::setScrollMode(const SGMapScrollMode &mode)
{
    m_scrollMode = mode;
}

class CGMapVisibleProperty {
public:
    void reset(int value) __asm__("FUN_08d20c5c");
};

class CGMapConfiguration {
public:
    void resetVisible() __asm__("FUN_08d35098");

private:
    char m_configuration[40692];
    CGMapVisibleProperty m_visible;
};

void CGMapConfiguration::resetVisible()
{
    m_visible.reset(0);
}

struct CGGRLineParameters {
};

class CGGRLineBuffer {
public:
    void draw(const CGGRLineParameters &parameters, int count) __asm__("FUN_08d09874");

private:
    char m_buffer[152];
};

class CGGROpenGLLines {
public:
    void draw(int count) __asm__("FUN_092d46bc");

private:
    char m_lines[396];
    CGGRLineBuffer m_buffer;
    CGGRLineParameters m_parameters;
};

void CGGROpenGLLines::draw(int count)
{
    m_buffer.draw(m_parameters, count);
}

class CG2DRenderer;

struct SG2DRendererState {
};

class CG2DStreetRenderer {
public:
    void prepare(CG2DRenderer *renderer, int first, int last) __asm__("FUN_093212d0");
    void render(CG2DRenderer *renderer, int first, int last) __asm__("FUN_093213a0");
    void update(int time, const SG2DRendererState &state, int scale) __asm__("FUN_09321340");
};

class CG2DRenderer {
public:
    void prepareStreets(int first, int last) __asm__("FUN_09312d8c");
    void updateStreets(int time) __asm__("FUN_09312db0");
    void renderStreets(int first, int last) __asm__("FUN_09312ddc");

private:
    char m_renderer[448];
    int m_scale;
    char m_view[3248];
    SG2DRendererState m_state;
    char m_tiles[347];
    CG2DStreetRenderer m_streets;
};

void CG2DRenderer::prepareStreets(int first, int last)
{
    m_streets.prepare(this, first, last);
}

void CG2DRenderer::updateStreets(int time)
{
    m_streets.update(time, m_state, m_scale);
}

void CG2DRenderer::renderStreets(int first, int last)
{
    m_streets.render(this, first, last);
}
