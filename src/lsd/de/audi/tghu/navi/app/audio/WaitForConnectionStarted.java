/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

import de.audi.tghu.navi.app.audio.AudioState;

public class WaitForConnectionStarted
extends AudioState {
    public void startConnection(int n) {
        if (this.isNaviAudioConnection(n)) {
            AudioState.logChannel.log(10000000, 263986, (long)n);
            if (AudioState.requestAudio) {
                this.fadeToConnection(n);
            } else {
                this.releaseConnection(n);
            }
        }
    }

    public String toString() {
        return "WAIT_FOR_CONNECTION_STARTED";
    }
}

