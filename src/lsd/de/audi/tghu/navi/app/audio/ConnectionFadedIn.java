/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

import de.audi.tghu.navi.app.audio.AudioState;

public class ConnectionFadedIn
extends AudioState {
    public void updateAfaRequestAudio(boolean bl) {
        AudioState.logChannel.log(10000000, 264004, bl);
        super.updateAfaRequestAudio(bl);
        if (bl) {
            this.audioTrigger();
        } else {
            this.releaseConnection(AudioState.currentConnection);
        }
    }

    public String toString() {
        return "CONNECTION_FADEDIN";
    }
}

