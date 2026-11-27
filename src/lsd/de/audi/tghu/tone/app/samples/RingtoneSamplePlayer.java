/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.samples;

import de.audi.atip.interapp.PhoneService;
import de.audi.tghu.tone.app.ToneAppBase;
import de.audi.tghu.waveplayer.RingTonePlayer;
import de.audi.tghu.waveplayer.WavePlayerListener;

public class RingtoneSamplePlayer
implements WavePlayerListener {
    private final ToneAppBase tone;
    private RingTonePlayer ringTonePlayer;
    private PhoneService phoneService;
    private boolean waitingForSessionEnd = false;
    private int playerState = -1;

    public RingtoneSamplePlayer(ToneAppBase toneAppBase) {
        this.tone = toneAppBase;
    }

    public void register(PhoneService phoneService) {
        this.phoneService = phoneService;
    }

    public void registerRingTonePlayer(RingTonePlayer ringTonePlayer) {
        this.ringTonePlayer = ringTonePlayer;
        this.ringTonePlayer.setListener(this);
    }

    public void deregisterRingTonePlayer() {
        this.ringTonePlayer = null;
    }

    public void play() {
        try {
            this.tone.logger.app.log(10000000, 655648);
            boolean bl = false;
            try {
                bl = this.phoneService.isDefaultRingingActive();
            }
            catch (Exception exception) {
                this.tone.logger.app.log(10000, 655649);
            }
            if (bl) {
                this.ringTonePlayer.playDefault(1);
            } else {
                this.ringTonePlayer.play(1);
            }
        }
        catch (NullPointerException nullPointerException) {
            this.tone.logger.app.log(100000, 655650);
        }
    }

    public void stop() {
        if (this.playerState == 0) {
            this.tone.logger.app.log(10000000, 655651);
            try {
                this.ringTonePlayer.abort();
            }
            catch (NullPointerException nullPointerException) {
                this.tone.logger.app.log(100000, 655652);
            }
        } else {
            this.tone.logger.app.log(100000, 655653);
        }
    }

    public void callStopAudioDone() {
        this.waitingForSessionEnd = true;
        this.callStopAudioDone(this.playerState);
        this.tone.logger.app.log(10000000, 655654);
    }

    public void state(int n) {
        this.tone.logger.app.log(10000000, 655655, (long)n);
        this.playerState = n;
        this.callStopAudioDone(n);
    }

    private boolean callStopAudioDone(int n) {
        if (this.waitingForSessionEnd) {
            switch (n) {
                case 1: 
                case 2: 
                case 3: {
                    this.waitingForSessionEnd = false;
                    this.tone.logger.app.log(10000000, 655656, (long)n, 87L);
                    this.tone.getDSIHandler().stopAudioDone(87);
                    return true;
                }
            }
            return false;
        }
        return false;
    }

    public void playToneInfo(short s) {
    }
}

