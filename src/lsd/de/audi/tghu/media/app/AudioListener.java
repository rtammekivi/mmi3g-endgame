/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

public interface AudioListener {
    public void audioEstablished(int var1);

    public void audioSuspended(int var1);

    public void audioResumed(int var1);

    public void audioReleased(int var1);

    public void audioAudible(int var1);
}

