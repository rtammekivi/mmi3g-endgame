/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.view;

public interface IGUIManager {
    public void makeContextCurrent();

    public void draw();

    public void swapBuffers();

    public void readPixels(int[] var1);

    public void setUnsupportedDevelopmentBuild(boolean var1);

    public void doErrorHandling(Exception var1, int var2);
}

