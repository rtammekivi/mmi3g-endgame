// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

import de.audi.tghu.power.PowerNativeConnection;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import java.util.Enumeration;
import java.util.Iterator;
import fi.hybrid.hwg.TextElement;
import fi.hybrid.hwg.Font;
import fi.hybrid.hwg.Drawable;
import fi.hybrid.hwg.Display;
import de.audi.atip.hmi.view.IDisplayManager;
import de.audi.atip.error.DumpInfoProvider;
import de.audi.atip.base.Framework;
import java.util.HashMap;
import de.audi.atip.hmi.view.IImageLoader;
import fi.hybrid.hwg.Bitmap;
import fi.hybrid.hwg.Surface;
import fi.hybrid.hwg.Platform;
import java.util.Hashtable;
import fi.hybrid.hwg.Graphics;
import fi.hybrid.hwg.Context;
import java.util.ArrayList;
import fi.hybrid.hwg.Composite;
import de.audi.atip.log.LogChannel;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.view.IGUIManager;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.Animation;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.Bin;
import de.audi.tghu.hmi.view.DisplayControllerWidget;
import de.audi.tghu.hmi.view.ImageLoader;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RenderInfoProvider;
import de.audi.tghu.hmi.view.ScreenWidget;
import de.audi.tghu.hmi.view.Statistics;
import java.io.Serializable;

public class HWGManager implements IGUIManager
{
    private static final String SEPARATOR_KEY = " : ";
    protected static HMIService hmiService;
    private static final int UNSUPPORTED_DEVELOPMENT_BUILD_IMAGE_ID = 8545;
    public static final int COMPOSITE_TITLE_LINE = 0;
    public static final int COMPOSITE_STATUS_LINE = 1;
    public static final int COMPOSITE_FISHCAN_NORTH = 2;
    public static final int COMPOSITE_FISHCAN_EAST = 3;
    public static final int COMPOSITE_FISHCAN_SOUTH = 4;
    public static final int COMPOSITE_FISHCAN_WEST = 5;
    public static final int COMPOSITE_FISHCAN_SUBTITLE = 6;
    public static final int COMPOSITE_FISHCAN_SPELLER = 7;
    public static final int COMPOSITE_CURSOR_BACKGROUND = 8;
    public static final int COMPOSITE_CURSOR_WHOLE = 9;
    public static final int COMPOSITE_CURSOR_INNER = 10;
    public static final int COMPOSITE_CURSOR_OUTER = 11;
    public static final int COMPOSITE_CURSOR_ARROW_UP = 12;
    public static final int COMPOSITE_CURSOR_ARROW_DOWN = 13;
    public static final int COMPOSITE_CURSOR_LINE = 14;
    public static final int MAX_STATIC_COMPOSITES = 15;
    public static final int BITMAP_CURSOR_INNER = 0;
    public static final int BITMAP_CURSOR_OUTER = 1;
    public static final int BITMAP_CURSOR_LINE = 2;
    public static final int MAX_STATIC_BITMAPS = 3;
    private static final int MAX_MENU_LINES = 9;
    public static final int COMPOSITE_DEPTH_STATISTICS = -100;
    public static final int COMPOSITE_DEPTH_SCREEN_POPIN = 5;
    private static final int COMPOSITE_DEPTH_SCREEN_OVERLAY = 20;
    private static final int COMPOSITE_DEPTH_SCREEN_STANDARD = 30;
    public static final int COMPOSITE_DEPTH_TA_OVERLAY = 0;
    public static final int COMPOSITE_DEPTH_OSD = 5;
    public static final int COMPOSITE_DEPTH_CURSOR = 10;
    public static final int COMPOSITE_DEPTH_SOFTKEY = 20;
    public static final int COMPOSITE_DEPTH_FISHCAN = 30;
    public static final int COMPOSITE_DEPTH_SIDE_BAR_ITEMS = 30;
    public static final int COMPOSITE_DEPTH_TITLE_LINE = 40;
    public static final int COMPOSITE_DEPTH_STATUS_LINE = 40;
    public static final int COMPOSITE_DEPTH_SIDE_BAR = 40;
    public static final int COMPOSITE_DEPTH_MIXED_LIST = 10;
    public static final int COMPOSITE_DEPTH_COMBOBOX_OPEN = 50;
    public static final int COMPOSITE_DEPTH_TOOLTIP = 7;
    public static final int COMPOSITE_DEPTH_MENU = 60;
    public static final int COMPOSITE_DEPTH_SUBTITLE = 60;
    public static final int COMPOSITE_DEPTH_ROTARY = 60;
    public static final int COMPOSITE_DEPTH_SPELLER = 60;
    public static final int COMPOSITE_DEPTH_ROW = 65;
    public static final int COMPOSITE_DEPTH_FUNC_WHEEL = 70;
    private static final int COMPOSITE_DEPTH_BACKGROUND = 900;
    public static final int CONTAINER_COMPOSITE_SCREEN_STANDARD = 0;
    public static final int CONTAINER_COMPOSITE_SCREEN_OVERLAY = 1;
    private Layout layout;
    private static LogChannel logHybridCalls;
    private static LogChannel logMemoryDump;
    private static LogChannel logBinSizes;
    private boolean unsupportedDevelopmentBuild;
    private Composite rootComposite;
    private Composite[] containerComposites;
    private Composite clippingComposite;
    private Bitmap background;
    private Bitmap lightBackground;
    private int terminalID;
    private ArrayList menuLinePool;
    private Context context;
    private Graphics graphicsHWG;
    private Hashtable permanentBitmaps;
    private Platform platform;
    private Surface surface;
    private Composite[] staticComposites;
    private Composite[] staticMenuLines;
    private Bitmap[] staticBitmaps;
    private boolean screenPainted;
    private int drawablesConstructed;
    private int bitmapsConstructed;
    private int textElementsConstructed;
    private int compositesConstructed;
    private int staticCompositesConstructed;
    private int staticBitmapsConstructed;
    private int drawablesFreed;
    private int bitmapsFreed;
    private int textElementsFreed;
    private int compositesFreed;
    private int staticCompositesFreed;
    private int staticBitmapsFreed;
    private int staticDrawablesConstructed;
    private int staticDrawablesFreed;
    private static final boolean useTextureCache;
    private static final boolean useCompositeCache;
    private static final boolean useTextElementCache;
    private static final boolean collectBinStats;
    private static final boolean showMemoryUsage;
    private static final boolean showEventQueueStatistic;
    private ScreenWidget currentScreen;
    private IImageLoader imageLoader;
    private Bitmap sdsMask;
    private HashMap compositeCache;
    private HashMap textureCache;
    private ArrayList textElementCache;
    private static final String ERROR_STRING_BEFORE_DRAW = "HWGManager#draw - before draw call";
    private static final String ERROR_STRING_AFTER_DRAW = "HWGManager#draw - after draw call";
    private static final String ERROR_STRING_BEFORE_SWAP = "HWGManager#swapBuffers - before swapBuffers call";
    private static final String ERROR_STRING_AFTER_SWAP = "HWGManager#swapBuffers - after swapBuffers call";
    private static final String ERROR_STRING_BEFORE_CONTEXT_SWITCH = "HWGManager#swapBuffers - before handleContextSwitch call";
    private static final String ERROR_STRING_AFTER_CONTEXT_SWITCH = "HWGManager#swapBuffers - after handleContextSwitch call";
    private static final String ERROR_STRING_BEFORE_MAKE_CONTEXT_CURRENT = "HWGManager#makeContextCurrent - before makeContextCurrent call";
    private static final String ERROR_STRING_AFTER_MAKE_CONTEXT_CURRENT = "HWGManager#makeContextCurrent - after makeContextCurrent call";
    private static final String ERROR_INFO_AFTER_SURFACE_CREATION = "HWGManager#initializeHWGGraphics - after surface initialization";
    private static final String ERROR_INFO_BEFORE_SURFACE_CREATION = "HWGManager#initializeHWGGraphics - after context initialization, before surface initialization";
    private static final String ERROR_INFO_BEFORE_CONTEXT_CREATION = "HWGManager#initializeHWGGraphics - after display initialization, before context initialization";
    private static final String ERROR_INFO_BEFORE_DISPLAY_INIT = "HWGManager#initializeHWGGraphics - after platform initialization, before display initialization";
    private static final String ERROR_INFO_BEFORE_PLATFORM_INIT = "HWGManager#initializeHWGGraphics - before platform initialization";
    private String errorInfo;
    protected boolean drawMissing;
    private Statistics statistics;
    private static HWGManager[] hwgManagers;
    
