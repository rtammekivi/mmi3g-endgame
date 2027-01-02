/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.IImageLoader;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.LRUCache;
import de.audi.tghu.hmi.view.LRUCacheImpl;
import fi.hybrid.a2dg.Graphics2D;
import fi.hybrid.hwg.Bitmap;
import java.io.InputStream;
import java.net.URL;
import fi.hybrid.hwg.Drawable;

public class ImageLoader
implements IImageLoader {
    public static final int CACHE_SIZE_MAIN = 4000000;
    protected static final int CACHE_SIZE_COMBI = 1000000;
    protected static final int CACHE_SIZE_REAR_1 = 4000000;
    protected static final int CACHE_SIZE_REAR_2 = 4000000;
    public static final int CACHE_SIZE_POI = 200000;
    public static final int CACHE_SIZE_RESSOURCE_ICONS = 200000;
    private static LogChannel logHybridCalls;
    private static LogChannel logMemoryDump;
    private static final boolean DEBUG = false;
    private static final boolean CACHE_IMAGES = true;
    private static final boolean LOAD_FROM_FILE;
    private static final String DEFAULT_IMAGE_HYBRID = "default.png";
    protected static String imageRoot;
    private LRUCache bitmapCache;
    private Bitmap emptyImage = null;
    private Bitmap errorImage = null;
    private HMITerminalImpl terminal;
    private LRUCache poiBitmapCache;
    private LRUCache ressourceIconBitmapCache;

    protected ImageLoader(int n, int n2, int n3, HMITerminalImpl hMITerminalImpl) {
        this.terminal = hMITerminalImpl;
        this.bitmapCache = new LRUCacheImpl(n, hMITerminalImpl);
        this.poiBitmapCache = new LRUCacheImpl(n2, hMITerminalImpl);
        this.ressourceIconBitmapCache = new LRUCacheImpl(n3, hMITerminalImpl);
        logHybridCalls = Framework.getLogChannel("Ext.HybridHWGCalls");
        logMemoryDump = Framework.getLogChannel("Ext.MemoryDump");
    }

    public void clearImageCache() {
        this.bitmapCache.clear();
        this.poiBitmapCache.clear();
        this.ressourceIconBitmapCache.clear();
        if (this.emptyImage != null) {
            this.terminal.getHWGManager().getGraphicsHWG().destroyDrawable(this.emptyImage);
            this.emptyImage = null;
        }
        if (this.errorImage != null) {
            this.terminal.getHWGManager().getGraphicsHWG().destroyDrawable(this.errorImage);
            this.errorImage = null;
        }
    }

    public Object getHybridImageFromCache(int n, int n2) {
        return this.bitmapCache.get(new Integer(n));
    }

    public Object loadHybridImage(String string, boolean bl, int n) {
        if (string == null) {
            return this.getHybridErrorImage();
        }
        Bitmap bitmap = null;
        int n2 = string.hashCode();
        if (bl && (bitmap = (Bitmap)this.poiBitmapCache.get(new Integer(n2))) != null) {
            return bitmap;
        }
        try {
            AbstractWidget.widgetsActivator.logTimestamp("ImageLoader.loadHybridImage: loading file: " + string);
            logHybridCalls.log(10000000, "ImageLoader#loadHybridImage before createBitmap call");
            bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(n, string, false);
            logHybridCalls.log(10000000, "ImageLoader#loadHybridImage after createBitmap call");
        }
        catch (Exception exception) {
            AbstractWidget.logChannel.log(10000, "ERR: ImageLoader.loadHybridImage(): error loading image: %1", (Object)string);
        }
        if (bitmap == null) {
            return this.getHybridErrorImage();
        }
        if (bl) {
            this.poiBitmapCache.put(new Integer(n2), bitmap, bitmap.getWidth() * bitmap.getHeight(), n);
        }
        return bitmap;
    }

    public Object getRessourceIconViaExtractor(int n, boolean bl, int n2) {
        if (n < 0) {
            return this.getHybridErrorImage();
        }
        Bitmap bitmap = null;
        if (bl && (bitmap = (Bitmap)this.ressourceIconBitmapCache.get(new Integer(n))) != null) {
            return bitmap;
        }
        try {
            AbstractWidget.logChannel.log(10000000, "ImageLoader#getRessourceIconViaExtractor: trying to load icon with ressourceID: %1", (long)n);
            logHybridCalls.log(10000000, "ImageLoader#getRessourceIconViaExtractor before createBitmap call");
            Framework.getLogChannel("Fw.Widgets.icon").log(10000000, "ImageLoader#getRessourceIconViaExtractor before createBitmap call, resource ID: %1", (long)n);
            bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(n, false);
            Framework.getLogChannel("Fw.Widgets.icon").log(10000000, "ImageLoader#getRessourceIconViaExtractor after createBitmap call");
            logHybridCalls.log(10000000, "ImageLoader#getRessourceIconViaExtractor after createBitmap call");
        }
        catch (Exception exception) {
            AbstractWidget.logChannel.log(10000, "ERR: ImageLoader#getRessourceIconViaExtractor: error loading icon with ressourceID: %1", (long)n);
            Framework.getLogChannel("Fw.Widgets.icon").log(10000, exception);
        }
        if (bitmap == null) {
            return this.getHybridErrorImage();
        }
        if (bl) {
            this.ressourceIconBitmapCache.put(new Integer(n), bitmap, bitmap.getWidth() * bitmap.getHeight(), n2);
        }
        return bitmap;
    }

    public Object getRessourceIconViaPath(String string, boolean bl, int n) {
        if (string == null) {
            return this.getHybridErrorImage();
        }
        Bitmap bitmap = null;
        if (bl && (bitmap = (Bitmap)this.ressourceIconBitmapCache.get((Comparable)(string))) != null) {
            return bitmap;
        }
        try {
            bitmap = (Bitmap)this.doLoadHybridBitmap(-1, string, false, n);
        }
        catch (Exception exception) {
            AbstractWidget.logChannel.log(10000, "ERR: ImageLoader#getRessourceIcon: error loading icon with resourcePath: %1", (Object)string);
            Framework.getLogChannel("Fw.Widgets.icon").log(10000, exception);
        }
        if (bitmap == null) {
            return this.getHybridErrorImage();
        }
        if (bl) {
            this.ressourceIconBitmapCache.put((Comparable)(string), bitmap, bitmap.getWidth() * bitmap.getHeight(), n);
        }
        return bitmap;
    }

    public Object loadHybridImage(int n, InputStream inputStream, int n2) {
        return this.doLoadHybridBitmap(n, inputStream, true, n2);
    }

    public Object loadHybridImage(int n, InputStream inputStream, boolean bl, int n2) {
        return this.doLoadHybridBitmap(n, inputStream, bl, n2);
    }

    public Object loadHybridImage(int n, String string, boolean bl, int n2) {
        return this.doLoadHybridBitmap(n, Theme.image(imageRoot, string), bl, n2);
    }

    protected Object doLoadHybridBitmap(int n, Object object, boolean bl, int n2) {
        if (object == null) {
            return this.getHybridErrorImage();
        }
        Bitmap bitmap = null;
        if (bl && (bitmap = (Bitmap)this.bitmapCache.get(new Integer(n))) != null) {
            return bitmap;
        }
        try {
            logHybridCalls.log(10000000, "ImageLoader#doLoadHybridBitmap before createBitmap call for id: %1", (long)n);
            if (object instanceof InputStream) {
                bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(n2, (InputStream)object, false);
            } else {
                AbstractWidget.widgetsActivator.logTimestamp("ImageLoader.loadHybridImage: loading file: " + (String)object);
                InputStream adaptedStream = null;
                if (n >= 0 && this.terminal.getTerminalID() == 0 && Theme.isLight()) {
                    adaptedStream = PngLightAdapter.adaptFile((String)object);
                }
                if (adaptedStream != null) {
                    bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(n2, adaptedStream, false);
                } else {
                    bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(n2, (String)object, false);
                }
            }
            logHybridCalls.log(10000000, "ImageLoader#doLoadHybridBitmap after createBitmap call for id: %1 size: %2 : %3", (long)n, (long)bitmap.getWidth(), (long)bitmap.getHeight());
        }
        catch (Exception exception) {
            AbstractWidget.logChannel.log(10000, "ERR: ImageLoader.loadHybridImage(): error loading image: %1", object);
        }
        if (bitmap == null) {
            return this.getHybridErrorImage();
        }
        if (bl) {
            this.bitmapCache.put(new Integer(n), bitmap, bitmap.getWidth() * bitmap.getHeight(), n2);
        }
        return bitmap;
    }

    /*
     * Enabled aggressive block sorting
     * Enabled unnecessary exception pruning
     * Enabled aggressive exception aggregation
     */
    public Object getHybridErrorImage() {
        if (this.errorImage == null) {
            if (!ImageLoader.LOAD_FROM_FILE) {
                ClassLoader classLoader = ImageLoader.class.getClassLoader();
                if (classLoader == null) {
                    classLoader = ClassLoader.getSystemClassLoader();
                }
                final URL resource = classLoader.getResource(ImageLoader.imageRoot + "default.png");
                if (resource != null) {
                    try {
                        ImageLoader.logHybridCalls.log(10000000, "ImageLoader#getHybridErrorImage before createBitmap call");
                        this.errorImage = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, resource.openStream(), false);
                        ImageLoader.logHybridCalls.log(10000000, "ImageLoader#getHybridErrorImage after createBitmap call");
                    }
                    catch (final Exception ex) {
                        AbstractWidget.logChannel.log(10000, "ERR: ImageLoader.getHybridErrorImage()");
                    }
                }
                else {
                    return this.errorImage = this.loadHybridBitmapFromMemory();
                }
            }
            else {
                try {
                    AbstractWidget.widgetsActivator.logTimestamp("ImageLoader.loadHybridImage: loading file: " + ImageLoader.imageRoot + "default.png");
                    ImageLoader.logHybridCalls.log(10000000, "ImageLoader#getHybridErrorImage before createBitmap call");
                    this.errorImage = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, ImageLoader.imageRoot + "default.png", false);
                    ImageLoader.logHybridCalls.log(10000000, "ImageLoader#getHybridErrorImage after createBitmap call");
                }
                catch (final Exception ex2) {
                    AbstractWidget.logChannel.log(10000, "ERR: ImageLoader.getHybridErrorImage(): error loading image");
                }
            }
            if (this.errorImage == null) {
                this.errorImage = this.loadHybridBitmapFromMemory();
            }
        }
        return this.errorImage;
    }

    private Bitmap loadHybridBitmapFromMemory() {
        Bitmap bitmap = null;
        try {
            logHybridCalls.log(10000000, "ImageLoader#loadHybridBitmapFromMemory before createBitmap call");
            bitmap = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, 16, 16);
            logHybridCalls.log(10000000, "ImageLoader#loadHybridBitmapFromMemory after createBitmap call");
        }
        catch (Exception exception) {
            exception.printStackTrace();
        }
        Graphics2D graphics2D = Graphics2D.getInstance();
        graphics2D.bindTarget(bitmap);
        graphics2D.clear(-16711936);
        graphics2D.releaseTarget();
        return bitmap;
    }

    public static void setImagePath(String string) {
        imageRoot = string;
    }

    public Object getEmptyImage() {
        if (this.emptyImage == null) {
            logHybridCalls.log(10000000, "ImageLoader#getEmptyImage before createBitmap call");
            this.emptyImage = this.terminal.getHWGManager().getGraphicsHWG().createBitmap(1, 1, 1);
            logHybridCalls.log(10000000, "ImageLoader#getEmptyImage after createBitmap call");
            Graphics2D graphics2D = Graphics2D.getInstance();
            graphics2D.bindTarget(this.emptyImage);
            graphics2D.clear(0);
            graphics2D.releaseTarget();
        }
        return this.emptyImage;
    }

    public void newScreenInCache(Screen screen) {
    }

    public void screenRemovedFromCache(Screen screen) {
    }

    public void dumpBitmapCaches() {
        Object[] objectArray;
        int n;
        if (this.bitmapCache != null) {
            logMemoryDump.log(10000000, "ImageLoader#dumpBitmapCache start dumping GUIDE-images");
            objectArray = (Object[])(Object)this.bitmapCache.elements();
            for (n = 0; n < objectArray.length; ++n) {
                logMemoryDump.log(10000000, "ImageLoader#dumpBitmapCache nextBitmap, width: %1 height: %2", (long)((Bitmap)objectArray[n]).getWidth(), (long)((Bitmap)objectArray[n]).getHeight());
            }
            logMemoryDump.log(10000000, "ImageLoader#dumpBitmapCache finished dumping GUIDE-images");
        }
        if (this.ressourceIconBitmapCache != null) {
            logMemoryDump.log(10000000, "ImageLoader#dumpBitmapCache start dumping RessourceIcon-images");
            objectArray = (Object[])(Object)this.ressourceIconBitmapCache.elements();
            for (n = 0; n < objectArray.length; ++n) {
                logMemoryDump.log(10000000, "ImageLoader#dumpBitmapCache nextRessourceIcon, width: %1 height: %2", (long)((Bitmap)objectArray[n]).getWidth(), (long)((Bitmap)objectArray[n]).getHeight());
            }
            logMemoryDump.log(10000000, "ImageLoader#dumpBitmapCache finished dumping RessourceIcon-images");
        }
    }

    static {
        imageRoot = "images/";
        String string = System.getProperty("ImageRoot");
        if (string != null) {
            imageRoot = string + "/";
            LOAD_FROM_FILE = true;
        } else {
            imageRoot = "/images/";
            LOAD_FROM_FILE = false;
        }
    }
}

