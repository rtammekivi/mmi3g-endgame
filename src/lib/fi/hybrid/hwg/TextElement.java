/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;

public class TextElement
extends Drawable {

    TextElement(NativeProxy nativeProxy) {
        super(nativeProxy);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setFont(Font font) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            TextElement.setFont(this.peer.getHandle(), font.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setFont(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Font getFont() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            return (Font)this.peer.getContext().returnFromNative(TextElement.getFont(this.peer.getHandle())).getJavaPeer();
        }
    }

    private static native int getFont(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setString(String string) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            TextElement.setStringFromString(this.peer.getHandle(), string);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setStringFromString(int var0, String var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setString(char[] cArray, int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            TextElement.setStringFromArray(this.peer.getHandle(), cArray, n, n2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setStringFromArray(int var0, char[] var1, int var2, int var3);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setColor(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            TextElement.setColor(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setColor(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getColor() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = TextElement.getColor(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getColor(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setBaselinePos(int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            TextElement.setBaselinePos(this.peer.getHandle(), n, n2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setBaselinePos(int var0, int var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getWidth() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = TextElement.getWidth(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getWidth(int var0);

}

