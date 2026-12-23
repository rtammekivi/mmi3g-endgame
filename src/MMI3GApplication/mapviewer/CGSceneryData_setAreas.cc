/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN11CHBMapEntryIj7CHBListI12CScreenPointEEC1ERKjRKS2_=0x08d149a0 _ZN11CHBMapEntryIj7CHBListI12CScreenPointEED1Ev=0x08d131f8 _ZN13CGSceneryData11requestNextEv=0x08d17b70 _ZN13CGSceneryData12requestAreasEv=0x08d17fac _ZN7CHBListI12CScreenPointE6insertEiiPKS0_=0x08d16108 _ZN7CHBListI12CScreenPointEC1Ei=0x08d13198 _ZN7CHBListI12CScreenPointEC1Ev=0x08d12aa8 _ZN7CHBListI12CScreenPointED1Ev=0x08d12e04 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZNK13CHBSortedListI11CHBMapEntryIj7CHBListI12CScreenPointEE17CHBCompareEntriesIS4_14CHBCompareKeysIjEEE4findERKS4_=0x08d18774 _ZNK7CHBListI11CHBMapEntryIjS_I12CScreenPointEEEixEi=0x08d14610 _ZNK7CHBListI12CScreenPointEixEi=0x08d133ec _ZN13CGSceneryData8setAreasERK13CHBSortedListI11CHBMapEntryIj7CHBListI12CScreenPointEE17CHBCompareEntriesIS5_14CHBCompareKeysIjEEE=0x08d19ae0 _ZN7CHBListI11CHBMapEntryIjS_I12CScreenPointEEE6removeEii=0x08d1688c _ZN7CHBListI12CScreenPointEaSERKS1_=0x08d149bc _ZN7CHBListI12CScreenPointEixEi=0x08d136b0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_setAreas __asm__("d_09d0cd04");
extern const char s_areaObsolete[] __asm__("s_09831148");
extern const char s_settingArea[] __asm__("s_09831164");
extern const char s_wgsPoint[] __asm__("s_09831180");
extern const char s_areaChanged[] __asm__("s_0983119c");
extern const char s_wgsScaledPoint[] __asm__("s_098311ac");

int roundToInteger(double value) __asm__("FUN_09259a98");
int orientation(const CScreenPoint &a, const CScreenPoint &b, const CScreenPoint &c) __asm__("FUN_092592d8");
void setArea(CGSceneryAreaTable *table, const unsigned &lods, const CGSceneryArea &area) __asm__("FUN_08d18aec");

static inline int findArea(const CGSceneryAreaMap &table, const unsigned &lods)
{
    return table.find(CGSceneryAreaEntry(lods, CGSceneryArea()));
}

struct CGSceneryVector {
    CGSceneryVector(double x, double y) : m_x(x), m_y(y) {}
    CGSceneryVector &operator+=(const CGSceneryVector &other)
    {
        m_x += other.m_x;
        m_y += other.m_y;
        return *this;
    }

    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

void CGSceneryData::setAreas(const CGSceneryAreaMap &areas)
{
    CHBTrace trace(&d_setAreas);
    traceCoverage();
    {
        CGSceneryLock lock(&m_mutex);
        for (int i = 0; i < m_layerAreas.count(); i++) {
            if (findArea(areas, m_layerAreas.at(i).key()) < 0) {
                trace.info(s_areaObsolete, m_layerAreas.at(i).key());
                m_layerAreas.remove(i, i);
            }
        }
    }
    int isUpdated = 0;
    for (int i = 0; i < areas.count(); i++) {
        unsigned lods = areas.at(i).key();
        const CGSceneryArea &area = areas.at(i).m_value;
        trace.info(s_settingArea, lods);
        int isChanged = 0;
        if (area.count() > 2) {
            CGSceneryVector centre(0, 0);
            double weight = 1.0 / area.count();
            for (int j = 0; j < area.count(); j++) {
                if (trace.isEnabled(64))
                    trace.debug(s_wgsPoint, area[j].x() / 100, area[j].y() / 100);
                centre += CGSceneryVector(area[j].x() * weight, area[j].y() * weight);
            }
            CGSceneryArea previous;
            {
                CGSceneryLock lock(&m_mutex);
                int index = findArea(m_layerAreas, lods);
                if (index >= 0)
                    previous = m_layerAreas.at(index).m_value;
            }
            if (area.count() == previous.count()) {
                CScreenPoint last(previous[previous.count() - 1].x(), previous[previous.count() - 1].y());
                CScreenPoint middle(roundToInteger(centre.x()), roundToInteger(centre.y()));
                CScreenPoint next(previous[0].x(), previous[0].y());
                int side = orientation(last, next, middle) > 0;
                for (int j = 0; j < previous.count(); j++) {
                    next = previous[j];
                    double previousX = next.x() - centre.x();
                    double previousY = next.y() - centre.y();
                    double x = area[j].x() - centre.x();
                    double y = area[j].y() - centre.y();
                    double distance = (x * x + y * y) * 4.0;
                    if (previousX * previousX + previousY * previousY > distance) {
                        isChanged = 1;
                        break;
                    }
                    for (int k = 0; k < area.count(); k++) {
                        if ((orientation(last, next, area[k]) > 0) != side) {
                            isChanged = 1;
                            break;
                        }
                    }
                    last = next;
                }
            } else {
                isChanged = 1;
            }
            if (isChanged) {
                trace.info(s_areaChanged);
                CGSceneryArea scaled(area.count());
                for (int j = 0; j < area.count(); j++) {
                    double x = area[j].x() - centre.x();
                    double y = area[j].y() - centre.y();
                    CScreenPoint point(roundToInteger(centre.x() + x * 1.2), roundToInteger(centre.y() + y * 1.2));
                    scaled.insert(scaled.count(), 1, &point);
                    if (trace.isEnabled(64))
                        trace.debug(s_wgsScaledPoint, scaled[j].x() / 100, scaled[j].y() / 100);
                }
                CGSceneryLock lock(&m_mutex);
                setArea(&m_layerAreas, lods, scaled);
                setArea(&m_viewAreas, lods, area);
                isUpdated = 1;
            }
        } else {
            CGSceneryLock lock(&m_mutex);
            setArea(&m_layerAreas, lods, area);
            setArea(&m_viewAreas, lods, area);
        }
    }
    if (isUpdated) {
        CGSceneryLock lock(&m_mutex);
        requestAreas();
    } else {
        CGSceneryLock lock(&m_mutex);
        if (!m_isRequesting)
            requestNext();
    }
}
