/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Drawable;

public class Composite
extends Drawable {

    Composite(NativeProxy nativeProxy) {
        super(nativeProxy);
    }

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
    public boolean addDrawable(Drawable drawable, int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Composite.addDrawable(this.peer.getHandle(), drawable.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private static native boolean addDrawable(int var0, int var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean removeDrawable(Drawable drawable) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Composite.removeDrawable(this.peer.getHandle(), drawable.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private static native boolean removeDrawable(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clearDrawables() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Composite.clearDrawables(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void clearDrawables(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Drawable[] getAllDrawables() {
        Drawable[] drawableArray = null;
        NativeProxy[] nativeProxyArray = null;
        int n = 0;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n = Composite.getNumDrawables(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            if (n < 0) {
                return null;
            }
            drawableArray = new Drawable[n];
            if (n < 1) {
                return drawableArray;
            }
            int[] nArray = new int[n];
            nativeProxyArray = new NativeProxy[n];
            Composite.getDrawableHandles(this.peer.getHandle(), nArray);
            this.peer.getContext().returnFromNative(nArray, nativeProxyArray);
        }
        for (int i = 0; i < n; ++i) {
            drawableArray[i] = (Drawable)nativeProxyArray[i].getJavaPeer();
        }
        return drawableArray;
    }

    private static native int getNumDrawables(int var0);

    private static native void getDrawableHandles(int var0, int[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setMask(Bitmap bitmap) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Composite.setMask(this.peer.getHandle(), bitmap == null ? 0 : bitmap.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setMask(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setGroupOpacityModeEnabled(boolean bl) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Composite.setGroupOpacityModeEnabled(this.peer.getHandle(), bl);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setGroupOpacityModeEnabled(int var0, boolean var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isGroupOpacityModeEnabled() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = this.isGroupOpacityModeEnabled(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private native boolean isGroupOpacityModeEnabled(int var1);

}

