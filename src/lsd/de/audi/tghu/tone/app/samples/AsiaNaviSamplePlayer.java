/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tone.app.samples;

import de.audi.tghu.tone.app.ToneAppFull;
import de.audi.tghu.tone.app.samples.NaviSamplePlayer;

public class AsiaNaviSamplePlayer
extends NaviSamplePlayer {
    public AsiaNaviSamplePlayer(ToneAppFull toneAppFull) {
        super(toneAppFull);
    }

    public void play() {
        this.tone.logger.app.log(10000000, "[Asia] AsiaNaviSamplePlayer.play() --> nothing to do");
    }

    public void stop() {
        this.tone.logger.app.log(10000000, "[Asia] AsiaNaviSamplePlayer.stop() --> nothing to do");
    }
}

