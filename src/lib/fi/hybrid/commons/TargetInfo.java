/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.commons;

public interface TargetInfo {
    public int[] getOriginOnSurface();

    public int[] getSurfaceClip();

    public int[] getSurfacePixelArray();

    public int getSurfacePixelArrayStride();

    public boolean isSurfacePremultiplied();
}

