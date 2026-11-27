/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.Disposable;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.commons.HGContext;
import fi.hybrid.hwg.Resource;

public class Transform
extends Resource
implements Disposable {

    int getPeerHandle() {
        return this.peer.getHandle();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Transform() {
        HGContext hGContext = Graphics2D.getInstance().ctx;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            this.peer = hGContext.returnFromNative(Transform.create(hGContext.getHandle()));
        }
        this.peer.setJavaPeer(this);
    }

    private static native int create(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void set(float[] fArray) throws IllegalArgumentException {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.set(this.peer.getHandle(), fArray);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void set(int var0, float[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void getMatrix(float[] fArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.getMatrix(this.peer.getHandle(), fArray);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void getMatrix(int var0, float[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setIdentity() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.setIdentity(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setIdentity(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isIdentity() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Transform.isIdentity(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private static native boolean isIdentity(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void preMultiply(Transform transform) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.preMultiply(this.peer.getHandle(), transform.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void preMultiply(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void postMultiply(Transform transform) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.postMultiply(this.peer.getHandle(), transform.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void postMultiply(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public static Transform multiply(Transform transform, Transform transform2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            return (Transform)transform.peer.getContext().returnFromNative(Transform.multiply(transform.peer.getHandle(), transform2.peer.getHandle())).getJavaPeer();
        }
    }

    private static native int multiply(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void translate(float f, float f2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.postTranslate(this.peer.getHandle(), f, f2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void postTranslate(int var0, float var1, float var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void rotate(float f) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.postRotate(this.peer.getHandle(), f);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void postRotate(int var0, float var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void scale(float f, float f2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Transform.postScale(this.peer.getHandle(), f, f2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void postScale(int var0, float var1, float var2);

    public void dispose() {
        this.destroy();
    }

}

