/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tts;

public interface TTSManagerListener {
    public void sessionStarted();

    public void sessionStopped();

    public void speakingFinished();

    public void speakingAborted();

    public void speakingPaused();

    public void resumeSpeakingPossible();

    public void speakingFailed();
}

