/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.Paint;
import fi.hybrid.a2dg.Transform;

public abstract class GradientPaint
extends Paint {
    public static final int SPREADMETHOD_PAD = 7168;
    public static final int SPREADMETHOD_REFLECT = 7169;
    public static final int SPREADMETHOD_REPEAT = 7170;

    protected GradientPaint(int n) {
        super(n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setStopList(float[] fArray, int[] nArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            GradientPaint.setStopList(this.peer.getHandle(), fArray, nArray);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setStopList(int var0, float[] var1, int[] var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getNumStops() {
        int n = 0;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n = GradientPaint.getNumStops(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
        return n;
    }

    private static native int getNumStops(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void adjustStop(int n, float f, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            GradientPaint.adjustStop(this.peer.getHandle(), n, f, n2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void adjustStop(int var0, int var1, float var2, int var3);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getStopOffset(int n) {
        float f = 0.0f;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            f = this.getStopOffset(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
        return f;
    }

    private native float getStopOffset(int var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getStopColor(int n) {
        int n2 = 0;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n2 = GradientPaint.getStopColor(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
        return n2;
    }

    private static native int getStopColor(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setSpreadMethod(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            GradientPaint.setSpreadMethod(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setSpreadMethod(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getSpreadMethod() {
        int n = 0;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n = GradientPaint.getSpreadMethod(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
        return n;
    }

    private static native int getSpreadMethod(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setGradientTransform(Transform transform) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            GradientPaint.setGradientTransform(this.peer.getHandle(), transform.getPeerHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setGradientTransform(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Transform getGradientTransform() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            return (Transform)this.peer.getContext().returnFromNative(GradientPaint.getGradientTransform(this.peer.getHandle())).getJavaPeer();
        }
    }

    private static native int getGradientTransform(int var0);

}

