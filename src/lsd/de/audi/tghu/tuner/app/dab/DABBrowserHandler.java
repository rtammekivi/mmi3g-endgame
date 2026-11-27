/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.dab;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.browser.BrowserHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.TunerActivator;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.ifc.IDABBrowserHandler;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.browser.DSIBrowser;

public class DABBrowserHandler
implements IDABBrowserHandler {
    public static final int TYPE_SLS = 1;
    public static final int TYPE_BWS = 2;
    private BrowserHandler browser;
    private DSIBrowser dsiBrowser;
    private static DABBrowserHandler instance;
    private static final String slsCfg = "/etc/browser/dabsls.cfg";
    private static final String bwsCfg = "/etc/browser/dabbws.cfg";
    private String activeCfg;
    private LogChannel logBrowser;
    private LogChannel logBrowserDSI;
    private boolean visible;
    private String bufferedURL;

    private DABBrowserHandler() {
        this.activeCfg = "/etc/browser/dabsls.cfg";
        this.visible = false;
        this.bufferedURL = null;
        this.logBrowser = Utilities.getLogChannel("App.Tuner.DAB.Browser");
        this.logBrowserDSI = Utilities.getLogChannel("App.Tuner.DAB.Browser.DSI");
    }

    public static synchronized DABBrowserHandler getInstance() {
        if (instance == null) {
            instance = new DABBrowserHandler();
        }
        return instance;
    }

    public void setActiveContext(int n) {
        switch (n) {
            case 1: {
                this.activeCfg = slsCfg;
                break;
            }
            default: {
                this.activeCfg = bwsCfg;
            }
        }
    }

    public void setDeviceService(DSIBase dSIBase) {
        this.dsiBrowser = (DSIBrowser)dSIBase;
        if (dSIBase != null && this.browser == null) {
            this.browser = new BrowserHandler(this.dsiBrowser, AbstractTuner.getModelPool().tunFuncDABInfoBWSBrowser, "dab.cfg", this.logBrowser, this.logBrowserDSI, AbstractTuner.getModelPool().tunFuncDABInfoContentChoice, 2);
            this.browser.setRangeModels(AbstractTuner.getModelPool().tunFuncDABInfoBrowserZoomRange);
            this.browser.setLabels(AbstractTuner.getModelPool().tunFuncDABInfoBrowserTitleLabel, AbstractTuner.getModelPool().tunFuncDABInfoBrowserStatusLabel);
            this.browser.setModels(AbstractTuner.getModelPool().tunFuncDABInfoBrowserHomeChoice, AbstractTuner.getModelPool().tunFuncDABInfoBrowserNextChoice, AbstractTuner.getModelPool().tunFuncDABInfoBrowserPrevChoice, AbstractTuner.getModelPool().tunFuncDABInfoBrowserMenuChoice, AbstractTuner.getModelPool().tunFuncDABInfoBrowserSidebarChoice, AbstractTuner.getModelPool().tunFuncDABInfoBrowserCancelButton, AbstractTuner.getModelPool().tunFuncDABInfoBrowserReloadButton, AbstractTuner.getModelPool().tunFuncDABInfoBrowserBookmarkButton, AbstractTuner.getModelPool().tunFuncDABInfoBrowserInternetButton);
            TunerActivator.registerDSIListener(5);
            this.browser.setNotifications();
        }
    }

    public int browserEntered() {
        this.visible = true;
        if (this.bufferedURL != null) {
            this.browser.startBrowser(this.bufferedURL, this.activeCfg);
        }
        return 0;
    }

    public int browserLeft() {
        this.visible = false;
        this.browser.stopBrowser();
        return 0;
    }

    public int reloadURL() {
        if (this.browser == null) {
            return -1;
        }
        if (!this.visible) {
            this.logBrowserDSI.log(10000000, 65921);
            return -1;
        }
        try {
            this.logBrowserDSI.log(10000000, 65922);
            this.dsiBrowser.reloadUrl();
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logBrowserDSI.log(10000, 65923);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logBrowserDSI.log(10000, 65923);
        }
        return 0;
    }

    public int loadURL(String string) {
        this.logBrowserDSI.log(10000000, 65924, (Object)string);
        if (this.browser == null) {
            return -1;
        }
        if (this.visible) {
            this.browser.startBrowser(string, this.activeCfg);
        } else {
            this.bufferedURL = string;
        }
        return 0;
    }

    public void deleteHistory() {
        this.logBrowserDSI.log(10000000, 65925);
        if (this.browser != null) {
            this.browser.deleteHistory();
        }
    }

    public DSIListener getDSIListener() {
        return this.browser;
    }

    public boolean isVisible() {
        return this.visible;
    }
}

