/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

import de.audi.tghu.navi.app.audio.AudioState;

public class WaitForConnectionStopped
extends AudioState {
    public void stopConnection(int n) {
        if (this.isNaviAudioConnection(n)) {
            AudioState.logChannel.log(10000000, 263983, (long)n);
            this.acknowledgeStopAudio(n);
            if (AudioState.requestAudio) {
                AudioState.logChannel.log(100000, 263984);
                this.requestConnection();
            }
        }
    }

    public String toString() {
        return "WAIT_FOR_CONNECTION_STOPPED";
    }
}

