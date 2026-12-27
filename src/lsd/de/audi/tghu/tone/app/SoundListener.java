/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.tghu.tone.app.ToneAppBase;
import de.audi.tghu.tone.app.ToneAppFull;
import org.dsi.ifc.sound.AmplifierInfo;
import org.dsi.ifc.sound.DSISoundListener;
import org.dsi.ifc.sound.InputGainOffsetInfo;
import org.dsi.ifc.sound.RangeInfo;
import org.dsi.ifc.sound.SoundSetListInfo;

public class SoundListener
implements DSISoundListener {
    private ToneAppBase toneBase;
    private ToneAppFull toneFull;

    SoundListener(ToneAppBase toneAppBase) {
        this.toneBase = toneAppBase;
    }

    void setToneApp(ToneAppFull toneAppFull) {
        this.toneBase.logger.app.log(10000000, 655521, (Object)toneAppFull);
        this.toneBase = toneAppFull;
        this.toneFull = toneAppFull;
    }

    public void surroundOnOff(int n, boolean bl) {
        this.toneBase.logger.dsisound.log(10000000, 655522, bl);
        int n2 = bl ? 0 : 1;
        this.toneBase.modelBank.surroundChoice.setValue(n2);
    }

    public void updateSoundSet(int n, int n2, int n3) {
        this.toneBase.logger.dsisound.log(10000000, 655523, (long)n, (long)n2, (long)n3);
        if (this.isInvalid(n3, "updateSoundSet")) {
            return;
        }
        if (this.isFullAppAvailable("updateSoundSet")) {
            this.toneFull.soundsetHandler.updateSoundSet(n2);
        }
    }

    public void updateVolume(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655524, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateVolume")) {
            return;
        }
        if (s == 0) {
            boolean bl = n == this.toneBase.connStore.getActiveEntertainmentConnection();
            boolean bl2 = this.toneBase.connStore.isFadedIn(n);
            if (bl && bl2) {
                this.toneBase.logger.app.log(10000000, 655525, (long)n, (long)s);
                this.toneBase.getDSIHandler().requestConnection(8);
            }
        }
        if (this.isFullAppAvailable("updateVolume")) {
            this.toneFull.menuVolumeHandler.updateVolumeModels(n, s);
            this.toneFull.volumePopup.volumeChanged(n, s);
        }
    }

    public void updateVolumeRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655526, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateVolumeRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateVolumeRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateVolumeRange")) {
            this.toneFull.menuVolumeHandler.setLoweredEntertainmentVolumeLimits(rangeInfo.minRange, rangeInfo.maxRange);
            this.toneFull.volumePopup.updateLimits(rangeInfo.minRange, rangeInfo.maxRange);
        }
    }

    public void updateBalance(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655527, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateBalance")) {
            return;
        }
        if (this.isFullAppAvailable("updateBalance")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.balanceRange, n, s);
        }
    }

    public void updateBalanceRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655528, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateBalanceRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateBalanceRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateBalanceRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.balanceRange, rangeInfo);
        }
    }

    public void updateFader(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655529, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateFader")) {
            return;
        }
        if (this.isFullAppAvailable("updateFader")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.faderRange, n, s);
        }
    }

    public void updateFaderRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655530, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateFaderRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateFaderRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateFaderRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.faderRange, rangeInfo);
        }
    }

    public void updateBass(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655531, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateBass")) {
            return;
        }
        if (this.isFullAppAvailable("updateBass")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.bassRange, n, s);
        }
    }

    public void updateBassRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655532, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateBassRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateBassRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateBassRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.bassRange, rangeInfo);
        }
    }

    public void updateTreble(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655533, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateTreble")) {
            return;
        }
        if (this.isFullAppAvailable("updateTreble")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.trebleRange, n, s);
        }
    }

    public void updateTrebleRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655534, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateTrebleRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateTrebleRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateTrebleRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.trebleRange, rangeInfo);
        }
    }

    public void updateSubwoofer(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655535, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateSubwoofer")) {
            return;
        }
        if (this.isFullAppAvailable("updateSubwoofer")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.subwooferRange, n, s);
        }
    }

    public void updateSubwooferRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655536, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateSubwooferRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateSubwooferRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateSubwooferRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.subwooferRange, rangeInfo);
        }
    }

    public void updateSurroundLevel(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655537, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateSurroundLevel")) {
            return;
        }
        if (this.isFullAppAvailable("updateSurroundLevel")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.dspSourroundRange, n, s);
        }
    }

    public void updateSurrLevelRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655538, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateSurrLevelRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateSurrLevelRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateSurrLevelRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.dspSourroundRange, rangeInfo);
        }
    }

    public void updateVolumeLeveling(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655539, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateVolumeLeveling")) {
            return;
        }
        if (this.isFullAppAvailable("updateVolumeLeveling")) {
            this.toneFull.soundControl.updateSettingValue(this.toneFull.modelBank.dspLevellingRange, n, s);
        }
    }

    public void updateVolLevelRange(RangeInfo rangeInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655540, (Object)rangeInfo, (long)n);
        if (this.isInvalid(n, "updateVolLevelRange")) {
            return;
        }
        if (this.isInvalid(rangeInfo, "updateVolLevelRange")) {
            return;
        }
        if (this.isFullAppAvailable("updateVolLevelRange")) {
            this.toneFull.soundControl.updateSettingLimits(this.toneFull.modelBank.dspLevellingRange, rangeInfo);
        }
    }

    public void updateLoweringEntertainment(int n, int n2, short s, int n3) {
        this.toneBase.logger.dsisound.log(10000000, 655541, (long)n, (long)n2, (long)s);
        if (this.isInvalid(n3, "updateLoweringEntertainment")) {
            return;
        }
        if (this.isFullAppAvailable("updateLoweringEntertainment")) {
            this.toneFull.menuVolumeHandler.updateLoweredEntertainmentModels(s, n2);
        }
    }

    public void updateInputGainOffset(InputGainOffsetInfo inputGainOffsetInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655542, (Object)inputGainOffsetInfo, (long)n);
        if (this.isInvalid(n, "updateInputGainOffset")) {
            return;
        }
        if (this.isFullAppAvailable("updateInputGainOffset")) {
            if (inputGainOffsetInfo != null) {
                this.toneFull.inputGainOffset.updateValue(inputGainOffsetInfo.connection, inputGainOffsetInfo.value);
            } else {
                this.toneBase.logger.dsisound.log(10000, 655543, (Object)inputGainOffsetInfo, (long)n);
            }
        }
    }

    public void inputGainOffsetRange(int n, RangeInfo rangeInfo) {
        this.toneBase.logger.dsisound.log(10000000, 655544, (Object)rangeInfo, (long)n);
        if (this.isFullAppAvailable("inputGainOffsetRange")) {
            if (rangeInfo != null) {
                this.toneFull.inputGainOffset.updateLimits(n, rangeInfo.minRange, rangeInfo.maxRange);
            } else {
                this.toneBase.logger.dsisound.log(10000, 655545, (Object)rangeInfo, (long)n);
            }
        }
    }

    public void updateDynSoundControl(int n, short s, int n2) {
        this.toneBase.logger.dsisound.log(10000000, 655546, (long)n, (long)s, (long)n2);
        if (this.isInvalid(n2, "updateDynSoundControl")) {
            return;
        }
        this.toneBase.modelBank.dynSoundControlChoice.setValue(s);
    }

    public void updateMutePinState(boolean bl, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655547, bl, (long)n);
        if (this.isInvalid(n, "updateMutePinState")) {
            return;
        }
        if (bl) {
            this.toneBase.getDSIHandler().requestConnection(96);
            this.toneBase.getDSIHandler().requestConnection(97);
        } else {
            this.toneBase.getDSIHandler().releaseConnection(96);
            this.toneBase.getDSIHandler().releaseConnection(97);
        }
    }

    public void updateActiveAmplifiers(AmplifierInfo amplifierInfo, int n) {
        this.toneBase.logger.dsisound.log(10000000, 655548, (Object)amplifierInfo, (long)n);
        if (this.isInvalid(n, "updateActiveAmplifiers")) {
            return;
        }
        if (amplifierInfo == null) {
            this.toneBase.logger.dsisound.log(10000, 655549, (Object)amplifierInfo, (long)n);
            return;
        }
        this.activateDSPMenu(amplifierInfo.Amplifier);
        if (this.isFullAppAvailable("updateActiveAmplifiers")) {
            this.toneFull.soundsetHandler.updateAmplifier(amplifierInfo.Amplifier);
        }
        switch (amplifierInfo.Amplifier) {
            case 0: {
                this.toneBase.logger.app.log(1000000, 655550);
                this.toneBase.modelBank.amplifierNameLabel.setText("[BOSE]");
                break;
            }
            case 5: 
            case 7: {
                this.toneBase.logger.app.log(1000000, 655551);
                this.toneBase.modelBank.amplifierNameLabel.setText("[BANG & OLUFSEN]");
                break;
            }
            case 4: {
                this.toneBase.logger.app.log(1000000, 655552);
                this.toneBase.modelBank.amplifierNameLabel.setText("[LEAR]");
                break;
            }
            default: {
                this.toneBase.modelBank.amplifierNameLabel.setText("");
            }
        }
    }

    public void menuVolumeRange(int n, RangeInfo rangeInfo) {
        this.toneBase.logger.dsisound.log(10000000, 655553, (Object)rangeInfo, (long)n);
        if (this.isInvalid(rangeInfo, "menuVolumeRange")) {
            return;
        }
        if (this.isFullAppAvailable("menuVolumeRange")) {
            this.toneFull.menuVolumeHandler.setMenuVolumeLimits(n, rangeInfo.minRange, rangeInfo.maxRange);
        }
    }

    public void asyncException(int n, String string, int n2) {
        this.toneBase.logger.dsisound.log(10000, 655554, (Object)string, (long)n, (long)n2);
    }

    private boolean isFullAppAvailable(String string) {
        if (this.toneFull != null) {
            return true;
        }
        this.toneBase.logger.app.log(10000, 655555, (Object)string);
        return false;
    }

    private void activateDSPMenu(int n) {
        int n2;
        switch (n) {
            case 1: {
                n2 = 0;
                break;
            }
            case 2: {
                n2 = 1;
                break;
            }
            case 3: 
            case 6: {
                n2 = 3;
                break;
            }
            case 0: 
            case 4: 
            case 5: 
            case 7: {
                n2 = 2;
                break;
            }
            default: {
                this.toneBase.logger.app.log(10000, 655556, (long)n);
                n2 = 0;
            }
        }
        this.toneBase.modelBank.soundVersionChoice.setValue(n2);
    }

    private boolean isInvalid(int n, String string) {
        switch (n) {
            case 1: {
                return false;
            }
            case 2: {
                this.toneBase.logger.dsisound.log(100000, 655557, (Object)string);
                return true;
            }
        }
        this.toneBase.logger.dsisound.log(100000, 655558, (Object)string);
        return true;
    }

    private boolean isInvalid(RangeInfo rangeInfo, String string) {
        if (rangeInfo == null || rangeInfo.minRange >= rangeInfo.maxRange) {
            this.toneBase.logger.dsisound.log(100000, 655559, (Object)string, (Object)rangeInfo);
            return true;
        }
        return false;
    }

    public void updateCreateExportFile(int n, boolean bl) {
    }

    public void updateImportFile(int n, boolean bl) {
    }

    public void updateSoundSetList(SoundSetListInfo soundSetListInfo, int n) {
    }

    public void updateCurrentConnection(int n, int n2) {
    }

    public void menuVolEntRange(int n, RangeInfo rangeInfo) {
    }

    public void updateCurrentMicGainLevel(short s, int n) {
    }

    public void updateMicGainRange(RangeInfo rangeInfo, int n) {
    }
}

