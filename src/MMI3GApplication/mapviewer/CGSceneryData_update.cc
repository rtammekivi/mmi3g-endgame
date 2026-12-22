/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __movstrSI12_i4=0x0804d180 __sdivsi3_i4=0x08048e3c _ZN11CHBMapEntryIjjEC1ERKjS2_=0x08073f18 _ZN11CHBMapEntryIjjED1Ev=0x08052edc _ZN12CHBMutexPairC1Eii=0x080847d8 _ZN13CGSceneryData12requestAreasEv=0x08d17fac _ZN13CGSceneryData12updateLayersEv=0x08d18ca0 _ZN13CGSceneryData14cancelRequestsEj=0x08d14af0 _ZN13CGSceneryDataC1Eijj=0x08d151d4 _ZN13CHBSortedListI11CHBMapEntryIjjE17CHBCompareEntriesIS1_14CHBCompareKeysIjEEE12insertSortedERKS1_=0x0807520c _ZN13CHBSortedListIP23CGSceneryImageContainer21CGCompareContainerIdsEC1Ei=0x08d12e9c _ZN7CHBListI11CHBMapEntryIjjEE6resizeEiRKS1_=0x08d18c1c _ZN7CHBListI16CGSceneryRequestEC2Ev=0x08d12c58 _ZN7CHBListI25CGSceneryContainerPointerI18CGSceneryContainerEEC1Ev=0x08d12fc8 _ZN7CHBListI25CGSceneryContainerPointerI23CGSceneryImageContainerEEC1Ev=0x08d12fe0 _ZN7CHBListIiE4swapERS0_=0x080d6ba8 _ZN7CHBListIiE6insertEiiPKi=0x0806bdc8 _ZN7CHBListIiEC2Ei=0x08069378 _ZN7CHBListIiEC2Ev=0x08073e7c _ZN7CHBListIiED2Ev=0x0804d504 _ZN7CHBListIiEixEi=0x0806baf8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV13CGSceneryData=0x098309ec _ZTV15CGHydraListener=0x0956e7e0 _ZTV21CGHydraClientListener=0x09830b98 _ZTV23CGSceneryContainerOwner=0x09830ba4 _ZN11CHBMapEntryIjjEC1Ev=0x080742f4 _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN18CGSceneryAreaTableC1Ev=0x08d151bc _ZN19CGSceneryLayerTableC1Ev=0x08074368 _ZN20CGSceneryImagesTableC1Ev=0x08d15114 _ZN22CGSceneryImageListenerC2Ev=0x08d12cf4 _ZN24CGSceneryReleaseListenerC2Ev=0x08d12cd0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGSceneryData.h"

extern const CHBTraceInfo d_updateLayers __asm__("d_09d0ccbc");
extern const char s_oldLayers[] __asm__("s_0983104c");
extern const char s_layer[] __asm__("s_09831060");
extern const char s_newLayer[] __asm__("s_09831068");
extern const char s_sceneryLayer[] __asm__("s_0983107c");
extern const char s_imageLayer[] __asm__("s_098310a4");
extern const char s_unknownLayer[] __asm__("s_098310bc");
extern const char s_lostLayer[] __asm__("s_098310d4");
extern const char s_newLayers[] __asm__("s_098310e4");

CGSceneryData::CGSceneryData(int owner, unsigned containerLimit, unsigned imageLimit)
    : m_mutex(1, 0), m_client(0), m_isEnabled(1), m_owner(owner), m_containerLimit(containerLimit), m_isDiscarding(0),
      m_imageLimit(imageLimit), m_currentRequest(-1), m_isRequesting(0), m_isUpdated(0)
{
    registerReleaseListener(this);
    registerImageListener(this);
}

void CGSceneryData::updateLayers()
{
    CHBTrace trace(&d_updateLayers);
    int isChanged = 0;
    CGSceneryLayerIdList layers(m_layers.count());
    if (trace.isEnabled(8)) {
        trace.info(s_oldLayers);
        for (int i = 0; i < m_layers.count(); i++)
            trace.info(s_layer, m_layers[i]);
    }
    m_layerLods.resize(0, CGSceneryLayerEntry());
    if (m_client) {
        int state = m_client->state();
        CGHydraLayerProviderList &providers = m_client->providers();
        if (state == 2) {
            for (int i = 0; i < providers.count(); i++) {
                CGHydraLayer *scenery = providers[i]->sceneryLayer();
                CGHydraLayer *image = providers[i]->imageLayer();
                CGHydraLayer *layer = scenery ? scenery : image;
                if (layer) {
                    if (m_layers.indexOf(layer->id()) < 0) {
                        isChanged = 1;
                        trace.info(s_newLayer);
                    }
                    if (scenery) {
                        trace.info(s_sceneryLayer, scenery->id(), scenery->lods());
                        m_layerLods.insertSorted(CGSceneryLayerEntry(scenery->id(), scenery->lods()));
                    } else if (image) {
                        trace.info(s_imageLayer, image->id());
                    } else {
                        trace.error(s_unknownLayer);
                    }
                    int id = layer->id();
                    layers.insert(layers.count(), 1, &id);
                }
            }
        }
    }
    for (int i = 0; i < m_layers.count(); i++) {
        if (layers.indexOf(m_layers[i]) < 0) {
            trace.info(s_lostLayer, m_layers[i]);
            cancelRequests(m_layers[i]);
        }
    }
    m_layers.swap(layers);
    if (trace.isEnabled(8)) {
        trace.info(s_newLayers);
        for (int i = 0; i < m_layers.count(); i++)
            trace.info(s_layer, m_layers[i]);
    }
    if (isChanged) {
        postStatus(0);
        requestAreas();
    }
}
