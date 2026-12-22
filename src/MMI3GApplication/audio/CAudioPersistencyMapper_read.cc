/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN14SProfileVolumeC1EP23CAudioPersistencyMapper=0x0836a77c _ZN14SProfileVolumeD1Ev=0x0836a7e0 _ZN12SProfileBassC1EP23CAudioPersistencyMapper=0x0836a890 _ZN12SProfileBassD1Ev=0x0836a8f4 _ZN14SProfileTrebleC1EP23CAudioPersistencyMapper=0x0836a9a4 _ZN14SProfileTrebleD1Ev=0x0836aa08 _ZN15SProfileBalanceC1EP23CAudioPersistencyMapper=0x0836aab8 _ZN15SProfileBalanceD1Ev=0x0836ab1c _ZN13SProfileFaderC1EP23CAudioPersistencyMapper=0x0836abcc _ZN13SProfileFaderD1Ev=0x0836ac30 _ZN17SProfileInputGainC1EP23CAudioPersistencyMapper=0x0836ace0 _ZN17SProfileInputGainD1Ev=0x0836ad44 _ZN17SProfileVolEntNavC1EP23CAudioPersistencyMapper=0x0836adf4 _ZN17SProfileVolEntNavD1Ev=0x0836ae58 _ZN17SProfileVolEntApsC1EP23CAudioPersistencyMapper=0x0836af08 _ZN17SProfileVolEntApsD1Ev=0x0836af6c _ZN17SProfileSubwooferC1EP23CAudioPersistencyMapper=0x0836b01c _ZN17SProfileSubwooferD1Ev=0x0836b080 _ZN17SProfileSurrLevelC1EP23CAudioPersistencyMapper=0x0836b130 _ZN17SProfileSurrLevelD1Ev=0x0836b194 _ZN16SProfileSoundSetC1EP23CAudioPersistencyMapper=0x0836b244 _ZN16SProfileSoundSetD1Ev=0x0836b2a8 _ZN18SProfileDynSndCtrlC1EP23CAudioPersistencyMapper=0x0836b358 _ZN18SProfileDynSndCtrlD1Ev=0x0836b3bc _ZN20SProfileOnVolPlayMinC1EP23CAudioPersistencyMapper=0x0836b46c _ZN20SProfileOnVolPlayMinD1Ev=0x0836b4d0 _ZN20SProfileOnVolPlayMaxC1EP23CAudioPersistencyMapper=0x0836b580 _ZN20SProfileOnVolPlayMaxD1Ev=0x0836b5e4 _ZN16SProfileVolLevelC1EP23CAudioPersistencyMapper=0x0836b694 _ZN16SProfileVolLevelD1Ev=0x0836b6f8 _ZN19SProfileSubActivityC1EP23CAudioPersistencyMapper=0x0836b7a8 _ZN19SProfileSubActivityD1Ev=0x0836b80c _ZN20SProfileSurroundModeC1EP23CAudioPersistencyMapper=0x0836b8bc _ZN20SProfileSurroundModeD1Ev=0x0836b920 */
#pragma interface
#include "CAudioPersistencyMapper.h"

class CAudioPersistencyListener {
public:
    virtual ~CAudioPersistencyListener();
    virtual void onDataSetProfileVolumeChanged();
    virtual void onDataSetProfileBassChanged();
    virtual void onDataSetProfileTrebleChanged();
    virtual void onDataSetProfileBalanceChanged();
    virtual void onDataSetProfileFaderChanged();
    virtual void onDataSetProfileInputGainChanged();
    virtual void onDataSetProfileVolEntNavChanged();
    virtual void onDataSetProfileVolEntApsChanged();
    virtual void onDataSetProfileSubwooferChanged();
    virtual void onDataSetProfileSurrLevelChanged();
    virtual void onDataSetProfileSoundSetChanged();
    virtual void onDataSetProfileDynSndCtrlChanged();
    virtual void onDataSetProfileOnVolPlayMinChanged();
    virtual void onDataSetProfileOnVolPlayMaxChanged();
    virtual void onDataSetProfileVolLevelChanged();
    virtual void onDataSetProfileSubActivityChanged();
    virtual void onDataSetProfileSurroundModeChanged();
    virtual void onProfileStored();
    virtual void onRead(const unsigned char &setId, const SPersistencyError &error, const CHBByteStream &stream);
    virtual void onProfileChanged();
    virtual void processEmptyGeneralData();
    virtual void processEmptyProfileData();
    virtual void onAllRead();
};

