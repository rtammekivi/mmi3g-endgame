/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.sound.AmplifierInfo
 *  org.dsi.ifc.sound.BalanceInfo
 *  org.dsi.ifc.sound.BassInfo
 *  org.dsi.ifc.sound.DynSoundControlInfo
 *  org.dsi.ifc.sound.FaderInfo
 *  org.dsi.ifc.sound.InputGainOffsetInfo
 *  org.dsi.ifc.sound.LowerEntInfo
 *  org.dsi.ifc.sound.RangeInfo
 *  org.dsi.ifc.sound.SoundSetInfo
 *  org.dsi.ifc.sound.SoundSetListInfo
 *  org.dsi.ifc.sound.SubwooferInfo
 *  org.dsi.ifc.sound.SurroundLevelInfo
 *  org.dsi.ifc.sound.TrebleInfo
 *  org.dsi.ifc.sound.VolumeInfo
 *  org.dsi.ifc.sound.VolumeLevelInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.TransportUtils;
import org.dsi.ifc.sound.AmplifierInfo;
import org.dsi.ifc.sound.BalanceInfo;
import org.dsi.ifc.sound.BassInfo;
import org.dsi.ifc.sound.DynSoundControlInfo;
import org.dsi.ifc.sound.FaderInfo;
import org.dsi.ifc.sound.InputGainOffsetInfo;
import org.dsi.ifc.sound.LowerEntInfo;
import org.dsi.ifc.sound.RangeInfo;
import org.dsi.ifc.sound.SoundSetInfo;
import org.dsi.ifc.sound.SoundSetListInfo;
import org.dsi.ifc.sound.SubwooferInfo;
import org.dsi.ifc.sound.SurroundLevelInfo;
import org.dsi.ifc.sound.TrebleInfo;
import org.dsi.ifc.sound.VolumeInfo;
import org.dsi.ifc.sound.VolumeLevelInfo;

