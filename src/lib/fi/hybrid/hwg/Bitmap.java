/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Drawable;

public class Bitmap
extends Drawable {
    public static final int RGBA = 1;
    public static final int RGB = 2;
    public static final int ALPHA = 3;

    Bitmap(NativeProxy nativeProxy) {
        super(nativeProxy);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isMutable() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Bitmap.isMutable(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private static native boolean isMutable(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getFormat() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Bitmap.getFormat(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getFormat(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getWidth() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = this.getWidth(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private native int getWidth(int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getHeight() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = this.getHeight(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private native int getHeight(int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setModulateColor(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Bitmap.setModulateColor(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setModulateColor(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getModulateColor() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Bitmap.getModulateColor(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getModulateColor(int var0);

    static native boolean processImageStream(int var0, byte[] var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    boolean setTextureBuffer(int[] nArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Bitmap.setTextureBuffer(this.peer.getHandle(), nArray);
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    boolean getTextureBuffer(int[] nArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Bitmap.getTextureBuffer(this.peer.getHandle(), nArray);
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private static native boolean setTextureBuffer(int var0, int[] var1);

    private static native boolean getTextureBuffer(int var0, int[] var1);

}

