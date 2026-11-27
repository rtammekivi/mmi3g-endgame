/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.audio;

public interface AudioManagement {
    public void updateAfaRequestAudio(boolean var1);

    public void fadedIn(int var1);

    public void pauseConnection(int var1);

    public void startConnection(int var1);

    public void stopConnection(int var1);

    public void errorConnection(int var1, int var2);
}