    protected HWGManager(final int terminalID) {
        this.layout = null;
        this.unsupportedDevelopmentBuild = false;
        this.rootComposite = null;
        this.containerComposites = new Composite[4];
        this.clippingComposite = null;
        this.menuLinePool = null;
        this.permanentBitmaps = null;
        this.staticComposites = null;
        this.staticMenuLines = null;
        this.staticBitmaps = null;
        this.screenPainted = false;
        this.drawablesConstructed = 0;
        this.bitmapsConstructed = 0;
        this.textElementsConstructed = 0;
        this.compositesConstructed = 0;
        this.staticCompositesConstructed = 0;
        this.staticBitmapsConstructed = 0;
        this.drawablesFreed = 0;
        this.bitmapsFreed = 0;
        this.textElementsFreed = 0;
        this.compositesFreed = 0;
        this.staticCompositesFreed = 0;
        this.staticBitmapsFreed = 0;
        this.staticDrawablesConstructed = 0;
        this.staticDrawablesFreed = 0;
        this.compositeCache = new HashMap();
        this.textureCache = new HashMap();
        this.textElementCache = new ArrayList();
        this.errorInfo = "";
        this.drawMissing = false;
        this.terminalID = terminalID;
    }
    
    public static HWGManager getInstance(final int n) {
        HWGManager hwgManager = null;
        if (n < HWGManager.hwgManagers.length && HWGManager.hwgManagers[n] != null) {
            hwgManager = HWGManager.hwgManagers[n];
        }
        if (hwgManager == null) {
            hwgManager = new HWGManager(n);
            HWGManager.hwgManagers[n] = hwgManager;
            Framework.getErrorManager().registerDumpInfoProvider(new RenderInfoProvider(n));
        }
        return hwgManager;
    }
    
    public void initializeHWGManager(final Layout layout, final IImageLoader imageLoader) {
        this.layout = layout;
        this.imageLoader = imageLoader;
        HWGManager.logHybridCalls = Framework.getLogChannel("Ext.HybridHWGCalls");
        HWGManager.logMemoryDump = Framework.getLogChannel("Ext.MemoryDump");
        HWGManager.logBinSizes = Framework.getLogChannel("Ext.BinSizes");
        this.errorInfo = "HWGManager#initializeHWGManger - before graphics initialization";
        if (this.platform == null) {
            this.initializeHWGGraphics();
        }
        this.errorInfo = "HWGManager#initializeHWGGraphics - after graphics initialization";
        this.makeContextCurrent();
        this.initializeStaticElements();
        this.draw();
        this.swapBuffers();
    }
    
    private void initializeHWGGraphics() {
        this.errorInfo = ERROR_INFO_BEFORE_PLATFORM_INIT;
        logHybridCalls.log(10000000, this.errorInfo);
        this.platform = Platform.getInstance();
        this.errorInfo = ERROR_INFO_BEFORE_DISPLAY_INIT;
        logHybridCalls.log(10000000, this.errorInfo);
        Display display = this.platform.getDisplay(this.terminalID);
        this.errorInfo = ERROR_INFO_BEFORE_CONTEXT_CREATION;
        logHybridCalls.log(10000000, this.errorInfo);
        this.context = this.platform.createContext(display);
        int n = IDisplayManager.displayableMapping[0];
        String string = System.getProperty("ComponentID");
        if (string != null) {
            try {
                n = Integer.parseInt(string);
            }
            catch (NumberFormatException numberFormatException) {
                AbstractWidget.logChannel.log(100000, "HWGManager#constructor error when trying to parse system property 'HardwareLayer'= %1 - using default componentID: %2", (Object)string, 16L);
            }
        }
        this.errorInfo = ERROR_INFO_BEFORE_SURFACE_CREATION;
        logHybridCalls.log(10000000, this.errorInfo);
        this.surface = this.platform.createWindowSurface(display, n);
        this.errorInfo = ERROR_INFO_AFTER_SURFACE_CREATION;
        logHybridCalls.log(10000000, this.errorInfo);
        this.makeContextCurrent();
        this.graphicsHWG = this.context.getGraphics();
        this.graphicsHWG.clear(0);
    }
    
