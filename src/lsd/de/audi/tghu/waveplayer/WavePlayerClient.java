/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.waveplayer;

import de.audi.tghu.waveplayer.RingTonePlayer;
import de.audi.tghu.waveplayer.SystemTonePlayer;
import de.audi.tghu.waveplayer.WavePlayerListener;
import de.audi.tghu.waveplayer.WavePlayerMaster;

public class WavePlayerClient
implements RingTonePlayer,
SystemTonePlayer {
    final int sessionID;
    final WavePlayerMaster waveplayer;
    WavePlayerListener listener;
    private int request = -1;
    private int requestedTone = 0;

    WavePlayerClient(WavePlayerMaster wavePlayerMaster, int n) {
        this.waveplayer = wavePlayerMaster;
        this.sessionID = n;
    }

    public void play(int n) {
        this.callPlay(n, 0, "play");
    }

    public void playDefault(int n) {
        this.callPlay(n, 1, "playDefault");
    }

    public void abort() {
        this.waveplayer.lc.log(10000000, 2033357, (long)this.sessionID);
        this.request = 2;
        this.waveplayer.abort(this);
    }

    public void setListener(WavePlayerListener wavePlayerListener) {
        this.waveplayer.lc.log(10000000, 2033358, (Object)wavePlayerListener, (long)this.sessionID);
        this.listener = wavePlayerListener;
        this.waveplayer.addListener(wavePlayerListener);
    }

    public void setPlayTone(short s) {
        this.waveplayer.setPlayTone(this.listener, s);
    }

    int getLastRequest() {
        return this.request;
    }

    int getRequestedTone() {
        return this.requestedTone;
    }

    public String toString() {
        return "WavePlayerClient-" + this.sessionID;
    }

    private void callPlay(int n, int n2, String string) {
        this.waveplayer.lc.log(10000000, 2033359, (Object)string, (long)this.sessionID, (long)n);
        this.requestedTone = n2;
        switch (n) {
            case 0: {
                this.request = 0;
                this.waveplayer.playOnce(this);
                break;
            }
            case 1: {
                this.request = 1;
                this.waveplayer.playRepeatedly(this);
                break;
            }
            default: {
                this.waveplayer.lc.log(10000, 2033360, (Object)string, (long)this.sessionID, (long)n);
            }
        }
    }
}

