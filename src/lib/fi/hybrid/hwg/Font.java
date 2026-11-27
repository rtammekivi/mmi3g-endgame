/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Resource;

public class Font
extends Resource {
    public static final int PLAIN = 0;
    public static final int ITALIC = 1;
    public static final int BOLD = 2;
    private static final int MAX_FAMILYNAME_LEN = 100;
    private static char[] tmpNameArray = new char[100];

    Font(NativeProxy nativeProxy) {
        super(nativeProxy);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getSize() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getSize(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getSize(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String getName() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getFamilyName(this.peer.getHandle(), tmpNameArray);
            this.peer.getContext().returnFromNative();
            return new String(tmpNameArray, 0, n);
        }
    }

    private static native int getFamilyName(int var0, char[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getStyle() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getStyle(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getStyle(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int charWidth(char c) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.charWidth(this.peer.getHandle(), c);
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int charWidth(int var0, char var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int charsWidth(char[] cArray, int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n3 = Font.charsWidth(this.peer.getHandle(), cArray, n, n2);
            this.peer.getContext().returnFromNative();
            return n3;
        }
    }

    private static native int charsWidth(int var0, char[] var1, int var2, int var3);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int stringWidth(String string) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.stringWidth(this.peer.getHandle(), string);
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int stringWidth(int var0, String var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getAscent() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getAscent(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getAscent(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getDescent() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getDescent(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getDescent(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getHeight() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getHeight(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getHeight(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getLeading() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getLeading(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getLeading(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getMaxAscent() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getMaxAscent(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getMaxAscent(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getMaxDescent() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getMaxDescent(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getMaxDescent(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getMaxAdvance() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Font.getMaxAdvance(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getMaxAdvance(int var0);

}

