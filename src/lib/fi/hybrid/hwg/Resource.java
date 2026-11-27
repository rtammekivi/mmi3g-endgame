/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;

public class Resource {
    protected NativeProxy peer;

    protected Resource() {
    }

    protected Resource(NativeProxy nativeProxy) {
        this.peer = nativeProxy;
        nativeProxy.setJavaPeer(this);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void destroy() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Resource.dispose(this.peer.getHandle());
            this.peer.getContext().returnFromNative();
        }
    }

    private static native void dispose(int var0);

}