    private void initializeStaticElements() {
        final int distance = this.layout.getDistance(1);
        final int distance2 = this.layout.getDistance(2);
        if (this.rootComposite == null) {
            this.rootComposite = this.getComposite(distance, distance2);
        }
        if (this.containerComposites[0] == null) {
            this.containerComposites[0] = this.getComposite(distance, distance2);
            this.rootComposite.addDrawable(this.containerComposites[0], 30);
        }
        if (this.containerComposites[1] == null) {
            this.containerComposites[1] = this.getComposite(distance, distance2);
            this.rootComposite.addDrawable(this.containerComposites[1], 20);
        }
        this.initializeStaticComposites();
        this.initializeStaticBitmaps();
        if (this.permanentBitmaps == null) {
            this.permanentBitmaps = new Hashtable();
        }
    }
    
    private void initializeStaticComposites() {
        if (this.staticComposites == null) {
            this.staticComposites = new Composite[15];
        }
        for (int i = 8; i < 15; ++i) {
            this.staticComposites[i] = this.layout.buildStaticComposite(this, i);
            if (this.staticComposites[i] != null) {
                ++this.staticCompositesConstructed;
                ++this.staticDrawablesConstructed;
            }
        }
        this.staticComposites[0] = this.layout.buildStaticCompositeTitleLine(this);
        if (this.staticComposites[0] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[1] = this.layout.buildStaticCompositeStatusLine(this);
        if (this.staticComposites[1] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[2] = this.layout.buildStaticCompositeFishcanNorth(this);
        if (this.staticComposites[2] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[5] = this.layout.buildStaticCompositeFishcanWest(this);
        if (this.staticComposites[5] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[3] = this.layout.buildStaticCompositeFishcanEast(this);
        if (this.staticComposites[3] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[4] = this.layout.buildStaticCompositeFishcanSouth(this);
        if (this.staticComposites[4] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[6] = this.layout.buildStaticCompositeFishcanSubtitle(this);
        if (this.staticComposites[6] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.staticComposites[7] = this.layout.buildStaticCompositeFishcanSpeller(this);
        if (this.staticComposites[7] != null) {
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
        this.initializeMenuLines();
    }
    
    private void initializeMenuLines() {
        if (this.staticMenuLines == null) {
            this.staticMenuLines = new Composite[9];
        }
        for (int i = 0; i < 9; ++i) {
            this.staticMenuLines[i] = this.layout.buildMenuLine(this);
            ++this.staticCompositesConstructed;
            ++this.staticDrawablesConstructed;
        }
    }
    
    private void initializeStaticBitmaps() {
        if (this.staticBitmaps == null) {
            this.staticBitmaps = new Bitmap[3];
        }
        for (int i = 0; i < 3; ++i) {
            this.staticBitmaps[i] = this.layout.buildStaticBitmap(this, i);
            if (this.staticBitmaps[i] != null) {
                ++this.staticBitmapsConstructed;
                ++this.staticDrawablesConstructed;
            }
        }
    }
    
    public static void setHMIService(final HMIService hmiService) {
        HWGManager.hmiService = hmiService;
    }
    
    public boolean screenWasPainted() {
        return this.screenPainted;
    }
    
    public Composite getComposite(final int n, final int n2) {
        if (HWGManager.useCompositeCache) {
            final StringBuffer sb = new StringBuffer(n);
            sb.append(" : ").append(n2);
            ArrayList list = (ArrayList)this.compositeCache.get(sb);
            if (list != null) {
                if (list.size() > 0) {
                    return (Composite)list.remove(0);
                }
            }
            else {
                list = new ArrayList();
                this.compositeCache.put(sb, list);
            }
        }
        HWGManager.logHybridCalls.log(10000000, "HWGManager#getComposite before getComposite call");
        final Composite composite = this.graphicsHWG.createComposite(n, n2);
        HWGManager.logHybridCalls.log(10000000, "HWGManager#getComposite after getComposite call");
        ++this.drawablesConstructed;
        ++this.compositesConstructed;
        return composite;
    }
    
    public Composite getMenuLine() {
        Composite composite = null;
        int n = this.menuLinePool.size();
        if (n > 0) {
            composite = (Composite)this.menuLinePool.remove(n - 1);
            if (!this.clippingComposite.addDrawable(composite, 60)) {
                AbstractWidget.logChannel.log(10000, "HWGManager#getMenuLine composite is already added to clipping composite");
            }
        } else {
            AbstractWidget.logChannel.log(1000, "HWGManager#getMenuLine no more composite in pool, returning static menuLine at position 0");
            composite = this.staticMenuLines[0];
            this.handlePageFlipError();
        }
        return composite;
    }
    
    public void releaseDrawableMenuLine(final Drawable drawable) {
        if (!this.clippingComposite.removeDrawable(drawable)) {
            AbstractWidget.logChannel.log(10000000, "HWGManager#releaseDrawableMenuLine drawable was already removed from the clipping composite");
        }
    }
    
    public Drawable[] getPageFlipComposites() {
        return this.clippingComposite.getAllDrawables();
    }
    
    public Bitmap getPermanentBitmap(final int n, final int n2) {
        if (this.permanentBitmaps == null) {
            this.permanentBitmaps = new Hashtable();
        }
        Bitmap uncachedBitmap = (Bitmap)this.permanentBitmaps.get(new Integer(n));
        if (uncachedBitmap == null) {
            uncachedBitmap = this.getUncachedBitmap(n, n2);
            if (uncachedBitmap == null) {
                AbstractWidget.logChannel.log(10000, "HWGManager#getPermanentBitmap cannot find image with id: %1", n);
                return null;
            }
            ++this.staticDrawablesConstructed;
            ++this.staticBitmapsConstructed;
            this.permanentBitmaps.put(new Integer(n), uncachedBitmap);
            if (HWGManager.collectBinStats) {
                Bin.insertBitmap(uncachedBitmap);
            }
        }
        return uncachedBitmap;
    }
    
    public void removeStaticElements() {
        this.makeContextCurrent();
        this.clearDeep(this.rootComposite);
        this.clearPermanentBitmaps();
        this.destroyStandardComposites();
    }
    
    public void doErrorHandling(final Exception ex, final int n) {
        Framework.getErrorManager().handleError(ex, "HWGManager#doErrorHandling", 0, 0, 0);
        this.makeContextCurrent();
        this.clearStandardContainerComposites();
        this.draw();
        this.swapBuffers();
    }
    
    public Composite getStaticComposite(final int n) {
        if (n >= 0 && n < 15) {
            return this.staticComposites[n];
        }
        AbstractWidget.logChannel.log(10000, "HWGManager#getStaticComposite no composite for id: %1", n);
        return this.staticComposites[0];
    }
    
    public Bitmap getStaticBitmap(final int n) {
        if (n >= 0 && n < 3) {
            return this.staticBitmaps[n];
        }
        AbstractWidget.logChannel.log(10000, "HWGManager#getStaticBitmap no bitmap for id: %1", n);
        return null;
    }
    
    public TextElement getTextElement(final Font font, final String string, final int color) {
        final int c = Theme.isLight() ? Theme.lightColor(color) : color;
        if (HWGManager.useTextElementCache && this.textElementCache.size() > 0) {
            final TextElement textElement = (TextElement)this.textElementCache.remove(0);
            textElement.setFont(font);
            textElement.setColor(c);
            textElement.setString(string);
            textElement.setPosition(0, 0);
            textElement.enableFade(false);
            textElement.setBaselinePos(0, 0);
            return textElement;
        }
        HWGManager.logHybridCalls.log(10000000, "HWGManager#getTextElement before getTextElement call");
        final TextElement textElement2 = this.graphicsHWG.createTextElement(font, string, c);
        HWGManager.logHybridCalls.log(10000000, "HWGManager#getTextElement after getTextElement call");
        ++this.drawablesConstructed;
        ++this.textElementsConstructed;
        return textElement2;
    }
    
    public void setUnsupportedDevelopmentBuild(final boolean unsupportedDevelopmentBuild) {
        this.unsupportedDevelopmentBuild = unsupportedDevelopmentBuild;
        AbstractWidget.logChannel.log(10000000, "HWGManager#setUnsupportedDevelopmentBuild is: ", this.unsupportedDevelopmentBuild);
    }
    
    public Bitmap getBitmap(final int n, final int n2) {
        return (Bitmap)HWGManager.hmiService.getImage(n, this.terminalID, n2);
    }
    
    public Bitmap getResourceIconViaExtractor(final int n, final int n2) {
        return (Bitmap)this.imageLoader.getRessourceIconViaExtractor(n, true, n2);
    }
    
    public Bitmap getResourceIconViaPath(final String s, final int n) {
        return (Bitmap)this.imageLoader.getRessourceIconViaPath(s, true, n);
    }
    
    public Bitmap getBitmap(final int n, final int n2, final int n3) {
        final StringBuffer sb = new StringBuffer(n);
        sb.append(" : ").append(n2).append(" : ").append(n3);
        if (HWGManager.useTextureCache) {
            ArrayList list = (ArrayList)this.textureCache.get(sb);
            if (list != null) {
                if (list.size() > 0) {
                    return (Bitmap)list.remove(0);
                }
            }
            else {
                list = new ArrayList();
                this.textureCache.put(sb, list);
            }
        }
        HWGManager.logHybridCalls.log(10000000, "HWGManager#getBitmap before getBitmap for softwarerendering call size: %1", sb);
        final Bitmap bitmap = this.graphicsHWG.createBitmap(n, n2, n3);
        HWGManager.logHybridCalls.log(10000000, "HWGManager#getBitmap after getBitmap for softwarerendering call size: %1", sb);
        if (HWGManager.collectBinStats) {
            Bin.insertBitmap(bitmap);
        }
        ++this.drawablesConstructed;
        ++this.bitmapsConstructed;
        return bitmap;
    }
    
    public Graphics getGraphicsHWG() {
        return this.graphicsHWG;
    }
    
    public void setMenuClipping(final int n, final float n2, final float n3, final int n4, final int n5) {
        if (this.clippingComposite == null || this.clippingComposite.getHeight() != n3 - n2) {
            if (this.clippingComposite != null) {
                this.clippingComposite.clearDrawables();
                this.destroyDrawable(this.clippingComposite);
                this.clippingComposite = null;
            }
            this.clippingComposite = this.getComposite(n4, (int)(n3 - n2));
        }
        this.clippingComposite.setPosition(n, (int)n2);
        this.clippingComposite.clearDrawables();
        this.addDrawable(this.clippingComposite, 60, n5);
    }
    
    public void setMenuClippingMask(final Bitmap mask, final int n, final int n2) {
        if (this.clippingComposite != null) {
            this.clippingComposite.setMask(mask);
            if (mask != null) {
                mask.setPosition(n, n2);
            }
        }
    }
    
    public void logResourceStatistic() {
        AbstractWidget.logChannel.log(10000000, "HWGManager#logResourceStatistic static drawables constructed (without Bitmaps from LRUCache): %1", this.staticDrawablesConstructed);
        AbstractWidget.logChannel.log(10000000, "HWGManager#logResourceStatistic static drawables destroyed (without Bitmaps from LRUCache): %1", this.staticDrawablesFreed);
        AbstractWidget.logChannel.log(10000000, "HWGManager#logResourceStatistic dynamic bitmaps that must be destroyed (without Bitmaps from LRUCache): %1", this.bitmapsConstructed - this.staticBitmapsConstructed - (this.bitmapsFreed - this.staticBitmapsFreed));
        AbstractWidget.logChannel.log(10000000, "HWGManager#logResourceStatistic dynamic textelements that must be destroyed: %1", this.textElementsConstructed - this.textElementsFreed);
        AbstractWidget.logChannel.log(10000000, "HWGManager#logResourceStatistic dynamic composites that must be destroyed: %1", this.compositesConstructed - this.staticCompositesConstructed - (this.compositesFreed - this.staticCompositesFreed));
    }
    
    public Bitmap getUncachedBitmap(final int n, final int n2) {
        ++this.drawablesConstructed;
        ++this.bitmapsConstructed;
        return (Bitmap)HWGManager.hmiService.getUncachedImage(n, this.terminalID, n2);
    }
    
    public void addDrawable(final Drawable drawable, final int n) {
        this.addDrawable(drawable, n, 0);
    }
    
    public void addDrawableMenuLine(final Drawable drawable) {
        if (!this.clippingComposite.addDrawable(drawable, 0)) {
            AbstractWidget.logChannel.log(10000000, "HWGManager#addDrawableMenuline drawable was already added to clippingComposite");
        }
    }
    
    public void addDrawable(Drawable drawable, int n, int n2) {
        try {
            Composite composite = this.containerComposites[n2];
            if (!composite.addDrawable(drawable, n)) {
                AbstractWidget.logChannel.log(10000000, "HWGManager#addDrawable drawable was already added to containerComposite with ID %1", (long)n2);
            }
        }
        catch (NullPointerException nullPointerException) {
            AbstractWidget.logChannel.log(10000, "HWGManager#addDrawable no containerComposite with ID %1", (long)n2);
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            AbstractWidget.logChannel.log(10000, "HWGManager#addDrawable compositeID: %1 out of range: %2", (long)n2, (long)this.containerComposites.length);
        }
    }
    
    public void destroyDrawable(final Drawable drawable) {
        Object o = null;
        ++this.drawablesFreed;
        if (drawable instanceof Bitmap) {
            if (HWGManager.useTextureCache) {
                final Bitmap bitmap = (Bitmap)drawable;
                final StringBuffer sb = new StringBuffer(bitmap.getFormat());
                sb.append(" : ").append(bitmap.getWidth()).append(" : ").append(bitmap.getHeight());
                ArrayList list = (ArrayList)this.textureCache.get(sb);
                if (list != null) {
                    drawable.setPosition(0, 0);
                    list.add(drawable);
                    return;
                }
            }
            ++this.bitmapsFreed;
            o = "Bitmap";
            if (HWGManager.collectBinStats) {
                Bin.releaseBitmap((Bitmap)drawable);
            }
        }
        if (drawable instanceof TextElement) {
            if (HWGManager.useTextElementCache) {
                this.textElementCache.add(drawable);
                drawable.setPosition(0, 0);
                return;
            }
            ++this.textElementsFreed;
            o = "TextElement";
        }
        if (drawable instanceof Composite) {
            if (HWGManager.useCompositeCache) {
                final StringBuffer sb2 = new StringBuffer(((Composite)drawable).getWidth());
                sb2.append(" : ").append(((Composite)drawable).getHeight());
                final ArrayList list2 = (ArrayList)this.compositeCache.get(sb2);
                if (list2 != null) {
                    drawable.setPosition(0, 0);
                    list2.add(drawable);
                    return;
                }
            }
            ++this.compositesFreed;
            o = "Composite";
        }
        HWGManager.logHybridCalls.log(10000000, "HWGManager#destroyDrawable %1 before destroyDrawable call", o);
        try {
            this.graphicsHWG.destroyDrawable(drawable);
        }
        catch (final RuntimeException ex) {
            Framework.getErrorManager().handleError(ex, "HWGManager#destroyDrawable error destroying drawable", 0, 0, 0);
            HWGManager.logHybridCalls.log(10000000, "HWGManager#destroyDrawable exception destroying drawable %1 ", o);
        }
        HWGManager.logHybridCalls.log(10000000, "HWGManager#destroyDrawable %1 after destroyDrawable call", o);
    }
    
    /** The theme's background behind the current screen, or none while the display context has a map or video there. */
    public void updateBackground() {
        final int section = (this.currentScreen == null) ? -1 : this.currentScreen.getBackgroundSection();
        Bitmap bitmap = null;
        if (section >= 0) {
            if (Theme.isLight()) {
                if (this.lightBackground == null) {
                    final int w = this.layout.getDistance(1);
                    final int h = this.layout.getDistance(2);
                    this.lightBackground = this.graphicsHWG.createBitmap(1, w, h);
                    final fi.hybrid.a2dg.Graphics2D g = fi.hybrid.a2dg.Graphics2D.getInstance();
                    g.bindTarget(this.lightBackground);
                    g.clear(Theme.LIGHT_BG);
                    g.releaseTarget();
                    this.lightBackground.setPosition(0, 0);
                }
                bitmap = this.lightBackground;
            } else {
                bitmap = this.getPermanentBitmap(Theme.BITMAP_BACKGROUND + section, 1);
            }
        }
        if (bitmap != this.background) {
            if (this.background != null) {
                this.releaseDrawable(this.background);
            }
            if (bitmap != null) {
                this.addDrawable(bitmap, HWGManager.COMPOSITE_DEPTH_BACKGROUND);
            }
            this.background = bitmap;
        }
    }

    public void newScreenConnected(final ScreenWidget currentScreen) {
        this.currentScreen = currentScreen;
        this.screenPainted = false;
        this.initializeMenuLinePool();
        this.setOpacity(0, 1.0f);
        this.setOpacity(1, 1.0f);
        this.background = null;
        this.updateBackground();
        if (this.unsupportedDevelopmentBuild) {
            final Bitmap bitmap = this.getBitmap(8545, 1);
            bitmap.setPosition(this.layout.getDistance(1) / 2 - bitmap.getWidth() / 2, this.layout.getDistance(2) / 2 - bitmap.getHeight() / 2);
            this.addDrawable(bitmap, 0);
        }
        if (HWGManager.collectBinStats) {
            HWGManager.logBinSizes.log(10000000, "HWGManager#newScreenConnected with id: %1 #############starting statistics", currentScreen.getID());
            ((ImageLoader)this.imageLoader).dumpBitmapCaches();
            this.dumpPermanentBitmaps();
            this.dumpTextureCache();
            Bin.logBinStatistics();
            this.graphicsHWG.allocationStats();
            HWGManager.logBinSizes.log(10000000, "HWGManager#newScreenConnected with id: %1 #############finished statistics", currentScreen.getID());
        }
    }
    
    private void dumpTextureCache() {
        final Iterator iterator = this.textureCache.values().iterator();
        HWGManager.logMemoryDump.log(10000000, "HWGManager#dumpTextureCache starting");
        ArrayList list;
        while (iterator.hasNext()) {
            list = (ArrayList)iterator.next();
            Bitmap bitmap;
            for (int i = 0; i < list.size(); ++i) {
                bitmap = (Bitmap)list.get(i);
                HWGManager.logMemoryDump.log(10000000, "HWGManager#dumpTextureCache next texture in cache, width: %1 height: %2", bitmap.getWidth(), bitmap.getHeight());
            }
        }
        HWGManager.logMemoryDump.log(10000000, "HWGManager#dumpTextureCache finished");
    }
    
    private void dumpPermanentBitmaps() {
        HWGManager.logMemoryDump.log(10000000, "HWGManager#dumpPermanentBitmaps starting");
        if (this.permanentBitmaps != null) {
            final Iterator iterator = this.permanentBitmaps.values().iterator();
            while (iterator.hasNext()) {
                final Bitmap bitmap = (Bitmap)iterator.next();
                HWGManager.logMemoryDump.log(10000000, "HWGManager#dumpPermanentBitmaps next permanent bitmap , width: %1 height: %2", bitmap.getWidth(), bitmap.getHeight());
            }
        }
        HWGManager.logMemoryDump.log(10000000, "HWGManager#dumpPermanentBitmaps finished");
    }
    
    private void clearDeep(final Composite composite) {
        final Drawable[] allDrawables = composite.getAllDrawables();
        if (allDrawables != null) {
            for (int i = 0; i < allDrawables.length; ++i) {
                if (allDrawables[i] instanceof Composite) {
                    this.clearDeep((Composite)allDrawables[i]);
                }
            }
        }
        composite.clearDrawables();
    }
    
    private void clearPermanentBitmaps() {
        if (this.permanentBitmaps != null) {
            HWGManager.logHybridCalls.log(10000000, "HWGManager#clearPermanentBitmaps before clearPermanentBitmaps call");
            final Enumeration elements = this.permanentBitmaps.elements();
            while (elements.hasMoreElements()) {
                this.destroyDrawable((Bitmap)elements.nextElement());
                ++this.staticBitmapsFreed;
                ++this.staticDrawablesFreed;
            }
            this.permanentBitmaps.clear();
            HWGManager.logHybridCalls.log(10000000, "HWGManager#clearPermanentBitmaps after clearPermanentBitmaps call");
        }
    }
    
    public int getMenuClippingY() {
        if (this.clippingComposite != null) {
            return this.clippingComposite.getPosY();
        }
        return 0;
    }
    
    public boolean releaseMenuLine(final Composite composite) {
        boolean b = false;
        composite.clearDrawables();
        if (!this.menuLinePool.contains(composite)) {
            this.menuLinePool.add(composite);
        }
        else {
            AbstractWidget.logChannel.log(10000, "HWGManager#releaseMenuLine composite: %1 already in menuLine pool - rendering errors may occur", composite);
            b = true;
            this.handlePageFlipError();
        }
        if (!this.clippingComposite.removeDrawable(composite)) {
            AbstractWidget.logChannel.log(10000000, "HWGManager#releaseMenuLine line was already removed from clipping composite");
        }
        return b;
    }
    
    private void handlePageFlipError() {
        final AnimationController animationController = (AnimationController)HMITerminalRegistry.getTerminal(this.terminalID).getIAnimationController();
        ArrayList list = null;
        if (animationController.isAnimationRunning(0)) {
            list = animationController.getRunningAnimation(0);
        }
        else if (animationController.isAnimationRunning(11)) {
            list = animationController.getRunningAnimation(11);
        }
        if (list != null) {
            for (int size = list.size(), i = 0; i < size; ++i) {
                ((Animation)list.get(i)).handlePageFlipError();
            }
        }
    }
    
    public void releaseDrawable(final Drawable drawable) {
        this.releaseDrawable(drawable, 0);
    }
    
    public void releaseDrawable(Drawable drawable, int n) {
        try {
            Composite composite = this.containerComposites[n];
            if (!composite.removeDrawable(drawable)) {
                AbstractWidget.logChannel.log(10000000, "HWGManager#releaseDrawable drawable was already added to containerComposite with ID %1", (long)n);
            }
        }
        catch (NullPointerException nullPointerException) {
            AbstractWidget.logChannel.log(10000, "HWGManager#releaseDrawable no containerComposite with ID %1", (long)n);
        }
        catch (ArrayIndexOutOfBoundsException arrayIndexOutOfBoundsException) {
            AbstractWidget.logChannel.log(10000, "HWGManager#releaseDrawable compositeID: %1 out of range: %2", (long)n, (long)this.containerComposites.length);
        }
    }
    
    public void readPixels(final int[] array) {
        this.graphicsHWG.readPixels(array);
    }
    
    public void draw() {
        if (this.statistics != null) {
            if (HWGManager.showMemoryUsage) {
                this.statistics.showStatistics(0, false);
            }
            if (HWGManager.showEventQueueStatistic) {
                this.statistics.showStatistics(1, false);
            }
        }
        this.errorInfo = "HWGManager#draw - before draw call";
        HWGManager.logHybridCalls.log(10000000, "HWGManager#draw starting at: %1", System.currentTimeMillis());
        this.graphicsHWG.draw(this.rootComposite);
        this.drawMissing = false;
        HWGManager.logHybridCalls.log(10000000, "HWGManager#draw finished at: %1", System.currentTimeMillis());
        this.errorInfo = "HWGManager#draw - after draw call";
    }
    
    public void swapBuffers() {
        if (this.screenPainted) {
            this.doSwapBuffers();
        }
        else {
            if (this.isContextSwitchNeeded()) {
                HWGManager.hmiService.getDisplayManager().lockDisplay(this.terminalID);
                this.handleContextSwitch();
                this.doSwapBuffers();
                HWGManager.hmiService.getDisplayManager().unlockDisplay(this.terminalID);
            }
            else {
                this.doSwapBuffers();
            }
            this.screenPainted = true;
        }
    }
    
    private boolean isContextSwitchNeeded() {
        if (this.currentScreen != null) {
            final int currentContextID = HWGManager.hmiService.getDisplayManager().getCurrentContextID(this.terminalID);
            int modelContextID = 0;
            final DisplayControllerWidget displayController = this.currentScreen.getDisplayController();
            if (displayController != null) {
                modelContextID = displayController.getModelContextID();
            }
            return currentContextID != modelContextID;
        }
        return false;
    }
    
    private void doSwapBuffers() {
        this.errorInfo = "HWGManager#swapBuffers - before swapBuffers call";
        HWGManager.logHybridCalls.log(10000000, "HWGManager#swapBuffers starting at: %1", System.currentTimeMillis());
        try {
            this.platform.swapBuffers(this.surface);
        }
        catch (final RuntimeException ex) {
            if (ex.getMessage().trim().equalsIgnoreCase("Platform error 2")) {
                HWGManager.logHybridCalls.log(1000, "HWGManager#doSwapBuffers received platform error 2, probably no more graphics ram --> starting reboot");
                PowerNativeConnection.getInstance().rebootSystem();
            }
            else {
                HWGManager.logHybridCalls.log(10000, "HWGManager#doSwapBuffers received runtimeexception: %1, we will continue", ex.getMessage());
            }
        }
        HWGManager.logHybridCalls.log(10000000, "HWGManager#swapBuffers finished at: %1", System.currentTimeMillis());
        this.errorInfo = "HWGManager#swapBuffers - after swapBuffers call";
    }
    
    private void handleContextSwitch() {
        if (this.currentScreen != null) {
            this.errorInfo = "HWGManager#swapBuffers - before handleContextSwitch call";
            HWGManager.logHybridCalls.log(10000000, "HWGManager#handlingContextSwitch starting at: %1", System.currentTimeMillis());
            final DisplayControllerWidget displayController = this.currentScreen.getDisplayController();
            if (displayController == null) {
                AbstractWidget.logChannel.log(10000000, "ScreenWidget#handleContextSwitch no controller, siwtch to CONTEXT_HMI");
                HWGManager.hmiService.getDisplayManager().switchContext(0, this.terminalID);
            }
            else {
                AbstractWidget.logChannel.log(10000000, "ScreenWidget#handleContextSwitch controller exists, switch to modelcontext");
                displayController.switchToModelContext();
            }
            HWGManager.logHybridCalls.log(10000000, "HWGManager#handlingContextSwitch finished at: %1", System.currentTimeMillis());
            this.errorInfo = "HWGManager#swapBuffers - after handleContextSwitch call";
        }
    }
    
    public void makeContextCurrent() {
        this.errorInfo = "HWGManager#makeContextCurrent - before makeContextCurrent call";
        HWGManager.logHybridCalls.log(10000000, this.errorInfo);
        this.platform.makeCurrent(this.context, this.surface);
        this.errorInfo = "HWGManager#makeContextCurrent - after makeContextCurrent call";
        HWGManager.logHybridCalls.log(10000000, this.errorInfo);
    }
    
    private void destroyStandardComposites() {
        if (this.rootComposite != null) {
            this.rootComposite.clearDrawables();
            this.destroyDrawable(this.rootComposite);
            this.rootComposite = null;
        }
        for (int i = 0; i < this.containerComposites.length; ++i) {
            if (this.containerComposites[i] != null) {
                this.containerComposites[i].clearDrawables();
                this.destroyDrawable(this.containerComposites[i]);
                this.containerComposites[i] = null;
            }
        }
        if (this.clippingComposite != null) {
            this.clippingComposite.clearDrawables();
            this.destroyDrawable(this.clippingComposite);
            this.clippingComposite = null;
        }
        if (this.staticComposites != null) {
            for (int j = 0; j < this.staticComposites.length; ++j) {
                if (this.staticComposites[j] != null) {
                    this.staticComposites[j].clearDrawables();
                    this.destroyDrawable(this.staticComposites[j]);
                    this.staticComposites[j] = null;
                    ++this.staticCompositesFreed;
                    ++this.staticDrawablesFreed;
                }
            }
        }
        if (this.staticMenuLines != null) {
            for (int k = 0; k < this.staticMenuLines.length; ++k) {
                if (this.staticMenuLines[k] != null) {
                    this.staticMenuLines[k].clearDrawables();
                    this.destroyDrawable(this.staticMenuLines[k]);
                    this.staticMenuLines[k] = null;
                    ++this.staticCompositesFreed;
                    ++this.staticDrawablesFreed;
                }
            }
        }
    }
    
    private void initializeMenuLinePool() {
        if (this.menuLinePool == null) {
            this.menuLinePool = new ArrayList(9);
        }
        this.menuLinePool.clear();
        for (int i = 0; i < 9; ++i) {
            this.menuLinePool.add(this.staticMenuLines[i]);
            this.staticMenuLines[i].setMask(null);
        }
    }
    
    public void clearAllMenuLines() {
        if (this.staticMenuLines != null) {
            for (int i = 0; i < this.staticMenuLines.length; ++i) {
                this.staticMenuLines[i].clearDrawables();
            }
        }
    }
    
    public void clearStandardContainerComposites() {
        try {
            this.containerComposites[0].clearDrawables();
            this.containerComposites[1].clearDrawables();
        }
        catch (final NullPointerException ex) {
            AbstractWidget.logChannel.log(10000, "HWGManager#clearStandardContainerComposites no containerComposite with ID %1 or %2", 0L, 1L);
        }
        catch (final ArrayIndexOutOfBoundsException ex2) {
            AbstractWidget.logChannel.log(10000, "HWGManager#clearStandardContainerComposites compositeID: %1 or %2 out of range: %3", 0L, 1L, this.containerComposites.length);
        }
        if (this.clippingComposite != null) {
            this.clippingComposite.clearDrawables();
        }
    }
    
    public void setPosition(final int n, final int n2) {
        if (this.rootComposite != null) {
            this.rootComposite.setPosition(n, n2);
        }
    }
    
    public Layout getLayout() {
        return this.layout;
    }
    
    public void setOpacity(final int n, final float opacity) {
        try {
            this.containerComposites[n].setOpacity(opacity);
        }
        catch (final NullPointerException ex) {
            AbstractWidget.logChannel.log(10000, "HWGManager#setOpacity no containerComposite with ID %1", n);
        }
        catch (final ArrayIndexOutOfBoundsException ex2) {
            AbstractWidget.logChannel.log(10000, "HWGManager#setOpacity compositeID: %1 out of range: %2", n, this.containerComposites.length);
        }
    }
    
    protected void setGroupOpacityEnabled(final int n, final boolean b) {
        try {
            if (b) {
                HWGManager.logHybridCalls.log(10000000, "HWGManager#before enabling group opacity for composite %1 ", n);
                this.containerComposites[n].setGroupOpacityModeEnabled(b);
                HWGManager.logHybridCalls.log(10000000, "HWGManager#after enabling group opacity for composite %1 ", n);
            }
            else {
                HWGManager.logHybridCalls.log(10000000, "HWGManager#before disabling group opacity for composite %1 ", n);
                this.containerComposites[n].setGroupOpacityModeEnabled(b);
                HWGManager.logHybridCalls.log(10000000, "HWGManager#after disabling group opacity for composite %1 ", n);
            }
        }
        catch (final NullPointerException ex) {
            AbstractWidget.logChannel.log(10000, "HWGManager#setGroupOpacityEnabled no containerComposite with ID %1", n);
        }
        catch (final ArrayIndexOutOfBoundsException ex2) {
            AbstractWidget.logChannel.log(10000, "HWGManager#setGroupOpacityEnabled compositeID: %1 out of range: %2", n, this.containerComposites.length);
        }
    }
    
    public int registerContainerComposite(final int n, final Composite composite, final int n2) {
        int n3 = this.getFreeCompositeID();
        if (n3 < 0) {
            final Composite[] containerComposites = new Composite[this.containerComposites.length << 1];
            System.arraycopy(this.containerComposites, 0, (Object)containerComposites, 0, this.containerComposites.length);
            n3 = this.containerComposites.length;
            this.containerComposites = containerComposites;
        }
        if (this.containerComposites[n3] == null) {
            this.containerComposites[n3] = composite;
            Composite rootComposite;
            if (n == -1) {
                rootComposite = this.rootComposite;
            }
            else {
                rootComposite = this.containerComposites[n];
            }
            if (!rootComposite.addDrawable(composite, n2)) {
                AbstractWidget.logChannel.log(100000, "HWGManager#registerContainerComposite composite already in rootComposite - problem with management mechanism - compositeID: %1", n3);
            }
        }
        else {
            AbstractWidget.logChannel.log(100000, "HWGManager#registerContainerComposite already registered composite under ID: %1, error in dynamic composite management", n3);
        }
        return n3;
    }
    
    private int getFreeCompositeID() {
        int n = -1;
        for (int i = 2; i < this.containerComposites.length; ++i) {
            if (this.containerComposites[i] == null) {
                n = i;
                break;
            }
        }
        return n;
    }
    
    public void deRegisterContainerComposite(final int n, final int n2) {
        try {
            if (n2 != 0 && n2 != 1) {
                if (this.containerComposites[n2] != null) {
                    Composite rootComposite;
                    if (n == -1) {
                        rootComposite = this.rootComposite;
                    }
                    else {
                        rootComposite = this.containerComposites[n];
                    }
                    if (rootComposite != null && !rootComposite.removeDrawable(this.containerComposites[n2])) {
                        AbstractWidget.logChannel.log(100000, "HWGManager#deRegisterContainerComposite composite not in rootComposite - problem with management mechanism - compositeID: %1", n2);
                    }
                    this.containerComposites[n2] = null;
                }
                else {
                    AbstractWidget.logChannel.log(100000, "HWGManager#deRegisterContainerComposite no composite registered with ID: %1", n2);
                }
            }
            else {
                AbstractWidget.logChannel.log(100000, "HWGManager#deRegisterContainerComposite not allwoed to deregister composite with ID: %1", n2);
            }
        }
        catch (final ArrayIndexOutOfBoundsException ex) {
            AbstractWidget.logChannel.log(10000, "HWGManager#deRegisterContainerComposite compositeID: %1 out of range: %2", n2, this.containerComposites.length);
        }
    }
    
    String getErrorInfo() {
        return this.errorInfo;
    }
    
    public Bitmap getSDSMask() {
        if (this.sdsMask == null) {
            this.sdsMask = this.layout.getSDSMask(this);
        }
        return this.sdsMask;
    }
    
    public boolean isDrawMissing() {
        return this.drawMissing;
    }
    
    public void setDrawMissing(final boolean drawMissing) {
        this.drawMissing = drawMissing;
    }
    
    public void setStatistics(final Statistics statistics) {
        this.statistics = statistics;
    }
    
    public int getAllocatedVidMem() {
        return this.graphicsHWG.getAllocatedVidMem() / 1024;
    }
    
    static {
        HWGManager.hmiService = null;
        useTextureCache = (System.getProperty("useTextureCache") != null);
        useCompositeCache = (System.getProperty("useCompositeCache") != null);
        useTextElementCache = (System.getProperty("useTextElementCache") != null);
        collectBinStats = (System.getProperty("collectBinStats") != null);
        showMemoryUsage = (System.getProperty("showMemoryUsage") != null);
        showEventQueueStatistic = (System.getProperty("showEventQueueStatistic") != null);
        HWGManager.hwgManagers = new HWGManager[4];
    }
}
