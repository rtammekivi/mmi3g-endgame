#ifndef CMAPCONFIGURATORQNX_H
#define CMAPCONFIGURATORQNX_H

#pragma interface

class CHBString;

struct DisplayInfo {
    int width;
    int height;
    int basicRenderer;
    int highRenderer;
};

const DisplayInfo &displayInfo() __asm__("FUN_08557034");

class CMapPerspective {
public:
    CMapPerspective();
    int operator==(const CMapPerspective &other) const __asm__("FUN_08d315a8");
    CMapPerspective(float angle, float tilt, float nearPlane, float farPlane, float range);

private:
    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;
};

class CMapPerspectiveTable {
public:
    CMapPerspectiveTable();
    void add(int scale, const CMapPerspective &perspective) __asm__("FUN_08d12790");

private:
    int m_data[12];
};

class CMapScaleRange {
public:
    CMapScaleRange(const float &from, const float &to);
    ~CMapScaleRange();

private:
    float m_from;
    float m_to;
};

struct CMapSize {
    CMapSize(int w, int h) : width(w), height(h) {}
    int width;
    int height;
};

class CMapDrawParams {
public:
    CMapDrawParams(float scale, int first, int last, int step);
    ~CMapDrawParams();

    int m_data[8];
    int m_enabled;
    int m_rest[2];
};

class COpenGLValue {
public:
    COpenGLValue(int value);

private:
    int m_value;
};

class COpenGLConfiguration {
public:
    void set(const CHBString &name, const COpenGLValue &value) __asm__("FUN_08d0db4c");
};

class CMapRendererParams {
public:
    CMapRendererParams(int cacheEntries, int cacheSize, int objects, float detail, int first, int second,
                       const CMapScaleRange &range, int option0, int option1, int option2, int option3, int option4,
                       int option5, int option6, int option7, int videoMemory, int textureMemory, int bufferMemory,
                       int option8, int option9, int stackSize, int option10, int option11, int frames,
                       int option12);
    ~CMapRendererParams();

private:
    const int m_cacheEntries;
    int m_data[34];
};

class CMapRenderer;
class CMapWindow;

class CMapView {
public:
    CMapView(const CMapSize &size, float interval, const char *task, CMapRenderer *renderer, CMapWindow *window,
             const char *name, const CMapDrawParams &params, int priority);

private:
    int m_data[10195];
};

class CMapConfiguratorQNX {
public:
    CMapView *createMapView(CMapWindow *window) __asm__("FUN_0855841c");
    CMapPerspectiveTable *createPerspectiveTable() __asm__("FUN_08557dac");
    void initRenderer() __asm__("FUN_0855799c");

private:
    void createRenderer(const CMapRendererParams &params) __asm__("FUN_08d33440");

    void *m_vtable;
    CMapRenderer *m_renderer;
    int m_8;
    COpenGLConfiguration *m_openGL;
};

#endif
