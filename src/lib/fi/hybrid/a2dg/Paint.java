/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.a2dg;

import fi.hybrid.a2dg.Disposable;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.commons.HGContext;
import fi.hybrid.hwg.Resource;

public abstract class Paint
extends Resource
implements Disposable {
    public static final int TYPE_SOLID = 1;
    public static final int TYPE_LINEARGRADIENT = 2;
    public static final int TYPE_RADIALGRADIENT = 3;

    int getPeerHandle() {
        return this.peer.getHandle();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected Paint(int n) {
        HGContext hGContext = Graphics2D.getInstance().ctx;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            this.peer = hGContext.returnFromNative(Paint.create(hGContext.getHandle(), n));
            this.peer.setJavaPeer(this);
        }
    }

    private static native int create(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getType() {
        int n = 0;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n = Paint.getType(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
        return n;
    }

    private static native int getType(int var0);

    public void dispose() {
        this.destroy();
    }

}

