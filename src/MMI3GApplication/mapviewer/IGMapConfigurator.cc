/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: _Znwj=0x0807e738 _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZTV17IGMapConfigurator=0x0983370c _ZN17IGMapConfiguratorC1Ev=0x08d3312c _ZN18CMapRendererHandleC1Ev=0x08d33118 _ZN16CGOpenGLContextsC1Ei=0x08d0753c _ZN18CMapRendererParamsC1EiiifiiRK14CMapScaleRangeiiiiiiiiiiiiiiiiii=0x08d33018 _ZN14CMapScaleRangeC1ERKS_=0x08d33000 _ZN13CMapCacheSizeC1ERKiS1_=0x08073f18 _ZN7CHBListIiEC1Ev=0x08073e7c _ZN7CHBListIiEC1ERKS0_=0x080bbb08 _ZN7CHBListIiED1Ev=0x0804d504 _ZN12CMapRendererC1Eiiifiiii7CHBListIiEiiiiii=0x092d7514 _ZN17CMapTextureLoaderC1Ei=0x09347aa0 __fpscr_values=0x09a61230 */
#pragma interface
#include "CHBList.h"
#include "CHBString.h"

template <> CHBList<int>::CHBList();
template <> CHBList<int>::CHBList(const CHBList &other);
template <> CHBList<int>::~CHBList();

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char configuratorName[] __asm__("s_09833774");
extern const char configuratorFile[] __asm__("s_0983375c");

class CGGMemTracker {
public:
    void begin(const CHBString &owner) __asm__("FUN_08cf74ac");
    void end() __asm__("FUN_08cf67f4");
};

extern CGGMemTracker memoryTracker __asm__("d_09d0b444");

class CGMemoryScope {
public:
    CGMemoryScope(const char *owner) { memoryTracker.begin(CHBString(owner)); }
    ~CGMemoryScope() { memoryTracker.end(); }
};

class CMapScaleRange {
public:
    CMapScaleRange(const CMapScaleRange &other);

    float m_from;
    float m_to;
};

struct CMapCacheSize {
    CMapCacheSize(const int &first, const int &second);

    int m_first;
    int m_second;
};

struct CMapRendererParams {
    CMapRendererParams(int cacheEntries, int cacheSize, int objects, float detail, int first, int second,
                       const CMapScaleRange range, int option0, int option1, int option2, int option3, int option4,
                       int option5, int option6, int option7, int videoMemory, int textureMemory, int bufferMemory,
                       int option8, int option9, int stackSize, int option10, int option11, int frames,
                       int option12);

    const int m_cacheEntries;
    int m_frames;
    int m_cacheSize;
    int m_objects;
    int m_first;
    int m_second;
    CMapScaleRange m_range;
    int m_option1;
    int m_option2;
    int m_option3;
    CMapCacheSize m_textureCache;
    int m_option5;
    int m_option6;
    float m_detail;
    int m_option7;
    int m_videoMemory;
    int m_textureMemory;
    int m_bufferMemory;
    int m_option8;
    CHBList<int> m_layers;
    int m_defaultLayer;
    int m_selectedLayer;
    int m_layerMask;
    int m_option9;
    int m_stackSize;
    int m_option10;
    int m_option11;
    float m_interval;
    int m_mode;
    int m_option12;
};

CMapRendererParams::CMapRendererParams(int cacheEntries, int cacheSize, int objects, float detail, int first, int second,
                                       const CMapScaleRange range, int option0, int option1, int option2, int option3, int option4,
                                       int option5, int option6, int option7, int videoMemory, int textureMemory, int bufferMemory,
                                       int option8, int option9, int stackSize, int option10, int option11, int frames,
                                       int option12)
    : m_cacheEntries(cacheEntries), m_frames(frames), m_cacheSize(cacheSize), m_objects(objects), m_first(first), m_second(second),
      m_range(range), m_option1(option1), m_option2(option2), m_option3(option3), m_textureCache(option4 ? 0x800000 : 0, 0x800000),
      m_option5(option5), m_option6(option6), m_detail(detail), m_option7(option7), m_videoMemory(videoMemory),
      m_textureMemory(textureMemory), m_bufferMemory(bufferMemory), m_option8(option8), m_defaultLayer(-1), m_selectedLayer(0),
      m_layerMask(option0 ? -1 : 0), m_option9(option9), m_stackSize(stackSize), m_option10(option10), m_option11(option11),
      m_interval(0), m_mode(0), m_option12(option12)
{
}

