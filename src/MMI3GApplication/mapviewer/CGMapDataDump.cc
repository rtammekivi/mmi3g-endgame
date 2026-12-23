/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: memcpy=0x08049910 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN13CGMapDataDumpC1Ev=0x09263adc _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZNK7CHBListI11TGReferenceI11IGTileLayerEEixEi=0x0925c634 _ZN7CHBListI11TGReferenceI6CGTileEEC1Ev=0x0925d70c _ZN7CHBListI11TGReferenceI6CGTileEED1Ev=0x0925d724 _ZN7CHBListI11TGReferenceI6CGTileEEixEi=0x0925c90c */
#include "CGCollector.h"

typedef unsigned char UInt8;
typedef unsigned short UInt16;

struct CGTileElementAttributes {
    int m_values[4];
    UInt16 m_class;
    UInt8 m_geometry;
    int m_reserved[3];
};

struct CGTilePoint {
    int m_x;
    int m_y;
    int m_attributes[2];
};

class CGMapDataDump {
public:
    enum { MaxPoints = 1000, MaxLines = 999 };

    CGMapDataDump();
    void printReferences() __asm__("FUN_09263b20");
    void printRequests() __asm__("FUN_09263ba4");
    void printHelp() __asm__("FUN_09263c38");
    void dumpTiles() __asm__("FUN_09263d14");
    void execute(unsigned command) __asm__("FUN_092641c4");

private:
    enum { StaticGdb, Poi, Route, Trail, None, DataTypes = None };
    void startDump(int dataType)
    {
        m_dataType = dataType;
        m_layer = 0;
        m_tile = 0;
        m_element = 0;
        m_point = 0;
        dumpTiles();
    }

    int m_lastSingleRequests;
    int m_lastAreaRequests;
    int m_lastFreeRequests;
    int m_singleRequests;
    int m_areaRequests;
    int m_freeRequests;
    int m_dataType;
    int m_layer;
    int m_tile;
    UInt16 m_element;
    UInt16 m_point;
    const CGArea *m_drawArea;
    const CGTileLayerList *m_layers;
    int m_layerCounts[DataTypes];
    int m_references[DataTypes];
    int m_externalReferences[DataTypes];
};

extern const CHBTraceInfo traceMapDataDump __asm__("d_09d83abc");
extern const char s_numberOfLayers[] __asm__("s_099f9688");
extern const char s_layerColumns[] __asm__("s_099f96b0");
extern const char s_referenceColumns[] __asm__("s_099f96e4");
extern const char s_layerCounts[] __asm__("s_099f9718");
extern const char s_requests[] __asm__("s_099f9728");
extern const char s_requestColumns[] __asm__("s_099f9738");
extern const char s_getContainersInArea[] __asm__("s_099f9764");
extern const char s_getSingleContainer[] __asm__("s_099f9780");
extern const char s_freeContainer[] __asm__("s_099f979c");
extern const char s_revision[] __asm__("s_099f97b8");
extern const char s_commandColumns[] __asm__("s_099f97d8");
extern const char s_help0[] __asm__("s_099f97ec");
extern const char s_help1[] __asm__("s_099f9800");
extern const char s_helpStatic[] __asm__("s_099f9814");
extern const char s_helpPoi[] __asm__("s_099f984c");
extern const char s_helpRoute[] __asm__("s_099f9880");
extern const char s_helpTrail[] __asm__("s_099f98b4");
extern const char s_helpContinue[] __asm__("s_099f98e8");
extern const char s_helpLayers[] __asm__("s_099f9904");
extern const char s_helpRequests[] __asm__("s_099f9938");
extern const char s_hints[] __asm__("s_099f9980");
extern const char s_hintInterrupted[] __asm__("s_099f9988");
extern const char s_hintLines[] __asm__("s_099f99c8");
extern const char s_hintContinue[] __asm__("s_099f99f0");
extern const char s_nothingToDump[] __asm__("s_099f9a0c");
extern const char s_noScale[] __asm__("s_099f9a4c");
extern const char s_layerScale[] __asm__("s_099f9a6c");
extern const char s_area[] __asm__("s_099f9a8c");
extern const char s_tile[] __asm__("s_099f9aac");
extern const char s_tooManyPoints[] __asm__("s_099f9ae8");
extern const char s_elementStart[] __asm__("s_099f9afc");
extern const char s_point[] __asm__("s_099f9b1c");
extern const char s_line[] __asm__("s_099f9b30");
extern const char s_noPoints[] __asm__("s_099f9b48");
extern const char s_ready[] __asm__("s_099f9b64");
extern const char s_continue[] __asm__("s_099f9b6c");

unsigned mapDataRevision() __asm__("FUN_0926833c");
int readPoints(IGHydraTile *content, UInt16 element, UInt16 first, int isReversed, unsigned count, CGTilePoint *points) __asm__("FUN_09246dc0");

CGMapDataDump::CGMapDataDump()
    : m_lastSingleRequests(0), m_lastAreaRequests(0), m_lastFreeRequests(0), m_singleRequests(0), m_areaRequests(0), m_freeRequests(0), m_dataType(None),
      m_layer(0), m_tile(0), m_element(0), m_point(0), m_drawArea(0), m_layers(0)
{
    int i = DataTypes;
    while (--i != -1) {
        m_layerCounts[i] = 0;
        m_references[i] = 0;
        m_externalReferences[i] = 0;
    }
}

void CGMapDataDump::printReferences()
{
    CHBTrace trace(&traceMapDataDump);
    trace.info(s_numberOfLayers);
    trace.info(s_layerColumns);
    trace.info(s_referenceColumns);
    for (int i = 0; i < DataTypes; i++)
        trace.info(s_layerCounts, i, m_layerCounts[i], m_references[i], m_externalReferences[i]);
}

