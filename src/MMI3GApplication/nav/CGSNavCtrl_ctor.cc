/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN10CGSNavCtrlC1EP21CGSNavDialogueContext=0x08dbc3bc _ZN10CGSNavCtrlD0Ev=0x08dbbfcc _ZTV10CGSNavCtrl=0x0984faac _ZdlPv=0x0807e414 _ZN9CHBStringD1Ev=0x08077774 _ZN12CNavLocationC1Ev=0x08343ed8 _ZN12CNavLocationD1Ev=0x080ff20c _ZN15CGSNavPoiIdListC1Ev=0x0868ada4 _ZN15CGSNavPoiIdListD1Ev=0x0868a6d4 _ZN10CGSNavDataC2Ev=0x08dbb3b8 _ZN10CGSNavDataD2Ev=0x08dbb1a4 _ZN10CGSNavStubC2Ev=0x08dce634 _ZN10CGSNavStubD2Ev=0x08dce600 _ZN19CGSNavFirstStrategyC1Ev=0x08db8aa8 _ZN18CGSNavTextStrategyC1Ev=0x08db853c _ZN18CGSNavTextStrategyD1Ev=0x08db8554 _ZN18CGSNavFileStrategyC1Ev=0x08db8588 _ZN18CGSNavFileStrategyD1Ev=0x08db85a0 _ZN16CGSNavIdStrategyC1Ev=0x08db85d4 _ZN16CGSNavIdStrategyD1Ev=0x08db85ec _ZN22CGSNavCategoryStrategyC1Ev=0x08db8ac0 _ZN19CGSNavBrandStrategyC1Ev=0x08db8ad8 _ZN18CGSNavNameStrategyC1Ev=0x08db8af0 _ZN22CGSNavVicinityStrategyC1Ev=0x08db8b08 _ZN19CGSNavRouteStrategyC1Ev=0x08db8b20 _ZN21CGSNavDefaultStrategyC1Ev=0x08db8b38 _ZN11CGSNavStateC1EP21CGSNavDialogueContext=0x08dbb960 _ZN11CGSNavStateD1Ev=0x08db8b50 _ZN22CGSNavDestinationStateC1EP21CGSNavDialogueContext=0x08dbb9f8 _ZN22CGSNavDestinationStateD1Ev=0x08dbb9c8 _ZN15CGSNavFileStateC1EP21CGSNavDialogueContext=0x08dbbb10 _ZN15CGSNavFileStateD1Ev=0x08dbbae0 _ZN19CGSNavFileInfoStateC1EP21CGSNavDialogueContext=0x08dbbcc8 _ZN19CGSNavFileInfoStateD1Ev=0x08dbbc8c _ZN21CGSNavFileStatusStateC1EP21CGSNavDialogueContext=0x08dbbe1c _ZN21CGSNavFileStatusStateD1Ev=0x08dbbdec _ZN22CGSNavApplicationStateC1EP21CGSNavDialogueContext=0x08dbc334 _ZN22CGSNavApplicationStateD1Ev=0x08dbbf90 */
#include "CGSNavCtrlObject.h"

extern const GSNavCtrlCallback onLastDestinations __asm__("d_09850464");
extern const GSNavCtrlCallback onFileInfo __asm__("d_0985046c");
extern const GSNavCtrlCallback onFileStatus __asm__("d_09850474");
extern const GSNavCtrlCallback onFile __asm__("d_0985047c");
extern const GSNavCtrlCallback onSetDestination __asm__("d_09850484");
extern const GSNavCtrlCallback onCheckLocation __asm__("d_0985048c");
extern const GSNavCtrlCallback onPoiAttribute __asm__("d_09850494");
extern const GSNavCtrlCallback onCheckPoiAttribute __asm__("d_0985049c");
extern const GSNavCtrlCallback onDestinationId __asm__("d_098504a4");
extern const GSNavCtrlCallback onGetFile __asm__("d_098504ac");
extern const GSNavCtrlCallback onGetDestination __asm__("d_098504b4");
extern const GSNavCtrlCallback onClearLocation __asm__("d_098504bc");
extern const GSNavCtrlCallback onMode __asm__("d_098504c4");
extern const GSNavCtrlCallback onInfo __asm__("d_098504cc");
extern const GSNavCtrlCallback onDetail __asm__("d_098504d4");
extern const GSNavCtrlCallback onPoiInfo __asm__("d_098504dc");
extern const GSNavCtrlCallback onClearPoiAttribute __asm__("d_098504e4");
extern const GSNavCtrlCallback onApplication __asm__("d_098504ec");

CGSNavCtrl::CGSNavCtrl(CGSNavDialogueContext *context)
    : m_context(context), m_statusType(0), m_statusCommand(0), m_fileState(context), m_setDestinationState(context), m_checkLocationState(context), m_destinationIdState(context), m_getFileState(context), m_modeState(context), m_infoState(context), m_detailState(context), m_poiInfoState(context), m_clearLocationState(context), m_getDestinationState(context), m_lastDestinationsState(context), m_poiAttributeState(context), m_checkPoiAttributeState(context), m_clearPoiAttributeState(context), m_fileInfoState(context), m_fileStatusState(context), m_applicationState(context), m_applicationCallback(0)
{
    m_poiStrategies[0] = &m_categoryStrategy;
    m_poiStrategies[1] = &m_brandStrategy;
    m_poiStrategies[2] = &m_vicinityStrategy;
    m_poiStrategies[3] = &m_nameStrategy;
    m_poiStrategies[5] = &m_routeStrategy;
    m_poiStrategies[4] = &m_firstStrategy;
    m_strategies[0] = &m_fileStrategy;
    m_strategies[1] = &m_textStrategy;
    m_strategies[2] = &m_idStrategy;
    m_lastDestinationsState.setCallbacks(this, onLastDestinations, 0, 0);
    m_fileInfoState.setCallbacks(this, onFileInfo, 0, 0);
    m_fileStatusState.setCallbacks(this, onFileStatus, 0, 0);
    m_fileState.setCallbacks(this, onFile, 0, 0);
    m_setDestinationState.setCallbacks(this, onSetDestination, 0, 0);
    m_checkLocationState.setCallbacks(this, onCheckLocation, 0, 0);
    m_poiAttributeState.setCallbacks(this, onPoiAttribute, 0, 0);
    m_checkPoiAttributeState.setCallbacks(this, onCheckPoiAttribute, 0, 0);
    m_destinationIdState.setCallbacks(this, onDestinationId, 0, 0);
    m_getFileState.setCallbacks(this, onGetFile, 0, 0);
    m_getDestinationState.setCallbacks(this, onGetDestination, 0, 0);
    m_clearLocationState.setCallbacks(this, onClearLocation, 0, 0);
    m_modeState.setCallbacks(this, onMode, 0, 0);
    m_infoState.setCallbacks(this, onInfo, 0, 0);
    m_detailState.setCallbacks(this, onDetail, 0, 0);
    m_poiInfoState.setCallbacks(this, onPoiInfo, 0, 0);
    m_clearPoiAttributeState.setCallbacks(this, onClearPoiAttribute, 0, 0);
    m_applicationState.setCallbacks(this, onApplication, 0, 0);
    m_destinationLocation = 0;
    m_poiAttributeLocation = &m_poiLocation;
    m_defaultLocation = 0;
}

CGSNavCtrl::~CGSNavCtrl()
{
    m_context = 0;
    m_statusCommand = 0;
}
