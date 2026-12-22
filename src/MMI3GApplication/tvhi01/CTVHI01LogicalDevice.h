#ifndef CTVHI01LOGICALDEVICE_H
#define CTVHI01LOGICALDEVICE_H

#include "../most/CMostFblock.h"
#include "CTVHI01Functions.h"

#pragma interface

class CMostEventClient;

class CTVTuneDownFunction : public CMostPropertyBase {
public:
    CTVTuneDownFunction();
    virtual ~CTVTuneDownFunction();
    int m_4[118];
};

class CTVTuneUpFunction : public CMostPropertyBase {
public:
    CTVTuneUpFunction();
    virtual ~CTVTuneUpFunction();
    int m_4[118];
};

class CTVSourceFunction : public CMostPropertyBase {
public:
    CTVSourceFunction();
    virtual ~CTVSourceFunction();
    int m_4[111];
};

class CTVSwitchSourceFunction : public CMostPropertyBase {
public:
    CTVSwitchSourceFunction();
    virtual ~CTVSwitchSourceFunction();
    int m_4[113];
};

class CTVAudioFormatFunction : public CMostPropertyBase {
public:
    CTVAudioFormatFunction();
    virtual ~CTVAudioFormatFunction();
    int m_4[111];
};

class CTVFixModeFunction : public CMostPropertyBase {
public:
    CTVFixModeFunction();
    virtual ~CTVFixModeFunction();
    int m_4[110];
};

class CTVAvNormFunction : public CMostPropertyBase {
public:
    CTVAvNormFunction();
    virtual ~CTVAvNormFunction();
    int m_4[111];
};

class CTVNormAreaSubListFunction : public CMostPropertyBase {
public:
    CTVNormAreaSubListFunction();
    virtual ~CTVNormAreaSubListFunction();
    int m_4[122];
};

class CTVTuneToFunction : public CMostPropertyBase {
public:
    CTVTuneToFunction();
    virtual ~CTVTuneToFunction();
    int m_4[124];
};

class CTVTerminalModeFunction : public CMostPropertyBase {
public:
    CTVTerminalModeFunction();
    virtual ~CTVTerminalModeFunction();
    int m_4[117];
};

class CTVKeyPanelStatusFunction : public CMostPropertyBase {
public:
    CTVKeyPanelStatusFunction();
    virtual ~CTVKeyPanelStatusFunction();
    int m_4[111];
};

class CTVNormAreaFunction : public CMostPropertyBase {
public:
    CTVNormAreaFunction();
    virtual ~CTVNormAreaFunction();
    int m_4[111];
};

class CTVNormListFunction : public CMostPropertyBase {
public:
    CTVNormListFunction();
    virtual ~CTVNormListFunction();
    int m_4[122];
};

class CTVAutostoreFunction : public CMostPropertyBase {
public:
    CTVAutostoreFunction();
    virtual ~CTVAutostoreFunction();
    int m_4[118];
};

class CTVEpgModeFunction : public CMostPropertyBase {
public:
    CTVEpgModeFunction();
    virtual ~CTVEpgModeFunction();
    int m_4[110];
};

class CTVEpgProgressFunction : public CMostPropertyBase {
public:
    CTVEpgProgressFunction();
    virtual ~CTVEpgProgressFunction();
    int m_4[111];
};

class CTVKeyPressFunction : public CMostPropertyBase {
public:
    CTVKeyPressFunction();
    virtual ~CTVKeyPressFunction();
    int m_4[123];
};

class CTVPresetKeyPanelFunction : public CMostPropertyBase {
public:
    CTVPresetKeyPanelFunction();
    virtual ~CTVPresetKeyPanelFunction();
    int m_4[111];
};

class CTVDDATurnFunction : public CMostPropertyBase {
public:
    CTVDDATurnFunction();
    virtual ~CTVDDATurnFunction();
    int m_4[123];
};

class CTVEwsListFunction : public CMostPropertyBase {
public:
    CTVEwsListFunction();
    virtual ~CTVEwsListFunction();
    int m_4[111];
};

class CTVLogicalDeviceBase : public CMostFblock {
public:
    CTVLogicalDeviceBase(unsigned char instance, unsigned char fblock, CMostEventClient *client);
    virtual ~CTVLogicalDeviceBase();
};

class CTVHI01LogicalDevice : public CTVLogicalDeviceBase {
public:
    CTVHI01LogicalDevice(unsigned short key, CMostEventClient *client);
    virtual ~CTVHI01LogicalDevice();
    void registerProperties(unsigned instance) __asm__("FUN_09026ac8");

private:
    CTVTuneDownFunction m_tuneDown;
    CTVTuneUpFunction m_tuneUp;
    CTVArray207 m_array207;
    CTVSourceFunction m_source;
    CTVSwitchSourceFunction m_switchSource;
    CTVAudioFormatFunction m_audioFormat;
    CTVFixModeFunction m_fixMode;
    CTVAvNormFunction m_avNorm;
    CTVNormAreaSubListFunction m_normAreaSubList;
    CTVProgramListFunction m_programList;
    CTVTuneToFunction m_tuneTo;
    CTVTunedProgramFunction m_tunedProgram;
    CTVTerminalModeFunction m_terminalMode;
    CTVKeyPanelStatusFunction m_keyPanelStatus;
    CTVNormAreaFunction m_normArea;
    CTVNormListFunction m_normList;
    CTVAutostoreFunction m_autostore;
    CTVEpgModeFunction m_epgMode;
    CTVEpgProgressFunction m_epgProgress;
    CTVEpgListFunction m_epgList;
    CTVEpgDetailsFunction m_epgDetails;
    CTVKeyPressFunction m_keyPress;
    CTVPresetKeyPanelFunction m_presetKeyPanel;
    CTVDDATurnFunction m_ddaTurn;
    CTVEwsListFunction m_ewsList;
};

#endif
