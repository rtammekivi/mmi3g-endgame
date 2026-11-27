/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

import de.audi.tghu.navi.app.audio.AudioState;

public class ConnectionStopped
extends AudioState {
    public void updateAfaRequestAudio(boolean bl) {
        AudioState.logChannel.log(10000000, 263987, bl);
        super.updateAfaRequestAudio(bl);
        if (bl) {
            this.requestConnection();
        }
    }

    public String toString() {
        return "CONNECTION_STOPPED";
    }
}

