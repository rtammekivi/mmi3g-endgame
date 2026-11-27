/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app;

import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tone.app.ToneAppFull;
import de.audi.tghu.tone.app.ToneTools;
import org.dsi.ifc.sound.RangeInfo;
import de.audi.atip.hmi.model.ButtonListener;

public class SoundControl
implements RangeListener,
ChoiceListener,
TimerListener {
    private static final long MEDIAL_LOCK_TIMER = 400L;
    private final ToneAppFull tone;
    private final Timer medialPosLockTimer;

    SoundControl(ToneAppFull toneAppFull) {
        this.tone = toneAppFull;
        int n = 1;
        int n2 = 0;
        int n3 = 100;
        this.tone.modelBank.balanceRange.setLimits(n2, n3, n);
        this.tone.modelBank.bassRange.setLimits(n2, n3, n);
        this.tone.modelBank.faderRange.setLimits(n2, n3, n);
        this.tone.modelBank.trebleRange.setLimits(n2, n3, n);
        this.tone.modelBank.volumeRange.setLimits(n2, n3, n);
        this.tone.modelBank.dspLevellingRange.setLimits(n2, n3, n);
        this.tone.modelBank.dspSourroundRange.setLimits(n2, n3, n);
        this.tone.modelBank.subwooferRange.setLimits(n2, n3, n);
        this.tone.modelBank.balanceRange.setRangeListener(this);
        this.tone.modelBank.bassRange.setRangeListener(this);
        this.tone.modelBank.faderRange.setRangeListener(this);
        this.tone.modelBank.trebleRange.setRangeListener(this);
        this.tone.modelBank.volumeRange.setRangeListener(this);
        this.tone.modelBank.surroundChoice.setChoiceListener(this);
        this.tone.modelBank.dynSoundControlChoice.setChoiceListener(this);
        this.tone.modelBank.dspLevellingRange.setRangeListener(this);
        this.tone.modelBank.dspSourroundRange.setRangeListener(this);
        this.tone.modelBank.subwooferRange.setRangeListener(this);
        this.tone.modelBank.mflVolumeButton.setButtonListener(this);
        this.medialPosLockTimer = new Timer("MedialPosLockTimer", 5, this.tone.logger.hmi, this, 400L, true);
    }

    void updateSettingValue(RangeModelApp rangeModelApp, int n, int n2) {
        ToneTools.updateModel(rangeModelApp, n2);
    }

    void updateSettingLimits(RangeModelApp rangeModelApp, RangeInfo rangeInfo) {
        switch (rangeModelApp.getID()) {
            case 100005: 
            case 100006: 
            case 100010: 
            case 100018: 
            case 100020: {
                int n = (int)Math.floor((rangeInfo.maxRange - rangeInfo.minRange) / 2);
                rangeModelApp.setLimits(rangeInfo.minRange, rangeInfo.maxRange, 1, n);
                break;
            }
            default: {
                rangeModelApp.setLimits(rangeInfo.minRange, rangeInfo.maxRange, 1);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        this.tone.logger.hmi.log(10000000, 655579, (long)n, (long)n2, (long)n3);
        switch (n) {
            case 100019: {
                boolean bl = n2 == 0;
                this.tone.dsi.setSurroundOnOff(bl);
                break;
            }
            case 100009: {
                this.tone.dsi.setDynSoundControl((short)n2);
                break;
            }
            default: {
                this.tone.logger.hmi.log(100000, 655580, (long)n, (long)n2);
                return;
            }
        }
    }

    public void increment(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655581, (long)n, (long)n2);
        this.change(n, n2);
    }

    public void decrement(int n, int n2) {
        this.tone.logger.hmi.log(10000000, 655582, (long)n, (long)n2);
        this.change(n, -n2);
    }

    public void keyTyped(int n) {
        this.tone.logger.hmi.log(10000000, 655583, (long)n);
        switch (n) {
            case 100021: {
                this.tone.toggleOnOffButton();
                break;
            }
            case 100011: {
                this.tone.toggleOnOffButton();
                break;
            }
            case 100005: 
            case 100006: 
            case 100007: 
            case 100008: 
            case 100010: 
            case 100018: 
            case 100020: {
                this.tone.modelBank.getModel(n).fireEvent(0);
                break;
            }
            default: {
                this.tone.logger.hmi.log(10000, 655584, (long)n);
            }
        }
    }

    short calculateNewValue(RangeModelApp rangeModelApp, int n, String string) {
        int n2 = n * rangeModelApp.getStep();
        short s = (short)(rangeModelApp.getValue() + n2);
        short s2 = (short)rangeModelApp.getMinimum();
        short s3 = (short)rangeModelApp.getMaximum();
        if (n < 0 && s <= s2) {
            this.tone.logger.app.log(10000000, 655585, (Object)string, (long)s2);
            return s2;
        }
        if (n > 0 && s >= s3) {
            this.tone.logger.app.log(10000000, 655586, (Object)string, (long)s3);
            return s3;
        }
        this.tone.logger.app.log(10000000, 655587, (Object)string, (long)n2);
        return s;
    }

    private short calculateBalanceFaderTrebleBass(final RangeModelApp rangeModelApp, final int n, final String s) {
        final int value = rangeModelApp.getValue();
        if (this.medialPosLockTimer.isRunning()) {
            this.tone.logger.app.log(10000000, 655588, s);
            return (short)value;
        }
        final int medialPosition = rangeModelApp.getMedialPosition();
        int calculateNewValue = this.calculateNewValue(rangeModelApp, n, s);
        final boolean b = value > medialPosition && calculateNewValue <= medialPosition;
        final boolean b2 = value < medialPosition && calculateNewValue >= medialPosition;
        if (b || b2) {
            this.tone.logger.app.log(10000000, 655589, s, 400L);
            this.medialPosLockTimer.restart();
            calculateNewValue = medialPosition;
        }
        return (short)calculateNewValue;
    }

    private void change(int n, int n2) {
        switch (n) {
            case 100021:
                this.changeVolume(n2);
                break;
            case 100006:
                short s = this.calculateBalanceFaderTrebleBass(this.tone.modelBank.bassRange, n2, "Bass");
                this.tone.dsi.setBass(s);
                break;
            case 100020:
                short s2 = this.calculateBalanceFaderTrebleBass(this.tone.modelBank.trebleRange, n2, "Treble");
                this.tone.dsi.setTreble(s2);
                break;
            case 100010:
                short s3 = this.calculateBalanceFaderTrebleBass(this.tone.modelBank.faderRange, n2, "Fader");
                this.tone.dsi.setFader(s3);
                break;
            case 100005:
                short s4 = this.calculateBalanceFaderTrebleBass(this.tone.modelBank.balanceRange, n2, "Balance");
                this.tone.dsi.setBalance(s4);
                break;
            case 100018:
                short s5 = this.calculateBalanceFaderTrebleBass(this.tone.modelBank.subwooferRange, n2, "Subwoofer");
                this.tone.dsi.setSubwoofer(s5);
                break;
            case 100008:
                short s6 = this.calculateNewValue(this.tone.modelBank.dspSourroundRange, n2, "DspSurroundLevel");
                this.tone.dsi.setSurroundLevel(s6);
                break;
            case 100007:
                short s7 = this.calculateNewValue(this.tone.modelBank.dspLevellingRange, n2, "VolumeLeveling");
                this.tone.dsi.setVolumeLeveling(s7);
                break;
            default: {
                this.tone.logger.app.log(10000, 655590, (long)n);
                return;
            }
        }
    }

    private void changeVolume(int n) {
        if (n > 0) {
            this.tone.dsi.increaseVolume(n);
        } else {
            this.tone.dsi.decreaseVolume(-n);
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }
}

