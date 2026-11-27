/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sound;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.sound.AmplifierInfo;
import org.dsi.ifc.sound.InputGainOffsetInfo;
import org.dsi.ifc.sound.RangeInfo;
import org.dsi.ifc.sound.SoundSetListInfo;

public interface DSISoundListener
extends DSIListener {
    public void updateLoweringEntertainment(int var1, int var2, short var3, int var4);

    public void updateVolume(int var1, short var2, int var3);

    public void updateTreble(int var1, short var2, int var3);

    public void updateBass(int var1, short var2, int var3);

    public void updateBalance(int var1, short var2, int var3);

    public void updateFader(int var1, short var2, int var3);

    public void updateSubwoofer(int var1, short var2, int var3);

    public void updateDynSoundControl(int var1, short var2, int var3);

    public void updateSurroundLevel(int var1, short var2, int var3);

    public void updateVolumeLeveling(int var1, short var2, int var3);

    public void updateSoundSet(int var1, int var2, int var3);

    public void updateInputGainOffset(InputGainOffsetInfo var1, int var2);

    public void updateVolumeRange(RangeInfo var1, int var2);

    public void updateTrebleRange(RangeInfo var1, int var2);

    public void updateBassRange(RangeInfo var1, int var2);

    public void updateBalanceRange(RangeInfo var1, int var2);

    public void updateFaderRange(RangeInfo var1, int var2);

    public void updateSubwooferRange(RangeInfo var1, int var2);

    public void updateSurrLevelRange(RangeInfo var1, int var2);

    public void updateVolLevelRange(RangeInfo var1, int var2);

    public void updateMutePinState(boolean var1, int var2);

    public void updateSoundSetList(SoundSetListInfo var1, int var2);

    public void updateActiveAmplifiers(AmplifierInfo var1, int var2);

    public void updateCurrentConnection(int var1, int var2);

    public void menuVolumeRange(int var1, RangeInfo var2);

    public void inputGainOffsetRange(int var1, RangeInfo var2);

    public void surroundOnOff(int var1, boolean var2);

    public void menuVolEntRange(int var1, RangeInfo var2);

    public void updateCreateExportFile(int var1, boolean var2);

    public void updateImportFile(int var1, boolean var2);
}