void CAudioPersistencyMapper::onRead(const unsigned char &setId, const SPersistencyError &error,
                                     const CHBByteStream &stream)
{
    if (setId == m_volume.setId()) {
        if (m_volume.accepts(setId, error)) {
            stream >> m_volume;
            if (m_client)
                m_client->onDataSetProfileVolumeChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_volume = SProfileVolume(this);
            if (m_client)
                m_client->onDataSetProfileVolumeChanged();
        }
    }
    if (setId == m_bass.setId()) {
        if (m_bass.accepts(setId, error)) {
            stream >> m_bass;
            if (m_client)
                m_client->onDataSetProfileBassChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_bass = SProfileBass(this);
            if (m_client)
                m_client->onDataSetProfileBassChanged();
        }
    }
    if (setId == m_treble.setId()) {
        if (m_treble.accepts(setId, error)) {
            stream >> m_treble;
            if (m_client)
                m_client->onDataSetProfileTrebleChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_treble = SProfileTreble(this);
            if (m_client)
                m_client->onDataSetProfileTrebleChanged();
        }
    }
    if (setId == m_balance.setId()) {
        if (m_balance.accepts(setId, error)) {
            stream >> m_balance;
            if (m_client)
                m_client->onDataSetProfileBalanceChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_balance = SProfileBalance(this);
            if (m_client)
                m_client->onDataSetProfileBalanceChanged();
        }
    }
    if (setId == m_fader.setId()) {
        if (m_fader.accepts(setId, error)) {
            stream >> m_fader;
            if (m_client)
                m_client->onDataSetProfileFaderChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_fader = SProfileFader(this);
            if (m_client)
                m_client->onDataSetProfileFaderChanged();
        }
    }
    if (setId == m_inputGain.setId()) {
        if (m_inputGain.accepts(setId, error)) {
            stream >> m_inputGain;
            if (m_client)
                m_client->onDataSetProfileInputGainChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_inputGain = SProfileInputGain(this);
            if (m_client)
                m_client->onDataSetProfileInputGainChanged();
        }
    }
    if (setId == m_volEntNav.setId()) {
        if (m_volEntNav.accepts(setId, error)) {
            stream >> m_volEntNav;
            if (m_client)
                m_client->onDataSetProfileVolEntNavChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_volEntNav = SProfileVolEntNav(this);
            if (m_client)
                m_client->onDataSetProfileVolEntNavChanged();
        }
    }
    if (setId == m_volEntAps.setId()) {
        if (m_volEntAps.accepts(setId, error)) {
            stream >> m_volEntAps;
            if (m_client)
                m_client->onDataSetProfileVolEntApsChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_volEntAps = SProfileVolEntAps(this);
            if (m_client)
                m_client->onDataSetProfileVolEntApsChanged();
        }
    }
    if (setId == m_subwoofer.setId()) {
        if (m_subwoofer.accepts(setId, error)) {
            stream >> m_subwoofer;
            if (m_client)
                m_client->onDataSetProfileSubwooferChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_subwoofer = SProfileSubwoofer(this);
            if (m_client)
                m_client->onDataSetProfileSubwooferChanged();
        }
    }
    if (setId == m_surrLevel.setId()) {
        if (m_surrLevel.accepts(setId, error)) {
            stream >> m_surrLevel;
            if (m_client)
                m_client->onDataSetProfileSurrLevelChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_surrLevel = SProfileSurrLevel(this);
            if (m_client)
                m_client->onDataSetProfileSurrLevelChanged();
        }
    }
    if (setId == m_soundSet.setId()) {
        if (m_soundSet.accepts(setId, error)) {
            stream >> m_soundSet;
            if (m_client)
                m_client->onDataSetProfileSoundSetChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_soundSet = SProfileSoundSet(this);
            if (m_client)
                m_client->onDataSetProfileSoundSetChanged();
        }
    }
    if (setId == m_dynSndCtrl.setId()) {
        if (m_dynSndCtrl.accepts(setId, error)) {
            stream >> m_dynSndCtrl;
            if (m_client)
                m_client->onDataSetProfileDynSndCtrlChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_dynSndCtrl = SProfileDynSndCtrl(this);
            if (m_client)
                m_client->onDataSetProfileDynSndCtrlChanged();
        }
    }
    if (setId == m_onVolPlayMin.setId()) {
        if (m_onVolPlayMin.accepts(setId, error)) {
            stream >> m_onVolPlayMin;
            if (m_client)
                m_client->onDataSetProfileOnVolPlayMinChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_onVolPlayMin = SProfileOnVolPlayMin(this);
            if (m_client)
                m_client->onDataSetProfileOnVolPlayMinChanged();
        }
    }
    if (setId == m_onVolPlayMax.setId()) {
        if (m_onVolPlayMax.accepts(setId, error)) {
            stream >> m_onVolPlayMax;
            if (m_client)
                m_client->onDataSetProfileOnVolPlayMaxChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_onVolPlayMax = SProfileOnVolPlayMax(this);
            if (m_client)
                m_client->onDataSetProfileOnVolPlayMaxChanged();
        }
    }
    if (setId == m_volLevel.setId()) {
        if (m_volLevel.accepts(setId, error)) {
            stream >> m_volLevel;
            if (m_client)
                m_client->onDataSetProfileVolLevelChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_volLevel = SProfileVolLevel(this);
            if (m_client)
                m_client->onDataSetProfileVolLevelChanged();
        }
    }
    if (setId == m_subActivity.setId()) {
        if (m_subActivity.accepts(setId, error)) {
            stream >> m_subActivity;
            if (m_client)
                m_client->onDataSetProfileSubActivityChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_subActivity = SProfileSubActivity(this);
            if (m_client)
                m_client->onDataSetProfileSubActivityChanged();
        }
    }
    if (setId == m_surroundMode.setId()) {
        if (m_surroundMode.accepts(setId, error)) {
            stream >> m_surroundMode;
            if (m_client)
                m_client->onDataSetProfileSurroundModeChanged();
        } else if (error.m_module == 0 && error.m_code == 0 && stream.size() == 0) {
            m_surroundMode = SProfileSurroundMode(this);
            if (m_client)
                m_client->onDataSetProfileSurroundModeChanged();
        }
    }
    if (setId == 0 && error.m_module == 0 && error.m_code == 0) {
        if (m_client)
            m_client->processEmptyGeneralData();
    }
    if (m_client) {
        m_client->onRead(setId, error, stream);
        if (setId == 255 && error.m_module == 0 && error.m_code == 0) {
            if (m_client)
                m_client->onAllRead();
        }
    }
}
