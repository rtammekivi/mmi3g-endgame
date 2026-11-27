/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.GradientPaint;

public final class RadialGradientPaint
extends GradientPaint {
    private static float[] sParams = new float[5];

    public RadialGradientPaint() {
        super(3);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public RadialGradientPaint(float f, float f2, float f3, float f4, float f5) {
        this();
        RadialGradientPaint.sParams[0] = f;
        RadialGradientPaint.sParams[1] = f2;
        RadialGradientPaint.sParams[2] = f3;
        RadialGradientPaint.sParams[3] = f4;
        RadialGradientPaint.sParams[4] = f5;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.setRadialParams(this.peer.getHandle(), sParams);
            this.peer.getContext().returnFromNative();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setCenterPoint(float f, float f2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.setCenterPoint(this.peer.getHandle(), f, f2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setCenterPoint(int var0, float var1, float var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setFocalPoint(float f, float f2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.setFocalPoint(this.peer.getHandle(), f, f2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setFocalPoint(int var0, float var1, float var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setRadius(float f) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.setRadius(this.peer.getHandle(), f);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setRadius(int var0, float var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getCenterX() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.getRadialParams(this.peer.getHandle(), sParams);
            this.peer.getContext().returnFromNative();
        }
        return sParams[0];
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getCenterY() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.getRadialParams(this.peer.getHandle(), sParams);
            this.peer.getContext().returnFromNative();
        }
        return sParams[1];
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getFocalX() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.getRadialParams(this.peer.getHandle(), sParams);
            this.peer.getContext().returnFromNative();
        }
        return sParams[2];
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getFocalY() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.getRadialParams(this.peer.getHandle(), sParams);
            this.peer.getContext().returnFromNative();
        }
        return sParams[3];
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getRadius() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            RadialGradientPaint.getRadialParams(this.peer.getHandle(), sParams);
            this.peer.getContext().returnFromNative();
        }
        return sParams[4];
    }

    private static native void getRadialParams(int var0, float[] var1);

    private static native void setRadialParams(int var0, float[] var1);

}

