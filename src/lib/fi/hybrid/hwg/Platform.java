/*
 * Decompiled with CFR 0.152.
 */
package fi.hybrid.hwg;

import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.commons.ClassProxy;
import fi.hybrid.commons.HGContext;
import fi.hybrid.commons.HGException;
import fi.hybrid.commons.NativeProxy;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Composite;
import fi.hybrid.hwg.Context;
import fi.hybrid.hwg.ContextImpl;
import fi.hybrid.hwg.Display;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.LoadQueue;
import fi.hybrid.hwg.NativeProxyWarningFinalizer;
import fi.hybrid.hwg.Resource;
import fi.hybrid.hwg.Surface;
import fi.hybrid.hwg.TextElement;
import java.io.IOException;
import java.util.StringTokenizer;

public class Platform
extends Resource {
    private static Platform theInstance = null;
    private HGContext ctx = HGContext.getInstance();
    static NativeProxyWarningFinalizer ctxProxy = null;
    static final int PLATFORM_CLASSID = 0;
    static final int DISPLAY_CLASSID = 1;
    static final int SURFACE_CLASSID = 2;
    static final int CONTEXT_CLASSID = 3;
    static final int GRAPHICS_CLASSID = 4;
    static final int BITMAP_CLASSID = 5;
    static final int COMPOSITE_CLASSID = 6;
    static final int TEXTELEMENT_CLASSID = 7;
    static final int FONT_CLASSID = 8;
    static final int LOADQUEUE_CLASSID = 9;
    static final int BATCH_CLASSID = 10;

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private static void addFontPaths(int n, String string, HGContext hGContext) {
        String string2 = System.getProperty("path.separator");
        if (string != null) {
            StringTokenizer stringTokenizer = new StringTokenizer(string, string2);
            while (stringTokenizer.hasMoreElements()) {
                String string3 = (String)stringTokenizer.nextElement();
                if (string3.length() == 0) continue;
                Class clazz = fi.hybrid.commons.HGContext.class;
                synchronized (clazz) {
                    Platform.addFontPath(n, string3, hGContext.getHandle());
                    hGContext.returnFromNative();
                }
            }
        }
    }

    private static native void addFontPath(int var0, String var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private Platform() {
        this.ctx.registerClassProxy(3, new HWGClassProxy());
        String string = HGContext.getPropertyAsString("hybrid.audi2DLibraryVersion");
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Platform.checkLibraryVersion(this.ctx.getHandle(), string);
            this.ctx.returnFromNative();
        }
        int n = 0;
        Class clazz2 = fi.hybrid.commons.HGContext.class;
        synchronized (clazz2) {
            n = Platform.createPathList(this.ctx.getHandle());
            this.ctx.returnFromNative();
        }
        try {
            Platform.addFontPaths(n, System.getProperty("hwg.font.path"), this.ctx);
            Platform.addFontPaths(n, System.getProperty("user.dir"), this.ctx);
        }
        catch (RuntimeException runtimeException) {
            System.out.println("Font path initialization failed, not all fonts might be accessible");
        }
        clazz2 = fi.hybrid.commons.HGContext.class;
        synchronized (clazz2) {
            HGContext hGContext = this.ctx;
            this.peer = hGContext.returnFromNative(Platform.create(hGContext.getHandle(), n));
            this.peer.setJavaPeer(this);
        }
    }

    private static native void checkLibraryVersion(int var0, String var1);

    private static native int createPathList(int var0);

    private static native int create(int var0, int var1);

    public static Platform getInstance() {
        if (theInstance == null) {
            theInstance = new Platform();
        }
        return theInstance;
    }

    public static String getLibraryVersion() {
        return HGContext.getPropertyAsString("hybrid.audi2DLibraryVersion");
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public LoadQueue getLoadQueue() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            int n = Platform.getLoadQueue(this.peer.getHandle());
            return (LoadQueue)this.ctx.returnFromNative(n).getJavaPeer();
        }
    }

    private static native int getLoadQueue(int var0);

    public static void shutdown() {
        Graphics2D.shutdown();
        if (theInstance != null) {
            theInstance.deinit();
            theInstance.destroy();
            theInstance = null;
        }
        HGContext hGContext = HGContext.getInstance();
        HGContext.shutdown();
        if (ctxProxy != null) {
            ctxProxy.forceFinalize();
            ctxProxy = null;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Display getDisplay(int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            return (Display)this.ctx.returnFromNative(Platform.getDisplay(this.peer.getHandle(), n)).getJavaPeer();
        }
    }

    private static native int getDisplay(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private void deinit() {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Platform.deinitDisplays(this.peer.getHandle());
            this.ctx.returnFromNative();
        }
    }

    private static native void deinitDisplays(int var0);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Context createContext(Display display) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            return (Context)this.ctx.returnFromNative(Platform.createContext(this.peer.getHandle(), ((DisplayImpl)display).peer.getHandle())).getJavaPeer();
        }
    }

    private static native int createContext(int var0, int var1);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public Surface createWindowSurface(Display display, int n) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            return (Surface)this.ctx.returnFromNative(Platform.createWindowSurface(this.peer.getHandle(), ((DisplayImpl)display).peer.getHandle(), n)).getJavaPeer();
        }
    }

    private static native int createWindowSurface(int var0, int var1, int var2);

    public void destroySurface(Surface surface) {
        ((SurfaceImpl)surface).destroy();
    }

    public void destroyContext(Context context) {
        ((ContextImpl)context).destroy();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void makeCurrent(Context context, Surface surface) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            Platform.makeCurrent(this.peer.getHandle(), context == null ? 0 : ((ContextImpl)context).peer.getHandle(), surface == null ? 0 : ((SurfaceImpl)surface).peer.getHandle());
            this.ctx.returnFromNative();
        }
    }

    private static native void makeCurrent(int var0, int var1, int var2);

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void swapBuffers(Surface surface) {
        Class clazz = fi.hybrid.commons.HGContext.class;
        synchronized (clazz) {
            this.swapBuffers(this.peer.getHandle(), ((SurfaceImpl)surface).peer.getHandle());
            this.ctx.returnFromNative();
        }
    }

    private native void swapBuffers(int var1, int var2);

    static Object returnFromNativeIO(NativeProxy nativeProxy, int n) throws IOException {
        try {
            return nativeProxy.getContext().returnFromNative(n).getJavaPeer();
        }
        catch (HGException hGException) {
            switch (hGException.getType()) {
                case 256: {
                    throw new IOException(hGException.getMessage());
                }
            }
            throw new RuntimeException(hGException.getMessage());
        }
    }

    static void returnFromNativeIO(NativeProxy nativeProxy) throws IOException {
        try {
            nativeProxy.getContext().returnFromNative();
        }
        catch (HGException hGException) {
            switch (hGException.getType()) {
                case 256: {
                    throw new IOException(hGException.getMessage());
                }
            }
            throw new RuntimeException(hGException.getMessage());
        }
    }

    static Object returnFromNative(NativeProxy nativeProxy, int n) {
        try {
            return nativeProxy.getContext().returnFromNative(n).getJavaPeer();
        }
        catch (HGException hGException) {
            throw new RuntimeException(hGException.getMessage());
        }
    }

    static void returnFromNative(NativeProxy nativeProxy) {
        try {
            nativeProxy.getContext().returnFromNative();
        }
        catch (HGException hGException) {
            throw new RuntimeException(hGException.getMessage());
        }
    }

    private static class DisplayImpl
    extends Resource
    implements Display {
        private DisplayImpl(NativeProxy nativeProxy) {
            super(nativeProxy);
        }
    }

    private class SurfaceImpl
    extends Resource
    implements Surface {
        private SurfaceImpl(NativeProxy nativeProxy) {
            super(nativeProxy);
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public int getWidth() {
            Class clazz = fi.hybrid.commons.HGContext.class;
            synchronized (clazz) {
                int n = this.getWidth(this.peer.getHandle());
                Platform.this.ctx.returnFromNative();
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
                Platform.this.ctx.returnFromNative();
                return n;
            }
        }

        private native int getHeight(int var1);
    }

    class HWGClassProxy
    implements ClassProxy {
        HWGClassProxy() {
        }

        public Object createInstance(int n, NativeProxy nativeProxy) {
            NativeProxy nativeProxy2 = nativeProxy;
            switch (n) {
                case 1: {
                    return new DisplayImpl(nativeProxy2);
                }
                case 2: {
                    return new SurfaceImpl(nativeProxy2);
                }
                case 3: {
                    return new ContextImpl(nativeProxy2);
                }
                case 5: {
                    return new Bitmap(nativeProxy2);
                }
                case 6: {
                    return new Composite(nativeProxy2);
                }
                case 7: {
                    return new TextElement(nativeProxy2);
                }
                case 8: {
                    return new Font(nativeProxy2);
                }
                case 9: {
                    return new LoadQueue(nativeProxy2);
                }
                case 10: {
                    return new LoadQueue.Batch(nativeProxy2);
                }
            }
            return null;
        }

        public NativeProxy getNativeProxy(Object object) {
            if (object instanceof Bitmap) {
                return ((Bitmap)object).peer;
            }
            return null;
        }
    }
}

