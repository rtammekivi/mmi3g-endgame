/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Resource;

public abstract class Drawable
extends Resource {
    private static final int[] tmpPos = new int[2];
    private static final float[] tmpFloat = new float[2];

    Drawable(NativeProxy nativeProxy) {
        super(nativeProxy);
    }

    private static native void setPosition(int var0, int var1, int var2);

    private static native void getPosition(int var0, int[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setPosition(int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setPosition(this.peer.getHandle(), n, n2);
            this.peer.getContext().returnFromNative();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getPosX() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.getPosition(this.peer.getHandle(), tmpPos);
            this.peer.getContext().returnFromNative();
            return tmpPos[0];
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getPosY() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.getPosition(this.peer.getHandle(), tmpPos);
            this.peer.getContext().returnFromNative();
            return tmpPos[1];
        }
    }

    private static native void setScale(int var0, float var1, float var2);

    private static native void getScale(int var0, float[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setScale(float f, float f2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setScale(this.peer.getHandle(), f, f2);
            this.peer.getContext().returnFromNative();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getScaleX() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.getScale(this.peer.getHandle(), tmpFloat);
            this.peer.getContext().returnFromNative();
            return tmpFloat[0];
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getScaleY() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.getScale(this.peer.getHandle(), tmpFloat);
            this.peer.getContext().returnFromNative();
            return tmpFloat[1];
        }
    }

    private static native void setRotation(int var0, float var1, int var2, int var3);

    private static native float getRotationParams(int var0, int[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setRotation(float f, int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setRotation(this.peer.getHandle(), f, n, n2);
            this.peer.getContext().returnFromNative();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getRotationAngle() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            float f = Drawable.getRotationParams(this.peer.getHandle(), tmpPos);
            this.peer.getContext().returnFromNative();
            return f;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getRotationPivotX() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.getRotationParams(this.peer.getHandle(), tmpPos);
            this.peer.getContext().returnFromNative();
            return tmpPos[0];
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getRotationPivotY() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.getRotationParams(this.peer.getHandle(), tmpPos);
            this.peer.getContext().returnFromNative();
            return tmpPos[1];
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setOpacity(float f) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setOpacity(this.peer.getHandle(), f);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setOpacity(int var0, float var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getOpacity() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            float f = Drawable.getOpacity(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return f;
        }
    }

    private static native float getOpacity(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setShadowIntensity(float f) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setShadowIntensity(this.peer.getHandle(), f);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setShadowIntensity(int var0, float var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getShadowIntensity() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            float f = Drawable.getShadowIntensity(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return f;
        }
    }

    private static native float getShadowIntensity(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setShadowColor(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setShadowColor(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setShadowColor(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getShadowColor() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Drawable.getShadowColor(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getShadowColor(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void enableShadow(boolean bl) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.enableShadow(this.peer.getHandle(), bl);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void enableShadow(int var0, boolean var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setShadowOffset(float f, float f2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setShadowOffset(this.peer.getHandle(), f, f2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setShadowOffset(int var0, float var1, float var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setFadeOutRamp(int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.setFadeOutRamp(this.peer.getHandle(), n, n2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setFadeOutRamp(int var0, int var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void enableFade(boolean bl) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Drawable.enableFade(this.peer.getHandle(), bl);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void enableFade(int var0, boolean var1);

}