public final class Transport_sound
extends TransportUtils {

    public static void packAmplifierInfo(Buffer buffer, AmplifierInfo amplifierInfo) {
        if (amplifierInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.AmplifierInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(amplifierInfo.Amplifier));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(amplifierInfo.MU_Headphone1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(amplifierInfo.MU_Headphone2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(amplifierInfo.RU_Headphone1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(amplifierInfo.RU_Headphone2));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(amplifierInfo.RSE_Headphone1));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(amplifierInfo.RSE_Headphone2));
        buffer.append("}");
    }

    public static void packAmplifierInfoArray(Buffer buffer, AmplifierInfo[] amplifierInfoArray) {
        if (amplifierInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.AmplifierInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < amplifierInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packAmplifierInfo(buffer, amplifierInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packBalanceInfo(Buffer buffer, BalanceInfo balanceInfo) {
        if (balanceInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.BalanceInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(balanceInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(balanceInfo.balance));
        buffer.append("}");
    }

    public static void packBalanceInfoArray(Buffer buffer, BalanceInfo[] balanceInfoArray) {
        if (balanceInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.BalanceInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < balanceInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packBalanceInfo(buffer, balanceInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packBassInfo(Buffer buffer, BassInfo bassInfo) {
        if (bassInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.BassInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(bassInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(bassInfo.bass));
        buffer.append("}");
    }

    public static void packBassInfoArray(Buffer buffer, BassInfo[] bassInfoArray) {
        if (bassInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.BassInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < bassInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packBassInfo(buffer, bassInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packDynSoundControlInfo(Buffer buffer, DynSoundControlInfo dynSoundControlInfo) {
        if (dynSoundControlInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.DynSoundControlInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(dynSoundControlInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(dynSoundControlInfo.level));
        buffer.append("}");
    }

    public static void packDynSoundControlInfoArray(Buffer buffer, DynSoundControlInfo[] dynSoundControlInfoArray) {
        if (dynSoundControlInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.DynSoundControlInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < dynSoundControlInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packDynSoundControlInfo(buffer, dynSoundControlInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packFaderInfo(Buffer buffer, FaderInfo faderInfo) {
        if (faderInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.FaderInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(faderInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(faderInfo.fader));
        buffer.append("}");
    }

    public static void packFaderInfoArray(Buffer buffer, FaderInfo[] faderInfoArray) {
        if (faderInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.FaderInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < faderInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packFaderInfo(buffer, faderInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packInputGainOffsetInfo(Buffer buffer, InputGainOffsetInfo inputGainOffsetInfo) {
        if (inputGainOffsetInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.InputGainOffsetInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(inputGainOffsetInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(inputGainOffsetInfo.value));
        buffer.append("}");
    }

    public static void packInputGainOffsetInfoArray(Buffer buffer, InputGainOffsetInfo[] inputGainOffsetInfoArray) {
        if (inputGainOffsetInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.InputGainOffsetInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < inputGainOffsetInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packInputGainOffsetInfo(buffer, inputGainOffsetInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packLowerEntInfo(Buffer buffer, LowerEntInfo lowerEntInfo) {
        if (lowerEntInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.LowerEntInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(lowerEntInfo.connection));
        buffer.append(":");
        buffer.append(Integer.toString(lowerEntInfo.entType));
        buffer.append(":");
        buffer.append(Short.toString(lowerEntInfo.volume));
        buffer.append("}");
    }

    public static void packLowerEntInfoArray(Buffer buffer, LowerEntInfo[] lowerEntInfoArray) {
        if (lowerEntInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.LowerEntInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < lowerEntInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packLowerEntInfo(buffer, lowerEntInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packRangeInfo(Buffer buffer, RangeInfo rangeInfo) {
        if (rangeInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.RangeInfo.class.getName());
        buffer.append(":");
        buffer.append(Short.toString(rangeInfo.minRange));
        buffer.append(":");
        buffer.append(Short.toString(rangeInfo.maxRange));
        buffer.append("}");
    }

    public static void packRangeInfoArray(Buffer buffer, RangeInfo[] rangeInfoArray) {
        if (rangeInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.RangeInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < rangeInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packRangeInfo(buffer, rangeInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packSoundSetInfo(Buffer buffer, SoundSetInfo soundSetInfo) {
        if (soundSetInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SoundSetInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(soundSetInfo.connection));
        buffer.append(":");
        buffer.append(Integer.toString(soundSetInfo.set));
        buffer.append("}");
    }

    public static void packSoundSetInfoArray(Buffer buffer, SoundSetInfo[] soundSetInfoArray) {
        if (soundSetInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SoundSetInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < soundSetInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packSoundSetInfo(buffer, soundSetInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packSoundSetListInfo(Buffer buffer, SoundSetListInfo soundSetListInfo) {
        if (soundSetListInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SoundSetListInfo.class.getName());
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.Normal));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.Front));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.Rear));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.SurroundFront));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.SurroundRear));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.All));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.Symmetric));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.Driver));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.ShowRoomMode));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.SurroundNormal));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.SurroundDriver));
        buffer.append(":");
        buffer.append(TransportUtils.encodeBoolean(soundSetListInfo.SurroundAll));
        buffer.append("}");
    }

    public static void packSoundSetListInfoArray(Buffer buffer, SoundSetListInfo[] soundSetListInfoArray) {
        if (soundSetListInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SoundSetListInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < soundSetListInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packSoundSetListInfo(buffer, soundSetListInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packSubwooferInfo(Buffer buffer, SubwooferInfo subwooferInfo) {
        if (subwooferInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SubwooferInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(subwooferInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(subwooferInfo.subwoofer));
        buffer.append("}");
    }

    public static void packSubwooferInfoArray(Buffer buffer, SubwooferInfo[] subwooferInfoArray) {
        if (subwooferInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SubwooferInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < subwooferInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packSubwooferInfo(buffer, subwooferInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packSurroundLevelInfo(Buffer buffer, SurroundLevelInfo surroundLevelInfo) {
        if (surroundLevelInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SurroundLevelInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(surroundLevelInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(surroundLevelInfo.level));
        buffer.append("}");
    }

    public static void packSurroundLevelInfoArray(Buffer buffer, SurroundLevelInfo[] surroundLevelInfoArray) {
        if (surroundLevelInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.SurroundLevelInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < surroundLevelInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packSurroundLevelInfo(buffer, surroundLevelInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packTrebleInfo(Buffer buffer, TrebleInfo trebleInfo) {
        if (trebleInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.TrebleInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(trebleInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(trebleInfo.treble));
        buffer.append("}");
    }

    public static void packTrebleInfoArray(Buffer buffer, TrebleInfo[] trebleInfoArray) {
        if (trebleInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.TrebleInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < trebleInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packTrebleInfo(buffer, trebleInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packVolumeInfo(Buffer buffer, VolumeInfo volumeInfo) {
        if (volumeInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.VolumeInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(volumeInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(volumeInfo.volume));
        buffer.append("}");
    }

    public static void packVolumeInfoArray(Buffer buffer, VolumeInfo[] volumeInfoArray) {
        if (volumeInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.VolumeInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < volumeInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packVolumeInfo(buffer, volumeInfoArray[i]);
        }
        buffer.append("}");
    }

    public static void packVolumeLevelInfo(Buffer buffer, VolumeLevelInfo volumeLevelInfo) {
        if (volumeLevelInfo == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.VolumeLevelInfo.class.getName());
        buffer.append(":");
        buffer.append(Integer.toString(volumeLevelInfo.connection));
        buffer.append(":");
        buffer.append(Short.toString(volumeLevelInfo.level));
        buffer.append("}");
    }

    public static void packVolumeLevelInfoArray(Buffer buffer, VolumeLevelInfo[] volumeLevelInfoArray) {
        if (volumeLevelInfoArray == null) {
            buffer.append("$");
            return;
        }
        buffer.append("{");
        buffer.append(org.dsi.ifc.sound.VolumeLevelInfo.class.getName());
        buffer.append("[]");
        for (int i = 0; i < volumeLevelInfoArray.length; ++i) {
            buffer.append(":");
            Transport_sound.packVolumeLevelInfo(buffer, volumeLevelInfoArray[i]);
        }
        buffer.append("}");
    }

}

