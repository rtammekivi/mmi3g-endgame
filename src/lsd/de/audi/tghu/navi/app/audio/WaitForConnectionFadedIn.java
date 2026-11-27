/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

import de.audi.tghu.navi.app.audio.AudioState;

public class WaitForConnectionFadedIn
extends AudioState {
    public void fadedIn(int n) {
        if (this.isNaviAudioConnection(n)) {
            AudioState.logChannel.log(10000000, "WaitForConnectionFadedIn#fadedIn( %1 )", (long)n);
            AudioState.stateMachine.goTo(3);
            if (AudioState.requestAudio) {
                boolean bl = this.audioTrigger();
                if (!bl) {
                    this.releaseConnection(n);
                }
            } else {
                this.releaseConnection(n);
            }
        }
    }

    public String toString() {
        return "WAIT_FOR_CONNECTION_FADEDIN";
    }
}

