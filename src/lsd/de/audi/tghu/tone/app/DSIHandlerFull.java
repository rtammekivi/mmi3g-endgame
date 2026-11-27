/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.tghu.tone.app.DSIHandlerBase;
import de.audi.tghu.tone.app.ToneAppFull;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;

public class DSIHandlerFull
extends DSIHandlerBase {
    private static final int TERMINAL = 0;
    private static final int CALL_SET_BASS = 0;
    private static final int CALL_SET_DYNSOUNDCONTROL = 1;
    private static final int CALL_SET_FADER = 2;
    private static final int CALL_SET_SOUNDSET = 3;
    private static final int CALL_SET_SUBWOOFER = 4;
    private static final int CALL_SET_SURROUNDLEVEL = 5;
    private static final int CALL_SET_TREBLE = 6;
    private static final int CALL_SET_VOLUMELEVELING = 7;
    private static final int CALL_SET_BALANCE = 8;
    private static final int CALL_GET_LOWERINGENTERTAINMENT = 9;
    private static final int CALL_SET_LOWERINGENTERTAINMENT_NAV = 10;
    private static final int CALL_SET_LOWERINGENTERTAINMENT_APS = 11;
    private final ToneAppFull tone;

    DSIHandlerFull(ToneAppFull toneAppFull) {
        super(toneAppFull.logger);
        this.tone = toneAppFull;
    }

    void requestActiveConnection() {
        try {
            if (this.isDSIAudioManagementAvailable("requestActiveConnection")) {
                this.tone.logger.dsiaudio.log(10000000, 655462, 0L);
                this.dsiAudio.requestActiveConnection(0);
            }
        }
        catch (Exception exception) {
            this.tone.logger.dsiaudio.log(10000, 655463, (Throwable)exception);
        }
    }

    void requestActiveEntertainmentConnection() {
        try {
            if (this.isDSIAudioManagementAvailable("requestActiveEntertainmentConnection")) {
                this.tone.logger.dsiaudio.log(10000000, 655464, 0L);
                this.dsiAudio.requestActiveEntertainmentConnection(0);
            }
        }
        catch (Exception exception) {
            this.tone.logger.dsiaudio.log(10000, 655465, (Throwable)exception);
        }
    }

    void setBalance(short s) {
        this.callDSISoundActiveEnt(8, s);
    }

    void setBass(short s) {
        this.callDSISoundActiveEnt(0, s);
    }

    void setFader(short s) {
        this.callDSISoundActiveEnt(2, s);
    }

    void setSubwoofer(short s) {
        this.callDSISoundActiveEnt(4, s);
    }

    void setSurroundOnOff(boolean bl) {
        this.tone.logger.dsisound.log(10000, 655466, bl);
    }

    void setSurroundLevel(short s) {
        this.callDSISoundActiveEnt(5, s);
    }

    void setTreble(short s) {
        this.callDSISoundActiveEnt(6, s);
    }

    void setVolume(int n, short s) {
        try {
            if (this.isDSISoundAvailable("setVolume")) {
                this.tone.logger.dsisound.log(10000000, 655467, (long)n, (long)s);
                this.dsiSound.setVolume(n, s);
            }
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655468, (Throwable)exception);
        }
    }

    void getVolume(int n) {
        try {
            if (this.isDSISoundAvailable("getVolume")) {
                this.tone.logger.dsisound.log(10000000, 655469, (long)n);
                this.dsiSound.getVolume(n);
            }
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655470, (Throwable)exception);
        }
    }

    void getLoweringEntertainment() {
        this.callDSISoundActiveEnt(9, (short)0);
    }

    void setLoweringEntertainmentNav(short s) {
        this.callDSISoundActiveEnt(10, s);
    }

    void setLoweringEntertainmentAPS(short s) {
        this.callDSISoundActiveEnt(11, s);
    }

    void setVolumeLeveling(short s) {
        this.callDSISoundActiveEnt(7, s);
    }

    void revertToFactorySettings(int[] nArray, String string) {
        this.tone.logger.dsisound.log(10000000, 655471, (Object)string);
        for (int i = 0; i < nArray.length; ++i) {
            this.revertToFactorySettings(nArray[i]);
        }
    }

    void revertToFactorySettings(int n) {
        this.tone.logger.dsisound.log(10000000, 655472, (long)n);
        try {
            if (this.isDSISoundAvailable("revertToFactorySettings")) {
                this.dsiSound.revertToFactorySettings(n);
            }
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655473, (long)n, (Throwable)exception);
        }
    }

    void setSoundSet(int n) {
        this.callDSISoundActiveEnt(3, (short)n);
    }

    void setDynSoundControl(short s) {
        this.callDSISoundActiveEnt(1, s);
    }

    void getMenuVolumeRange(int n) {
        this.tone.logger.dsisound.log(10000000, 655474, (long)n);
        try {
            this.dsiSound.getMenuVolumeRange(n);
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655475, (long)n);
        }
    }

    void getInputGainOffsetRange(int n) {
        this.tone.logger.dsisound.log(10000000, 655476, (long)n);
        try {
            this.dsiSound.getInputGainOffsetRange(n);
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655477, (long)n);
        }
    }

    void getInputGainOffset(int n) {
        this.tone.logger.dsisound.log(10000000, 655478, (long)n);
        try {
            this.dsiSound.getInputGainOffset(n);
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655479, (long)n);
        }
    }

    void setInputGainOffset(int n, int n2) {
        this.tone.logger.dsisound.log(10000000, 655480, (long)n, (long)n2);
        try {
            this.dsiSound.setInputGainOffset(n, (short)n2);
        }
        catch (Exception exception) {
            this.tone.logger.dsisound.log(10000, 655481, 16L, (long)n2);
        }
    }

    private void callDSISoundActiveEnt(int n, short s) {
        if (!this.isDSISoundAvailable("callDSISoundActiveEnt")) {
            return;
        }
        int n2 = this.tone.connStore.getActiveEntertainmentConnection();
        if (n2 == 0) {
            this.tone.logger.app.log(10000, 655482, (long)n, (long)s);
            return;
        }
        try {
            switch (n) {
                case 0: {
                    this.tone.logger.dsisound.log(10000000, 655483, (long)n2, (long)s);
                    this.dsiSound.setBass(n2, s);
                    break;
                }
                case 1: {
                    this.tone.logger.dsisound.log(10000000, 655484, (long)n2, (long)s);
                    this.dsiSound.setDynSoundControl(n2, s);
                    break;
                }
                case 2: {
                    this.tone.logger.dsisound.log(10000000, 655485, (long)n2, (long)s);
                    this.dsiSound.setFader(n2, s);
                    break;
                }
                case 3: {
                    this.tone.logger.dsisound.log(10000000, 655486, (long)n2, (long)s);
                    this.dsiSound.setSoundSet(n2, s);
                    break;
                }
                case 4: {
                    this.tone.logger.dsisound.log(10000000, 655487, (long)n2, (long)s);
                    this.dsiSound.setSubwoofer(n2, s);
                    break;
                }
                case 5: {
                    this.tone.logger.dsisound.log(10000000, 655488, (long)n2, (long)s);
                    this.dsiSound.setSurroundLevel(n2, s);
                    break;
                }
                case 6: {
                    this.tone.logger.dsisound.log(10000000, 655489, (long)n2, (long)s);
                    this.dsiSound.setTreble(n2, s);
                    break;
                }
                case 7: {
                    this.tone.logger.dsisound.log(10000000, 655490, (long)n2, (long)s);
                    this.dsiSound.setVolumeLeveling(n2, s);
                    break;
                }
                case 8: {
                    this.tone.logger.dsisound.log(10000000, 655491, (long)n2, (long)s);
                    this.dsiSound.setBalance(n2, s);
                    break;
                }
                case 9: {
                    this.tone.logger.dsisound.log(10000000, 655492, (long)n2, (long)s);
                    this.dsiSound.getLoweringEntertainment(n2, s);
                    break;
                }
                case 10: {
                    this.tone.logger.dsisound.log(10000000, 655493, (long)n2, 0L, (long)s);
                    this.dsiSound.setLoweringEntertainment(n2, 0, s);
                    break;
                }
                case 11: {
                    this.tone.logger.dsisound.log(10000000, 655493, (long)n2, 1L, (long)s);
                    this.dsiSound.setLoweringEntertainment(n2, 1, s);
                    break;
                }
                default: {
                    this.tone.logger.app.log(10000, 655494, (long)n);
                    break;
                }
            }
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.tone.logger.dsisound.log(100000, 655495, (Throwable)dSINonFatalException);
        }
        catch (DSIFatalException dSIFatalException) {
            this.tone.logger.dsisound.log(10000, 655495, (Throwable)dSIFatalException);
        }
    }
}

