/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tts;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.tts.TTSManagerListener;

public class DefaultTTSManagerListener
implements TTSManagerListener {
    private LogChannel logCh;

    public DefaultTTSManagerListener(LogChannel logChannel) {
        this.logCh = logChannel;
    }

    public void resumeSpeakingPossible() {
        this.logCh.log(10000000, 2033342);
    }

    public void sessionStarted() {
        this.logCh.log(10000000, 2033343);
    }

    public void sessionStopped() {
        this.logCh.log(10000000, 2033344);
    }

    public void speakingFailed() {
        this.logCh.log(10000000, 2033345);
    }

    public void speakingAborted() {
        this.logCh.log(10000000, 2033346);
    }

    public void speakingFinished() {
        this.logCh.log(10000000, 2033347);
    }

    public void speakingPaused() {
        this.logCh.log(10000000, 2033348);
    }
}

