/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN6CGTileC1EP11IGHydraTileRKyRK6SGAreaRK11TGReferenceI11IGTileLayerEP13IGHydraClientPv=0x09262fe8 _ZN12CGTileUpdate12processEventEPKi=0x092685a0 _ZN12CGTileUpdateC1EP13IGHydraClientRK11TGReferenceI11IGTileLayerEP11IGCollectorRKySA_RK6SGAreai=0x0926847c _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZTV12CGTileUpdate=0x099faa00 _Znwj=0x0807e738 memcpy=0x08049910 */
#include "CGLayer.h"

extern const CHBTraceInfo traceCreate __asm__("d_09d83c10");
extern const CHBTraceInfo traceProcessEvent __asm__("d_09d83c04");
extern const char s_tileUpdateThisLayerLayer[] __asm__("s_099faa14");
extern const char s_tileUpdateEventRunningHandle[] __asm__("s_099faa48");
extern const char s_tileUpdateUnexpectedRequestResult[] __asm__("s_099faa80");
extern const char s_CGTileUpdate_cpp[] __asm__("s_099faab8");
extern const char s_tileUpdateUnexpectedRequestResult2[] __asm__("s_099faacc");

enum { Event_Response = 512, Event_Timeout = 514 };
enum { Listener_Tile = 0x80000001 };

class IGHydraTileAccessor {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual IGHydraTile *content();
};

static inline CGTile *createTile(IGHydraTile *content, const unsigned long long &id, const SGArea &area, const CGTileLayerPointer &layer,
                                 IGHydraClient *client, IGCollector *collector)
{
    return new CGTile(content, id, area, layer, client, collector);
}

CGTileUpdate::CGTileUpdate(IGHydraClient *client, const CGTileLayerPointer &layer, IGCollector *collector, const unsigned long long &tile,
                           const unsigned long long &outdated, const SGArea &area, int isTileUpdate)
    : m_client(client), m_collector(collector), m_layer(layer), m_tile(tile), m_outdated(outdated), m_area(area), m_isTileUpdate(isTileUpdate),
      m_isRunning(1)
{
    CHBTrace trace(&traceCreate);
    trace.info(s_tileUpdateThisLayerLayer, this, layer.get(), layer->id());
    m_client->requestTile(this, layer->id(), tile);
}

void CGTileUpdate::processEvent(const int *event)
{
    CHBTrace trace(&traceProcessEvent);
    trace.info(s_tileUpdateEventRunningHandle, event[0], m_isRunning, m_layer->id(), m_layer->dataType());
    if (m_isRunning) {
        switch (event[0]) {
        case Event_Response:
        case Event_Timeout:
            if (event[1] == Listener_Tile) {
                IGHydraTileAccessor *accessor = m_client->tile();
                if (!accessor) {
                    trace.error(s_tileUpdateUnexpectedRequestResult);
                } else {
                    IGHydraTile *content = accessor->content();
                    if (!content)
                        hbAssertFailed(101, s_CGTileUpdate_cpp);
                    else
                        m_layer->addTile(createTile(content, m_tile, m_area, m_layer, m_client, m_collector), m_outdated, m_isTileUpdate);
                }
            } else {
                hbAssertFailed(116, s_CGTileUpdate_cpp);
            }
            break;
        default:
            trace.warning(s_tileUpdateUnexpectedRequestResult2, event[0]);
            break;
        }
    }
    m_layer->tileUpdateDone(this, m_isTileUpdate);
    delete this;
}
