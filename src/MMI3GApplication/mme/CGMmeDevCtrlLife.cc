/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringD1Ev=0x08077774 _ZdlPv=0x0807e414 _ZN12CGMmeDevCtrlC1EP10CMmeConfig=0x083d3f00 _ZN12CGMmeDevCtrlD1Ev=0x083d3b40 _ZN12CGMmeDevCtrlD0Ev=0x083d39b4 _ZTV12CGMmeDevCtrl=0x094f86e4 _ZN19CHBDeviceControllerC2Ev=0x08075388 _ZN19CHBDeviceControllerD2Ev=0x080753b4 _ZN23CGMmeGlobalOnOffActionsC2Ev=0x083d4754 _ZN23CGMmeGlobalOnOffActionsD2Ev=0x083d4770 _ZN17CMmeEventReceiverC2Ev=0x083d3c94 _ZN17CMmeEventReceiverD2Ev=0x083d3944 _ZN24CMediaCopyStatusReceiverC2Ev=0x083d3cb8 _ZN24CMediaCopyStatusReceiverD2Ev=0x083d3964 _ZN16CHBTimerReceiverC2Ev=0x0808581c _ZN16CHBTimerReceiverD2Ev=0x080857fc _ZN7CMmeApiC1ERK9CHBStringS2_ijj=0x08f95a20 _ZN7CMmeApiD1Ev=0x08f95c60 _ZN15CGMmeGlobalImplC1EP12CGMmeDevCtrlP7CMmeApi=0x083e4674 _ZN15CGMmeGlobalImplD1Ev=0x083e45fc _ZN12CGMmeRipImplC1EP12CGMmeDevCtrlP7CMmeApi=0x083d8f08 _ZN12CGMmeRipImplD1Ev=0x083d8dd8 _ZN11CGMmeDBImplC1EP12CGMmeDevCtrl=0x083d6a14 _ZN11CGMmeDBImplD1Ev=0x083d68d8 _ZN22CMmeDatabaseConnectionC1EP12CGMmeDevCtrl=0x083e2660 _ZN22CMmeDatabaseConnectionD1Ev=0x083e2604 _ZN13CMmeHddClientC1EP12CGMmeDevCtrl=0x083e1ab8 _ZN13CMmeHddClientD1Ev=0x083e1b3c _ZN11CHBJobQueueC1EPKci=0x08c77d14 _ZN11CHBJobQueueD1Ev=0x08c779a4 _ZN18CMmeReconnectTimerC1EP16CHBTimerReceiver=0x08094968 _ZN18CMmeReconnectTimerD1Ev=0x08094ab4 _ZN12CGMmeOnOffIfC1EP12CGMmeDevCtrl=0x083d5cec _ZN12CGMmeOnOffIfD1Ev=0x083d5d1c _ZN19CGMmeGlobalOnOffFSMC1EP23CGMmeGlobalOnOffActions=0x083d4c08 _ZN19CGMmeGlobalOnOffFSMD1Ev=0x083d4bb4 _ZN15CMmeAudioSourceC1EP12CGMmeDevCtrl=0x083e2218 */
#include "CGMmeDevCtrl.h"

extern const char sGlobalCtrl[] __asm__("s_094f8c84");
extern const char sJobWorker[] __asm__("s_094f8c90");
extern const char sJobAbortWorker[] __asm__("s_094f8ca4");

CGMmeDevCtrl::CGMmeDevCtrl(CMmeConfig *config)
    : m_config(config), m_api(config->m_mmeDevice.c_str(), sGlobalCtrl, m_config->mmePriority(), 0, 0),
      m_global(this, &m_api), m_rip(this, &m_api), m_databaseImpl(this), m_database(this), m_hdd(this),
      m_audioSource(0), m_pollingWorker(0x7fff), m_eventWorker(0x7fff), m_jobs(sJobWorker, 1),
      m_abortJobs(sJobAbortWorker, 1), m_state(0), m_isInitialized(0), m_timer(this), m_onOffIf(this), m_fsm(this)
{
    if (m_config->m_useAudioManagement)
        m_audioSource = new CMmeAudioSource(this);
    m_fsm.start();
    initialize();
}

CGMmeDevCtrl::~CGMmeDevCtrl()
{
    deinitialize(0);
    if (m_audioSource) {
        delete m_audioSource;
        m_audioSource = 0;
    }
}
