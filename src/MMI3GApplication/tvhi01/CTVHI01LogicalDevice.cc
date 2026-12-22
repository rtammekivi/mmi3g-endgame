/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN20CTVLogicalDeviceBaseC2EhhP16CMostEventClient=0x08c6ed74 _ZTV20CTVHI01LogicalDevice=0x0997c0a4 _ZN20CTVHI01LogicalDeviceC1EtP16CMostEventClient=0x0902709c _ZN19CTVTuneDownFunctionC1Ev=0x09020448 _ZN17CTVTuneUpFunctionC1Ev=0x09020754 _ZN11CTVArray207C1Ev=0x09024810 _ZN17CTVSourceFunctionC1Ev=0x09020a60 _ZN23CTVSwitchSourceFunctionC1Ev=0x09020bfc _ZN22CTVAudioFormatFunctionC1Ev=0x09020eb8 _ZN18CTVFixModeFunctionC1Ev=0x090210cc _ZN17CTVAvNormFunctionC1Ev=0x090212dc _ZN26CTVNormAreaSubListFunctionC1Ev=0x090214f0 _ZN22CTVProgramListFunctionC1Ev=0x09024710 _ZN17CTVTuneToFunctionC1Ev=0x090216fc _ZN23CTVTunedProgramFunctionC1Ev=0x09021a50 _ZN23CTVTerminalModeFunctionC1Ev=0x090221c8 _ZN25CTVKeyPanelStatusFunctionC1Ev=0x090223f0 _ZN19CTVNormAreaFunctionC1Ev=0x090225cc _ZN19CTVNormListFunctionC1Ev=0x090227e0 _ZN20CTVAutostoreFunctionC1Ev=0x090229e4 _ZN18CTVEpgModeFunctionC1Ev=0x09022ce0 _ZN22CTVEpgProgressFunctionC1Ev=0x09022ef4 _ZN18CTVEpgListFunctionC1Ev=0x090245c4 _ZN21CTVEpgDetailsFunctionC1Ev=0x090230c8 _ZN19CTVKeyPressFunctionC1Ev=0x09023b44 _ZN25CTVPresetKeyPanelFunctionC1Ev=0x09023dbc _ZN18CTVDDATurnFunctionC1Ev=0x09023f98 _ZN18CTVEwsListFunctionC1Ev=0x09024218 */
#include "CTVHI01LogicalDevice.h"

CTVHI01LogicalDevice::CTVHI01LogicalDevice(unsigned short key, CMostEventClient *client)
    : CTVLogicalDeviceBase(key >> 8, key, client)
{
    registerProperties(255);
}

void CTVHI01LogicalDevice::registerProperties(unsigned)
{
    m_tuneDown.setFblock(this);
    m_tuneUp.setFblock(this);
    m_array207.setFblock(this);
    m_source.setFblock(this);
    m_switchSource.setFblock(this);
    m_audioFormat.setFblock(this);
    m_fixMode.setFblock(this);
    m_avNorm.setFblock(this);
    m_normAreaSubList.setFblock(this);
    m_programList.setFblock(this);
    m_tuneTo.setFblock(this);
    m_tunedProgram.setFblock(this);
    m_terminalMode.setFblock(this);
    m_keyPanelStatus.setFblock(this);
    m_normArea.setFblock(this);
    m_normList.setFblock(this);
    m_autostore.setFblock(this);
    m_epgMode.setFblock(this);
    m_epgProgress.setFblock(this);
    m_epgList.setFblock(this);
    m_epgDetails.setFblock(this);
    m_keyPress.setFblock(this);
    m_presetKeyPanel.setFblock(this);
    m_ddaTurn.setFblock(this);
    m_ewsList.setFblock(this);
    unsigned short id = 0;
    id = m_tuneDown.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_tuneDown);
    id = m_tuneUp.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_tuneUp);
    id = m_array207.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_array207);
    id = m_source.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_source);
    id = m_switchSource.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_switchSource);
    id = m_audioFormat.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_audioFormat);
    id = m_fixMode.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_fixMode);
    id = m_avNorm.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_avNorm);
    id = m_normAreaSubList.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_normAreaSubList);
    id = m_programList.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_programList);
    id = m_tuneTo.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_tuneTo);
    id = m_tunedProgram.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_tunedProgram);
    id = m_terminalMode.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_terminalMode);
    id = m_keyPanelStatus.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_keyPanelStatus);
    id = m_normArea.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_normArea);
    id = m_normList.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_normList);
    id = m_autostore.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_autostore);
    id = m_epgMode.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_epgMode);
    id = m_epgProgress.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_epgProgress);
    id = m_epgList.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_epgList);
    id = m_epgDetails.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_epgDetails);
    id = m_keyPress.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_keyPress);
    id = m_presetKeyPanel.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_presetKeyPanel);
    id = m_ddaTurn.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_ddaTurn);
    id = m_ewsList.functionId();
    if (m_properties.find(id) != -1)
        m_properties.remove(id);
    m_properties.insert(id, &m_ewsList);
}