void CGMapDataDump::printRequests()
{
    CHBTrace trace(&traceMapDataDump);
    trace.info(s_requests);
    trace.info(s_requestColumns);
    trace.info(s_getContainersInArea, m_areaRequests - m_lastAreaRequests, m_areaRequests);
    trace.info(s_getSingleContainer, m_singleRequests - m_lastSingleRequests, m_singleRequests);
    trace.info(s_freeContainer, m_freeRequests - m_lastFreeRequests, m_freeRequests);
    m_lastSingleRequests = m_singleRequests;
    m_lastAreaRequests = m_areaRequests;
    m_lastFreeRequests = m_freeRequests;
}

void CGMapDataDump::printHelp()
{
    CHBTrace trace(&traceMapDataDump);
    trace.info(s_revision, mapDataRevision());
    trace.info(s_commandColumns);
    trace.info(s_help0);
    trace.info(s_help1);
    trace.info(s_helpStatic);
    trace.info(s_helpPoi);
    trace.info(s_helpRoute);
    trace.info(s_helpTrail);
    trace.info(s_helpContinue);
    trace.info(s_helpLayers);
    trace.info(s_helpRequests);
    trace.info(s_hints);
    trace.info(s_hintInterrupted);
    trace.info(s_hintLines, MaxPoints);
    trace.info(s_hintContinue);
}

static inline int isBefore(const UInt16 &index, unsigned end)
{
    return index < end;
}

static inline int isContinued(int index, int count, int lines)
{
    return index < count && lines <= CGMapDataDump::MaxLines;
}

void CGMapDataDump::dumpTiles()
{
    CHBTrace trace(&traceMapDataDump);
    if (!m_drawArea || !m_layers || m_dataType == None) {
        do {
            trace.warning(s_nothingToDump, m_drawArea == 0, m_layers == 0, m_dataType == None);
        } while (0);
        return;
    }
    int scale = m_drawArea->level();
    if (!scale) {
        trace.warning(s_noScale);
        return;
    }
    trace.info(s_layerScale, scale);
    int last = 0;
    int i = m_drawArea->m_points.count();
    while (--i != -1) {
        trace.info(s_area, m_drawArea->m_points[last].x(), m_drawArea->m_points[last].y(), m_drawArea->m_points[i].x(), m_drawArea->m_points[i].y());
        last = i;
    }
    const CGTileLayerList &layers = m_layers[m_dataType];
    int lines = 0;
    for (; m_layer < layers.count(); m_layer++) {
        IGTileLayer *layer = layers[m_layer].get();
        if (layer->isInScale(scale)) {
            CGTileList tiles;
            layer->collectTiles(tiles);
            for (; m_tile < tiles.count(); m_tile++) {
                CGTile *tile = tiles[m_tile].get();
                trace.info(s_tile, tile->bounds().x(), tile->bounds().y(), tile->bounds().right(), tile->bounds().bottom(), tile->layer()->description()->type(),
                    tile->layer()->description()->id(), tile->identifier(), tile->layer()->description()->minScale(), tile->layer()->description()->maxScale(),
                    tile->isReleasable());
                if (trace.isEnabled(8)) {
                    IGHydraTile *content = tile->content();
                    unsigned elements;
                    const UInt16 *element;
                    for (; element = &m_element, elements = content->elementCount(), *element < elements; m_element++) {
                        CGTileElementAttributes attributes;
                        content->getAttributes(m_element, attributes);
                        unsigned count = content->pointCount(m_element);
                        if (m_point < count) {
                            count = static_cast<UInt16>(count - m_point);
                            if (count > MaxPoints) {
                                trace.warning(s_tooManyPoints, count);
                                count = MaxPoints;
                            }
                            CGTilePoint points[MaxPoints];
                            count = readPoints(content, m_element, m_point, 0, count, points);
                            if (count) {
                                CGTilePoint previous = points[0];
                                trace.info(s_elementStart, previous.m_x, previous.m_y, m_element);
                                int k;
                                for (k = 1; isContinued(k, count, lines); k++, lines++) {
                                    switch (attributes.m_geometry) {
                                    case 1:
                                    case 4:
                                    case 5:
                                        trace.info(s_point, points[k].m_x, points[k].m_y);
                                        break;
                                    case 2:
                                        trace.info(s_line, previous.m_x, previous.m_y, points[k].m_x, points[k].m_y);
                                        previous = points[k];
                                        break;
                                    }
                                }
                                if (lines > MaxLines) {
                                    m_point = k - 1;
                                    break;
                                }
                            } else {
                                trace.warning(s_noPoints, m_element);
                            }
                            m_point = 0;
                        }
                    }
                    if (lines > MaxLines)
                        break;
                    m_element = 0;
                }
            }
            if (lines > MaxLines)
                break;
            m_tile = 0;
        }
    }
    if (lines <= MaxLines)
        trace.info(s_ready);
    else
        trace.info(s_continue);
}

void CGMapDataDump::execute(unsigned command)
{
    CHBTrace trace(&traceMapDataDump);
    switch (command) {
    case 0:
        printHelp();
        break;
    case 1:
        printHelp();
        break;
    case 2:
        startDump(StaticGdb);
        break;
    case 3:
        startDump(Poi);
        break;
    case 4:
        startDump(Route);
        break;
    case 5:
        startDump(Trail);
        break;
    case 20:
        dumpTiles();
        break;
    case 21:
        printReferences();
        break;
    case 22:
        printRequests();
        break;
    default:
        printHelp();
    }
}
