/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.GradientPaint;

public final class LinearGradientPaint
extends GradientPaint {

    public LinearGradientPaint() {
        super(2);
    }

    public LinearGradientPaint(float f, float f2, float f3, float f4) {
        this();
        this.setGradientVector(f, f2, f3, f4);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setGradientVector(float f, float f2, float f3, float f4) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            LinearGradientPaint.setGradientVector(this.peer.getHandle(), f, f2, f3, f4);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setGradientVector(int var0, float var1, float var2, float var3, float var4);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void getGradientVector(float[] fArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            LinearGradientPaint.getGradientVector(this.peer.getHandle(), fArray);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void getGradientVector(int var0, float[] var1);

}