class CGOpenGLContexts {
public:
    CGOpenGLContexts(int share);
    void initialize() __asm__("FUN_08d0a914");

private:
    int m_data[28];
};

class CGOpenGLConfiguration;
class CGOpenGLContext;
CGOpenGLConfiguration *openGLConfiguration() __asm__("FUN_08d0d4dc");
CGOpenGLContext *createContext(CGOpenGLContexts *contexts) __asm__("FUN_08d0e108");

class CMapTextureLoader {
public:
    CMapTextureLoader(int count);

private:
    int m_data[108];
};

struct CMapDevice {
    int m_reserved[95];
    int m_surface;
};

class CMapTexturePool;
class CMapVideoMemory;
CMapTexturePool *createTexturePool(int first, int second) __asm__("FUN_09361ec4");
CMapVideoMemory *createVideoMemory(int size, int *surface) __asm__("FUN_0935fd78");

class CMapResourceNames {
public:
    void set(int names) __asm__("FUN_08d06728");
};

class CMapRenderer {
public:
    CMapRenderer(int cacheEntries, int cacheSize, int objects, float quality, int option3, int option5, int textureMemory, int bufferMemory,
                 CHBList<int> layers, int frames, int priority, int stackSize, int option10, int option11, int option12);
    virtual void reserved0(); virtual void reserved1(); virtual void reserved2(); virtual void reserved3(); virtual void reserved4();
    virtual void reserved5(); virtual void reserved6(); virtual void reserved7(); virtual void reserved8(); virtual void reserved9();
    virtual void reserved10(); virtual void reserved11(); virtual void reserved12(); virtual void reserved13(); virtual void reserved14();
    virtual void reserved15(); virtual void reserved16(); virtual void reserved17(); virtual void reserved18(); virtual void reserved19();
    virtual void reserved20(); virtual void reserved21(); virtual void reserved22(); virtual void reserved23(); virtual void reserved24();
    virtual void reserved25(); virtual void reserved26(); virtual void reserved27(); virtual void reserved28(); virtual void reserved29();
    virtual void reserved30(); virtual void reserved31(); virtual void reserved32(); virtual void reserved33(); virtual void reserved34();
    virtual void reserved35(); virtual void reserved36(); virtual void reserved37(); virtual void reserved38(); virtual void reserved39();
    virtual void reserved40(); virtual void reserved41(); virtual void reserved42(); virtual void reserved43(); virtual void reserved44();
    virtual void reserved45(); virtual void reserved46(); virtual void reserved47(); virtual void reserved48(); virtual void reserved49();
    virtual void reserved50(); virtual void reserved51(); virtual void reserved52(); virtual void reserved53(); virtual void reserved54();
    virtual void reserved55(); virtual void reserved56(); virtual void reserved57(); virtual void reserved58(); virtual void reserved59();
    virtual void reserved60(); virtual void reserved61(); virtual void reserved62(); virtual void reserved63();
    virtual CMapDevice *device();
    void setTextureLoader(CMapTextureLoader *loader)
    {
        if (m_loader)
            hbAssertFailed(1645, configuratorFile);
        m_loader = loader;
    }
    void setTexturePool(CMapTexturePool *pool) __asm__("FUN_092d4494");
    void setVideoMemory(CMapVideoMemory *memory) __asm__("FUN_092d44fc");
    void setDetail(int detail) __asm__("FUN_092d4692");
    void enableCompression(int compression) __asm__("FUN_092d5410");
    void setOption8(int option) __asm__("FUN_092d46f8");
    void setDefaultLayer(int layer) __asm__("FUN_092d4784");
    void setOption9(int option) __asm__("FUN_092d46a6");

