/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.Paint;

public final class SolidPaint
extends Paint {

    public SolidPaint(int n) {
        super(1);
        this.setColor(n);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setColor(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            SolidPaint.setColor(this.peer.getHandle(), n);
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void setColor(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getColor() {
        int n = 0;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n = SolidPaint.getColor(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
        return n;
    }

    private static native int getColor(int var0);

}

