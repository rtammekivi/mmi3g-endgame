/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.hmi.IRootWindow;
import de.audi.atip.hmi.view.IAnimationController;
import de.audi.atip.hmi.view.IGUIManager;
import de.audi.atip.hmi.view.IImageLoader;
import de.audi.tghu.hmi.view.AbstractCellFactory;
import de.audi.tghu.hmi.view.AnimationController;
import de.audi.tghu.hmi.view.Bin;
import de.audi.tghu.hmi.view.FontLoader;
import de.audi.tghu.hmi.view.HWGManager;
import de.audi.tghu.hmi.view.ImageLoader;
import de.audi.tghu.hmi.view.Layout;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.SharedRessourcenStorageManager;
import de.audi.tghu.hmi.view.Statistics;
import de.audi.tghu.hmi.view.StringUtility;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import fi.hybrid.hwg.Graphics;
import java.util.ArrayList;

public abstract class HMITerminalImpl
implements HMITerminal {
    protected static boolean collectBinStats = System.getProperty("collectBinStats") != null;
    protected int terminalID;
    protected AbstractCellFactory cellFactory;
    protected Layout layout;
    protected HWGManager hwgManager;
    protected Statistics statistics;
    protected RedrawContext redrawContext;
    protected AnimationController animationController;
    protected IRootWindow rootWindow;
    protected FontLoader fontLoader;
    protected IImageLoader imageLoader;
    protected StringUtility stringUtility;
    protected SharedRessourcenStorageManager sharedRessourcenStorageManager;
    protected WidgetPersistenceManager widgetPersistence;
    protected int imageCacheSizeStandard;
    protected int imageCacheSizePOI;
    protected int imageCacheSizeRessourceIcons;
    protected boolean started = false;

    public int getTerminalID() {
        return this.terminalID;
    }

    public AbstractCellFactory getCellFactory() {
        return this.cellFactory;
    }

    public void setCellFactory(AbstractCellFactory abstractCellFactory) {
        this.cellFactory = abstractCellFactory;
    }

    public IGUIManager getGUIManager() {
        return this.hwgManager;
    }

    public HWGManager getHWGManager() {
        return this.hwgManager;
    }

    public void setHWGManager(HWGManager hWGManager) {
        this.hwgManager = hWGManager;
    }

    public Layout getLayout() {
        return this.layout;
    }

    public void setLayout(Layout layout) {
        this.layout = layout;
    }

    public void start() {
        this.cellFactory = this.generateCellFactory();
        this.layout = this.generateLayout();
        this.imageLoader = new ImageLoader(this.imageCacheSizeStandard, this.imageCacheSizePOI, this.imageCacheSizeRessourceIcons, this);
        this.hwgManager = HWGManager.getInstance(this.terminalID);
        this.hwgManager.initializeHWGManager(this.layout, this.imageLoader);
        this.statistics = new Statistics(this.hwgManager, this);
        this.hwgManager.setStatistics(this.statistics);
        this.initializeBins();
        this.redrawContext = new RedrawContext();
        this.animationController = this.generateAnimationController();
        this.animationController.setTerminal(this);
        this.animationController.start();
        this.fontLoader = new FontLoader(this);
        this.stringUtility = new StringUtility(this);
        this.sharedRessourcenStorageManager = new SharedRessourcenStorageManager(this);
        this.widgetPersistence = new WidgetPersistenceManager();
        this.started = true;
    }

    public void stop() {
        this.started = false;
        this.hwgManager.removeStaticElements();
        this.statistics.destroyStatisticElements();
        this.cellFactory.resetFactory();
        this.animationController.stop();
        this.imageLoader.clearImageCache();
        this.sharedRessourcenStorageManager.destroyRessources();
        this.stringUtility.clear();
        this.hwgManager.logResourceStatistic();
    }

    public boolean isStarted() {
        return this.started;
    }

    protected abstract Layout generateLayout();

    protected abstract AbstractCellFactory generateCellFactory();

    protected abstract AnimationController generateAnimationController();

    public RedrawContext getRedrawContext() {
        return this.redrawContext;
    }

    public void setRedrawContext(RedrawContext redrawContext) {
        this.redrawContext = redrawContext;
    }

    public AnimationController getAnimationController() {
        return this.animationController;
    }

    public IAnimationController getIAnimationController() {
        return this.animationController;
    }

    public void setAnimationController(AnimationController animationController) {
        this.animationController = animationController;
    }

    public void setRootWindow(IRootWindow iRootWindow) {
        this.rootWindow = iRootWindow;
    }

    public IRootWindow getRootWindow() {
        return this.rootWindow;
    }

    public void setFontLoader(FontLoader fontLoader) {
        this.fontLoader = fontLoader;
    }

    public FontLoader getFontLoader() {
        return this.fontLoader;
    }

    public void setImageLoader(ImageLoader imageLoader) {
        this.imageLoader = imageLoader;
    }

    public IImageLoader getImageLoader() {
        return this.imageLoader;
    }

    public void setWidgetPersistenceManager(WidgetPersistenceManager widgetPersistenceManager) {
        this.widgetPersistence = widgetPersistenceManager;
    }

    public WidgetPersistenceManager getWidgetPersistenceManager() {
        return this.widgetPersistence;
    }

    public SharedRessourcenStorageManager getSharedRessourcenStorageManager() {
        return this.sharedRessourcenStorageManager;
    }

    public StringUtility getStringUtility() {
        return this.stringUtility;
    }

    public void initializeBins() {
        String string = this.getBinSizes();
        if (string != null) {
            Graphics graphics = this.hwgManager.getGraphicsHWG();
            String string2;
            int n = string.indexOf(44);
            int n7;
            int n5;
            int n3;
            int n2;
            int n8;
            int n10;
            int n9;
            int n6;
            int n4;
            Bin bin;
            ArrayList arrayList = new ArrayList();
            try {
                while (n != -1) {
                    string2 = string.substring(0, n);
                    n10 = string2.indexOf(45);
                    n9 = Integer.parseInt(string2.substring(0, n10));
                    string2 = string2.substring(n10 + 1);
                    n8 = string2.indexOf(58);
                    n7 = Integer.parseInt(string2.substring(0, n8));
                    n6 = string2.indexOf(45);
                    n5 = Integer.parseInt(string2.substring(n8 + 1, n6));
                    n4 = string2.indexOf(45, n6 + 1);
                    n3 = Integer.parseInt(string2.substring(n6 + 1, n4));
                    n2 = Integer.parseInt(string2.substring(n4 + 1));
                    graphics.initBitmapPool(n9, n7, n5, n3, n2);
                    if (collectBinStats) {
                        bin = new Bin(n9, n7, n5, n3, n2);
                        arrayList.add(bin);
                    }
                    string = string.substring(n + 1);
                    n = string.indexOf(44);
                }
                if (string != null && string != "") {
                    string2 = string;
                    n10 = string2.indexOf(45);
                    n9 = Integer.parseInt(string2.substring(0, n10));
                    string2 = string2.substring(n10 + 1);
                    n8 = string2.indexOf(58);
                    n7 = Integer.parseInt(string2.substring(0, n8));
                    n6 = string2.indexOf(45);
                    n5 = Integer.parseInt(string2.substring(n8 + 1, n6));
                    n4 = string2.indexOf(45, n6 + 1);
                    n3 = Integer.parseInt(string2.substring(n6 + 1, n4));
                    n2 = Integer.parseInt(string2.substring(n4 + 1));
                    graphics.initBitmapPool(n9, n7, n5, n3, n2);
                    if (collectBinStats) {
                        bin = new Bin(n9, n7, n5, n3, n2);
                        arrayList.add(bin);
                    }
                }
                if (collectBinStats) {
                    Bin[] binArray = new Bin[arrayList.size()];
                    binArray = (Bin[])arrayList.toArray(binArray);
                    Bin.initObjectPools(binArray);
                }
            }
            catch (Exception exception) {
                Framework.getLogChannel("Ext.BinSizes").log(10000, "HMITerminalImpl#initializeBins error initializing bins - check bin-statistics");
                exception.printStackTrace();
                return;
            }
        }
    }

    protected String getBinSizes() {
        return null;
    }

    public Statistics getStatistics() {
        return this.statistics;
    }
}

