/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.Disposable;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.commons.HGContext;
import fi.hybrid.hwg.Resource;

public final class Path
extends Resource
implements Disposable {
    public static final int CLOSE_PATH = 0;
    public static final int MOVE_TO_ABS = 2;
    public static final int MOVE_TO_REL = 3;
    public static final int LINE_TO_ABS = 4;
    public static final int LINE_TO_REL = 5;
    public static final int HLINE_TO_ABS = 6;
    public static final int HLINE_TO_REL = 7;
    public static final int VLINE_TO_ABS = 8;
    public static final int VLINE_TO_REL = 9;
    public static final int QUAD_TO_ABS = 10;
    public static final int QUAD_TO_REL = 11;
    public static final int CUBIC_TO_ABS = 12;
    public static final int CUBIC_TO_REL = 13;
    public static final int SQUAD_TO_ABS = 14;
    public static final int SQUAD_TO_REL = 15;
    public static final int SCUBIC_TO_ABS = 16;
    public static final int SCUBIC_TO_REL = 17;
    public static final int SCCWARC_TO_ABS = 18;
    public static final int SCCWARC_TO_REL = 19;
    public static final int SCWARC_TO_ABS = 20;
    public static final int SCWARC_TO_REL = 21;
    public static final int LCCWARC_TO_ABS = 22;
    public static final int LCCWARC_TO_REL = 23;
    public static final int LCWARC_TO_ABS = 24;
    public static final int LCWARC_TO_REL = 25;

    int getPeerHandle() {
        return this.peer.getHandle();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Path(int n, int n2) {
        HGContext hGContext = Graphics2D.getInstance().ctx;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            this.peer = hGContext.returnFromNative(Path.create(n, n2, hGContext.getHandle()));
        }
        this.peer.setJavaPeer(this);
    }

    private static native int create(int var0, int var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.clear(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void clear(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getNumSegments() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Path.getNumSegments(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getNumSegments(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getNumCoordinates() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Path.getNumCoordinates(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return n;
        }
    }

    private static native int getNumCoordinates(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void modify(int n, int n2, float[] fArray, int n3) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.modifyData(this.peer.getHandle(), n, n2, fArray, n3);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void modifyData(int var0, int var1, int var2, float[] var3, int var4);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void append(byte[] byArray, float[] fArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.appendData(this.peer.getHandle(), byArray, fArray);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void appendData(int var0, byte[] var1, float[] var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void getBoundingBox(float[] fArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.getBoundingBox(this.peer.getHandle(), fArray);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void getBoundingBox(int var0, float[] var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setImmutable() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.setImmutable(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setImmutable(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isMutable() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            boolean bl = Path.isMutable(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return bl;
        }
    }

    private static native boolean isMutable(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public float getLength() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            float f = Path.getLength(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
            return f;
        }
    }

    private static native float getLength(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void getPointAndTangentOnPath(float f, float[] fArray, float[] fArray2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.getPointAndTangentOnPath(this.peer.getHandle(), f, fArray, fArray2);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void getPointAndTangentOnPath(int var0, float var1, float[] var2, float[] var3);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendRectangle(float f, float f2, float f3, float f4) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.appendRectangle(this.peer.getHandle(), f, f2, f3, f4);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void appendRectangle(int var0, float var1, float var2, float var3, float var4);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendRoundedRectangle(float f, float f2, float f3, float f4, float f5, float f6) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.appendRoundedRectangle(this.peer.getHandle(), f, f2, f3, f4, f5, f6);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void appendRoundedRectangle(int var0, float var1, float var2, float var3, float var4, float var5, float var6);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendEllipse(float f, float f2, float f3, float f4) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.appendEllipse(this.peer.getHandle(), f, f2, f3, f4);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void appendEllipse(int var0, float var1, float var2, float var3, float var4);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendLine(float f, float f2, float f3, float f4) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.appendLine(this.peer.getHandle(), f, f2, f3, f4);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void appendLine(int var0, float var1, float var2, float var3, float var4);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void appendPolygon(float[] fArray, boolean bl) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Path.appendPolygon(this.peer.getHandle(), fArray, bl);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void appendPolygon(int var0, float[] var1, boolean var2);

    public void dispose() {
        this.destroy();
    }

}