    char m_reserved[396 - 4];
    CMapResourceNames m_names;
    char m_reservedNames[892 - 397];
    int m_reservedTexture[(940 - 892) / 4];
    CMapTextureLoader *m_loader;
    char m_reservedTextures[960 - 944];
    int m_option2;
    int m_reservedFirst[9];
    int m_first;
    int m_reservedSecond[3];
    int m_second;
    char m_reservedLayers[1368 - 1020];
    int m_selectedLayer;
    int m_layerMask;
    int m_mode;
    char m_reservedInterval[1392 - 1380];
    float m_interval;
    char m_tail[1596 - 1396];
};

void setScaleRange(float from, float to, float minimum, float maximum) __asm__("FUN_092ac218");

struct CMapRendererHandle {
    CMapRendererHandle();

    CMapRenderer *m_renderer;
    int m_state;
};

class IGMapConfigurator {
public:
    IGMapConfigurator();
    virtual void createView();
    void createRenderer(const CMapRendererParams &params) __asm__("FUN_08d33440");

private:
    CMapRendererHandle m_handle;
    CGOpenGLConfiguration *m_configuration;
    CGOpenGLContext *m_context;
    CGOpenGLContexts *m_contexts;
};

IGMapConfigurator::IGMapConfigurator() : m_configuration(openGLConfiguration()), m_context(0), m_contexts(0)
{
    CGMemoryScope memory(configuratorName);
    m_contexts = new CGOpenGLContexts(0);
    m_contexts->initialize();
    m_context = createContext(m_contexts);
}

void IGMapConfigurator::createRenderer(const CMapRendererParams &params)
{
    m_handle.m_renderer = new CMapRenderer(params.m_cacheEntries, params.m_cacheSize, params.m_objects, 0.1f, params.m_option3, params.m_option5,
                                  params.m_textureMemory, params.m_bufferMemory, params.m_layers, params.m_frames, 20,
                                  params.m_stackSize, params.m_option10, params.m_option11, params.m_option12);
    setScaleRange(params.m_range.m_from, params.m_range.m_to, -800, -801);
    m_handle.m_renderer->m_first = params.m_first;
    m_handle.m_renderer->m_second = params.m_second;
    m_handle.m_renderer->m_option2 = params.m_option2;
    if (params.m_textureCache.m_first) {
        CMapTexturePool *pool = createTexturePool(params.m_textureCache.m_first, params.m_textureCache.m_second);
        m_handle.m_renderer->setTexturePool(pool);
    }
    if (params.m_videoMemory) {
        m_handle.m_renderer->setTextureLoader(new CMapTextureLoader(36));
        CMapDevice *device = m_handle.m_renderer->device();
        CMapVideoMemory *memory = createVideoMemory(params.m_videoMemory, &device->m_surface);
        m_handle.m_renderer->setVideoMemory(memory);
    }
    if (params.m_option6)
        m_handle.m_renderer->m_names.set(params.m_option6);
    if (params.m_detail != 0)
        m_handle.m_renderer->setDetail(int(params.m_detail));
    if (params.m_option7)
        m_handle.m_renderer->enableCompression(params.m_option7);
    m_handle.m_renderer->setOption8(params.m_option8);
    m_handle.m_renderer->setDefaultLayer(params.m_defaultLayer);
    m_handle.m_renderer->m_selectedLayer = params.m_selectedLayer;
    m_handle.m_renderer->m_layerMask = params.m_layerMask;
    m_handle.m_renderer->setOption9(params.m_option9);
    m_handle.m_renderer->m_interval = params.m_interval;
    m_handle.m_renderer->m_mode = params.m_mode;
}
