/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.base.DSIListener
 *  org.dsi.ifc.sound.AmplifierInfo
 *  org.dsi.ifc.sound.DSISoundListener
 *  org.dsi.ifc.sound.InputGainOffsetInfo
 *  org.dsi.ifc.sound.RangeInfo
 *  org.dsi.ifc.sound.SoundSetListInfo
 */
package de.audi.tghu.dsitrace;

import de.audi.tghu.dsitrace.AbstractListenerTraceProxy;
import de.audi.tghu.dsitrace.Buffer;
import de.audi.tghu.dsitrace.ITraceRegistry;
import de.audi.tghu.dsitrace.TransportUtils;
import de.audi.tghu.dsitrace.Transport_sound;
import java.util.Dictionary;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.sound.AmplifierInfo;
import org.dsi.ifc.sound.DSISoundListener;
import org.dsi.ifc.sound.InputGainOffsetInfo;
import org.dsi.ifc.sound.RangeInfo;
import org.dsi.ifc.sound.SoundSetListInfo;

public final class DSISoundListenerProxy
extends AbstractListenerTraceProxy
implements DSISoundListener {

    public DSISoundListenerProxy(ITraceRegistry iTraceRegistry, int n, Object object, Dictionary dictionary) {
        super(iTraceRegistry, n, object, dictionary);
        this.yySetTypeName(org.dsi.ifc.sound.DSISoundListener.class.getName());
    }

    public DSISoundListenerProxy(ITraceRegistry iTraceRegistry, DSIListener dSIListener, int n) {
        super(iTraceRegistry, dSIListener, n);
        this.yySetTypeName(org.dsi.ifc.sound.DSISoundListener.class.getName());
    }

    public void updateLoweringEntertainment(int n, int n2, short s, int n3) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateLoweringEntertainment");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateLoweringEntertainment(n, n2, s, n3);
    }

    public void updateVolume(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateVolume");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateVolume(n, s, n2);
    }

    public void updateTreble(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTreble");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateTreble(n, s, n2);
    }

    public void updateBass(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBass");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateBass(n, s, n2);
    }

    public void updateBalance(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBalance");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateBalance(n, s, n2);
    }

    public void updateFader(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateFader");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateFader(n, s, n2);
    }

    public void updateSubwoofer(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSubwoofer");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateSubwoofer(n, s, n2);
    }

    public void updateDynSoundControl(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateDynSoundControl");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateDynSoundControl(n, s, n2);
    }

    public void updateSurroundLevel(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSurroundLevel");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateSurroundLevel(n, s, n2);
    }

    public void updateVolumeLeveling(int n, short s, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateVolumeLeveling");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packShort(buffer, s);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateVolumeLeveling(n, s, n2);
    }

    public void updateSoundSet(int n, int n2, int n3) {
        int n4 = this.yyTraceMode;
        if (n4 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSoundSet");
                if (n4 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n3);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateSoundSet(n, n2, n3);
    }

    public void updateInputGainOffset(InputGainOffsetInfo inputGainOffsetInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateInputGainOffset");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packInputGainOffsetInfo(buffer, inputGainOffsetInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateInputGainOffset(inputGainOffsetInfo, n);
    }

    public void updateVolumeRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateVolumeRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateVolumeRange(rangeInfo, n);
    }

    public void updateTrebleRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateTrebleRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateTrebleRange(rangeInfo, n);
    }

    public void updateBassRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBassRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateBassRange(rangeInfo, n);
    }

    public void updateBalanceRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateBalanceRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateBalanceRange(rangeInfo, n);
    }

    public void updateFaderRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateFaderRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateFaderRange(rangeInfo, n);
    }

    public void updateSubwooferRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSubwooferRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateSubwooferRange(rangeInfo, n);
    }

    public void updateSurrLevelRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSurrLevelRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateSurrLevelRange(rangeInfo, n);
    }

    public void updateVolLevelRange(RangeInfo rangeInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateVolLevelRange");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateVolLevelRange(rangeInfo, n);
    }

    public void updateMutePinState(boolean bl, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateMutePinState");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateMutePinState(bl, n);
    }

    public void updateSoundSetList(SoundSetListInfo soundSetListInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateSoundSetList");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packSoundSetListInfo(buffer, soundSetListInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateSoundSetList(soundSetListInfo, n);
    }

    public void updateActiveAmplifiers(AmplifierInfo amplifierInfo, int n) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateActiveAmplifiers");
                if (n2 == 2) {
                    buffer.append("|");
                    Transport_sound.packAmplifierInfo(buffer, amplifierInfo);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateActiveAmplifiers(amplifierInfo, n);
    }

    public void updateCurrentConnection(int n, int n2) {
        int n3 = this.yyTraceMode;
        if (n3 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCurrentConnection");
                if (n3 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n2);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateCurrentConnection(n, n2);
    }

    public void menuVolumeRange(int n, RangeInfo rangeInfo) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "menuVolumeRange");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).menuVolumeRange(n, rangeInfo);
    }

    public void inputGainOffsetRange(int n, RangeInfo rangeInfo) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "inputGainOffsetRange");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).inputGainOffsetRange(n, rangeInfo);
    }

    public void surroundOnOff(int n, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "surroundOnOff");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).surroundOnOff(n, bl);
    }

    public void menuVolEntRange(int n, RangeInfo rangeInfo) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "menuVolEntRange");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    Transport_sound.packRangeInfo(buffer, rangeInfo);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).menuVolEntRange(n, rangeInfo);
    }

    public void updateCreateExportFile(int n, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateCreateExportFile");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateCreateExportFile(n, bl);
    }

    public void updateImportFile(int n, boolean bl) {
        int n2 = this.yyTraceMode;
        if (n2 != 0) {
            try {
                Buffer buffer = this.yyNewBufferFor(this.YY_NAME, "updateImportFile");
                if (n2 == 2) {
                    buffer.append("|");
                    TransportUtils.packInt(buffer, n);
                    buffer.append("|");
                    TransportUtils.packBoolean(buffer, bl);
                }
                this.yyAppend(buffer);
            }
            catch (Throwable throwable) {
                // empty catch block
            }
        }
        ((DSISoundListener)this.yyDestService).updateImportFile(n, bl);
    }

}

