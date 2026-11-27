/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.ContextImpl;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Platform;
import fi.hybrid.hwg.TextElement;
import java.io.IOException;
import java.io.InputStream;

public class Graphics {
    private static final int BITMAP_STREAM_BUFFER_SIZE = 8196;
    private static byte[] bitmapBuf = new byte[8196];
    private NativeProxy contextPeer;

    Graphics(NativeProxy nativeProxy) {
        this.contextPeer = nativeProxy;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void initBitmapPool(int n, int n2, int n3, int n4, int n5) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.initBitmapPool(this.contextPeer.getHandle(), n, n2, n3, n4, n5);
            Platform.returnFromNative(this.contextPeer);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void allocationStats() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.printPoolStats(this.contextPeer.getHandle());
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Bitmap createBitmap(int n, int n2, int n3) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n4 = ContextImpl.createEmptyBitmap(this.contextPeer.getHandle(), n, n2, n3);
            return (Bitmap)Platform.returnFromNative(this.contextPeer, n4);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Bitmap createBitmap(int n, String string, boolean bl) throws IOException {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n2 = ContextImpl.createBitmapFromFile(this.contextPeer.getHandle(), n, string, bl);
            return (Bitmap)Platform.returnFromNativeIO(this.contextPeer, n2);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Bitmap createBitmap(long l, boolean bl) throws IOException {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = ContextImpl.createBitmapFromResource(this.contextPeer.getHandle(), (int)(l >> 32), (int)l, bl);
            return (Bitmap)Platform.returnFromNative(this.contextPeer, n);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Bitmap createBitmap(int n, InputStream inputStream, boolean bl) throws IOException {
        int n2;
        if (inputStream == null) {
            throw new NullPointerException("null source");
        }
        Bitmap bitmap = null;
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            n2 = ContextImpl.createBitmapFromStream(this.contextPeer.getHandle(), n, bl);
            bitmap = (Bitmap)Platform.returnFromNative(this.contextPeer, n2);
        }
        int n3 = 0;
        n2 = 1;
        try {
            while (n2 != 0) {
                n3 = inputStream.read(bitmapBuf, 0, 8196);
                Class clazz2 = fi.hybrid.commons.HGContext.class;
                synchronized (clazz2) {
                    n2 = Bitmap.processImageStream(bitmap.peer.getHandle(), bitmapBuf, n3) ? 1 : 0;
                    Platform.returnFromNativeIO(this.contextPeer);
                }
                if (n2 != 0 || n3 == -1 || inputStream.available() <= 0) continue;
                throw new IOException("extra bytes in stream");
            }
        }
        catch (RuntimeException runtimeException) {
            bitmap.destroy();
            throw runtimeException;
        }
        catch (IOException iOException) {
            bitmap.destroy();
            throw iOException;
        }
        finally {
            inputStream.close();
        }
        return bitmap;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Composite createComposite(int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n3 = ContextImpl.createComposite(this.contextPeer.getHandle(), n, n2);
            return (Composite)Platform.returnFromNative(this.contextPeer, n3);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public TextElement createTextElement(Font font, String string, int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n2 = ContextImpl.createTextElementString(this.contextPeer.getHandle(), font.peer.getHandle(), string, n);
            return (TextElement)Platform.returnFromNative(this.contextPeer, n2);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public TextElement createTextElement(Font font, char[] cArray, int n, int n2, int n3) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n4 = ContextImpl.createTextElementArray(this.contextPeer.getHandle(), font.peer.getHandle(), cArray, n, n2, n3);
            return (TextElement)Platform.returnFromNative(this.contextPeer, n4);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Font createFont(String string, int n, int n2) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n3 = ContextImpl.createFont(this.contextPeer.getHandle(), string, n, n2);
            return (Font)Platform.returnFromNative(this.contextPeer, n3);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void destroyDrawable(Drawable drawable) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.checkIsCurrent(this.contextPeer.getHandle());
            Platform.returnFromNative(this.contextPeer);
            drawable.destroy();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void destroyFont(Font font) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.checkIsCurrent(this.contextPeer.getHandle());
            Platform.returnFromNative(this.contextPeer);
            font.destroy();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.clear(this.contextPeer.getHandle(), n);
            Platform.returnFromNative(this.contextPeer);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void draw(Drawable drawable) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.draw(this.contextPeer.getHandle(), drawable.peer.getHandle());
            Platform.returnFromNative(this.contextPeer);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void readPixels(int[] nArray) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            ContextImpl.readPixels(this.contextPeer.getHandle(), nArray);
            Platform.returnFromNative(this.contextPeer);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public int getAllocatedVidMem() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = ContextImpl.allocatedVidMem(this.contextPeer.getHandle());
            Platform.returnFromNative(this.contextPeer);
            return n;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    NativeProxy createUninitializedBitmap(int n, boolean bl) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n2 = ContextImpl.createUninitializedBitmap(this.contextPeer.getHandle(), n, bl);
            return this.contextPeer.getContext().returnFromNative(n2);
        }
    }

}

