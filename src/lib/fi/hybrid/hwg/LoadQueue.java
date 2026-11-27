/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.Platform;
import fi.hybrid.hwg.Resource;
import java.io.IOException;

public class LoadQueue {
    protected NativeProxy peer;

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Batch createAndEnqueueBatch(Graphics graphics, int[] nArray, String[] stringArray, boolean[] blArray) {
        if (graphics == null || nArray == null || stringArray == null || blArray == null) {
            throw new NullPointerException();
        }
        if (nArray.length != stringArray.length || nArray.length != blArray.length) {
            throw new IllegalArgumentException("Arrays of different size.");
        }
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Batch batch = null;
            int n = LoadQueue.createBatch(this.peer.getHandle(), stringArray.length);
            batch = (Batch)Platform.returnFromNative(this.peer, n);
            batch.reserveJava(stringArray.length);
            for (int i = 0; i < stringArray.length; ++i) {
                NativeProxy nativeProxy = graphics.createUninitializedBitmap(nArray[i], blArray[i]);
                batch.push(nativeProxy, stringArray[i]);
            }
            LoadQueue.enqueueBatch(this.peer.getHandle(), batch.peer.getHandle());
            return batch;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void destroy(Batch batch) {
        if (batch == null) {
            throw new NullPointerException();
        }
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            LoadQueue.destroyBatch(this.peer.getHandle(), batch.peer.getHandle());
            Platform.returnFromNative(this.peer);
        }
    }

    protected LoadQueue(NativeProxy nativeProxy) {
        this.peer = nativeProxy;
        nativeProxy.setJavaPeer(this);
    }

    private static native int createBatch(int var0, int var1);

    private static native void destroyBatch(int var0, int var1);

    private static native void enqueueBatch(int var0, int var1);

    public static class Batch
    extends Resource {
        protected NativeProxy[] proxies = null;
        protected int pushIndex = 0;

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public boolean isAllCompleted() {
            Class clazz = fi.hybrid.commons.HGContext.class;
            synchronized (clazz) {
                boolean bl = Batch.isAllCompleted(this.peer.getHandle());
                Platform.returnFromNative(this.peer);
                return bl;
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public boolean isCompleted(int n) {
            Class clazz = fi.hybrid.commons.HGContext.class;
            synchronized (clazz) {
                boolean bl = Batch.isCompleted(this.peer.getHandle(), n);
                Platform.returnFromNative(this.peer);
                return bl;
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public Bitmap[] acquireAllBitmaps() throws IOException {
            if (this.proxies == null) {
                throw new RuntimeException("No bitmaps added to queue.");
            }
            Bitmap[] bitmapArray = new Bitmap[this.proxies.length];
            Class clazz = fi.hybrid.commons.HGContext.class;
            synchronized (clazz) {
                Batch.acquireAllBitmaps(this.peer.getHandle());
                Platform.returnFromNativeIO(this.peer);
                int n = 0;
                for (n = 0; n < this.proxies.length; ++n) {
                    bitmapArray[n] = (Bitmap)this.proxies[n].getJavaPeer();
                }
                return bitmapArray;
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public Bitmap acquireBitmap(int n) throws IOException {
            if (this.proxies == null) {
                throw new RuntimeException("No bitmaps added to queue.");
            }
            Class clazz = fi.hybrid.commons.HGContext.class;
            synchronized (clazz) {
                Batch.acquireBitmap(this.peer.getHandle(), n);
                Platform.returnFromNativeIO(this.peer);
                Bitmap bitmap = (Bitmap)this.proxies[n].getJavaPeer();
                return bitmap;
            }
        }

        protected Batch(NativeProxy nativeProxy) {
            super(nativeProxy);
        }

        void reserveJava(int n) {
            this.proxies = new NativeProxy[n];
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        void push(NativeProxy nativeProxy, String string) {
            if (this.proxies == null) {
                throw new NullPointerException();
            }
            Class clazz = fi.hybrid.commons.HGContext.class;
            synchronized (clazz) {
                this.proxies[this.pushIndex++] = nativeProxy;
                Batch.push(this.peer.getHandle(), nativeProxy.getHandle(), string);
                Platform.returnFromNative(this.peer);
            }
        }

        private static native void acquireAllBitmaps(int var0);

        private static native void acquireBitmap(int var0, int var1);

        private static native boolean isAllCompleted(int var0);

        private static native boolean isCompleted(int var0, int var1);

        private static native void push(int var0, int var1, String var2);
    }
}

