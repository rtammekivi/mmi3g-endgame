/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _Znwj=0x0807e738 _ZNK7CHBListIiEixEi=0x080d3950 _ZN14SGRendererTileC1Ev=0x0931b208 _ZN7CHBListI14SGRendererTileE6insertEiiPKS0_=0x0931cf80 _ZN7CHBListI14SGRendererTileEC1Ev=0x0931b960 _ZN7CHBListI14SGRendererTileED1Ev=0x0931b980 _ZN7CHBListI15SGGlobeLandmarkEC1Ev=0x0931b9bc _ZN7CHBListI15SGGlobeLandmarkED1Ev=0x0931b9e0 _ZN14CGGRSegmentJobC1EP13CGGlobeModels=0x0931b228 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEC1Ev=0x08d12fc8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEC1Ev=0x08d12fe0 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsEC1Ei=0x08d13284 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEE6insertEiiPKS2_=0x08d15b00 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEE6insertEiiPKS2_=0x08d1585c _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEED1Ev=0x08d12eec _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEED1Ev=0x08d12ff8 _ZN13CHBSortedListI13CGHydraTileId16CGCompareTileIdsED1Ev=0x08d132a8 pthread_mutex_lock=0x0804c770 pthread_mutex_unlock=0x0804bd28 */
#define CHBLIST_CTOR_OUT_OF_LINE
#define CGSCENERY_FILE "s_09a0d9b8"
#include "CGGlobeRenderer.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

typedef CGSceneryContainerPointer<CGSceneryContainer> CGSceneryContainerRef;
typedef CGSceneryContainerPointer<CGSceneryImageContainer> CGSceneryImageContainerRef;

struct SGRendererTile {
    SGRendererTile();
    ~SGRendererTile() {}

    CScreenPoint m_position;
    float m_scale;
};

template <> const int &CHBList<int>::operator[](int index) const;
template <> CHBList<SGRendererTile>::CHBList();
template <> CHBList<SGRendererTile>::~CHBList();
template <> void CHBList<SGRendererTile>::insert(int index, int n, const SGRendererTile *values);
template <> CHBList<SGGlobeLandmark>::CHBList();
template <> CHBList<SGGlobeLandmark>::~CHBList();
template <> CHBList<CGSceneryContainerRef>::CHBList();
template <> CHBList<CGSceneryContainerRef>::~CHBList();
template <> void CHBList<CGSceneryContainerRef>::insert(int index, int n, const CGSceneryContainerRef *values);
template <> CHBList<CGSceneryImageContainerRef>::CHBList();
template <> CHBList<CGSceneryImageContainerRef>::~CHBList();
template <> void CHBList<CGSceneryImageContainerRef>::insert(int index, int n, const CGSceneryImageContainerRef *values);
template <> CGSceneryTileIds::CHBSortedList(int allowsDuplicates);
template <> CGSceneryTileIds::~CHBSortedList();

class CGGRJob {
public:
    virtual void execute();

private:
    int m_4[5];
};

class CGGRJobQueue {
public:
    void append(CGGRJob *job) __asm__("FUN_0931ddb4");
};

class CGGRSegmentJob : public CGGRJob {
public:
    CGGRSegmentJob(CGGlobeModels *models);
    virtual void execute();

private:
    CGGlobeModels *m_models;
};

enum { ModelConfiguration = 3 };

template <class T> static inline void append(CHBList<T> &list, const T &value)
{
    list.insert(list.count(), 1, &value);
}

static inline float largestScale(const CGGlobeScaleLevels &levels)
{
    float largest = 0;
    for (int i = 0; i < levels.count(); i++) {
        float scale = 1.0f / levels.at(i).m_scale;
        if (scale > largest)
            largest = scale;
    }
    return largest;
}

static inline float scaleOf(const CGGlobeCamera &camera)
{
    const double *matrix = camera.matrix();
    return sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
}

void CGGlobeRendererBase::updateScenery(CGGRJobQueue *queue)
{
    if (!m_styles || !m_styles->m_scenery || !m_styles->m_scenery->isEnabled())
        return;
    CGSceneryData *scenery = m_styles->m_scenery;
    CHBList<CGSceneryContainerRef> containers;
    CHBList<CGSceneryImageContainerRef> images;
    CGSceneryTileIds tileIds;
    CGSceneryTileIds imageTileIds;
    if (m_models) {
        float largest = largestScale(m_styles->m_style->m_modelScales);
        if (scaleOf(m_styles->m_camera) < largest) {
            const SGGlobeLighting &lighting = m_styles->m_style->m_lighting;
            m_models->setLighting(lighting);
            {
                CHBList<SGRendererTile> tiles;
                SGRendererTile tile;
                tile.m_position = m_styles->carPosition();
                tile.m_scale = scaleOf(m_styles->m_camera);
                append(tiles, tile);
                m_models->setTiles(tiles);
            }
            if (!m_models->hasTiles())
                scenery->discardSceneryTiles();
            if (!m_models->hasImageTiles())
                scenery->discardImageTiles();
            if (scenery->hasNewContainers())
                append(containers, scenery->takeContainer());
            if (scenery->hasNewImages())
                append(images, scenery->takeImage());
            scenery->collectTileIds(&tileIds, &imageTileIds);
            m_context.m_device->m_mutex.lock();
            m_context.m_surface->prepare(m_context.m_device->m_size);
            int configuration = (*m_configurations)[ModelConfiguration];
            m_context.m_surface->setConfiguration(configuration);
            m_models->update(containers, images, tileIds, imageTileIds);
            m_context.m_surface->resetConfiguration();
            m_context.m_device->m_mutex.unlock();
            if (containers.count() || images.count() || m_models->isUpdating())
                queue->append(new CGGRSegmentJob(m_models));
        }
    }
    if (m_landmarks && m_context.m_nameView) {
        CHBList<SGGlobeLandmark> landmarks;
        const CGGlobeScaleLevels &levels = m_styles->m_style->m_modelScales;
        for (int i = 0; i < levels.count(); i++) {
            if (levels.at(i).m_level) {
                m_landmarks->place(landmarks);
                break;
            }
        }
        m_context.m_nameView->setLandmarks(landmarks);
    }
}
