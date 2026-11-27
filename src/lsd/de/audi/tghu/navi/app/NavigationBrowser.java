/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.browser.BrowserHandler;
import de.audi.tghu.navi.app.NaviModelBank;
import de.audi.tghu.navi.app.Navigation;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.browser.DSIBrowserListener;

public class NavigationBrowser {
    public static final String BROWSER_CONFIG_FILE = "/etc/browser/travelguide.cfg";
    public static final String URL_PREFIX = "file://";
    public static final String EXTURL_PREFIX = "http://";
    private static NavigationBrowser instance;
    private BrowserHandler browserHandler;
    private NaviModelBank modelBank;
    private boolean visible = false;
    private String bufferedURL = null;

    private NavigationBrowser() {
        this.modelBank = Navigation.getModelBank();
    }

    public static NavigationBrowser getInstance() {
        if (instance == null) {
            instance = new NavigationBrowser();
        }
        return instance;
    }

    public DSIBrowserListener setDSIBrowser(DSIBrowser dSIBrowser) {
        if (dSIBrowser != null) {
            LogChannel logChannel = Framework.getLogChannel("App.Navi.Browser");
            LogChannel logChannel2 = Framework.getLogChannel("App.Navi.Browser.DSI");
            this.browserHandler = new BrowserHandler(dSIBrowser, this.modelBank.navDestPOIDetailsBrowser, BROWSER_CONFIG_FILE, logChannel, logChannel2, this.modelBank.navDestPOIDetailsBrowserChoice, 3);
            this.browserHandler.setRangeModels(this.modelBank.navDestPOIDetailsBrowserZoomRange);
            this.browserHandler.setLabels(this.modelBank.navDestPOIDetailsBrowserTitleLabel, this.modelBank.navDestPOIDetailsBrowserStatusLabel);
            this.browserHandler.setModels(this.modelBank.navDestPOIDetailsBrowserHomeChoice, this.modelBank.navDestPOIDetailsBrowserNextChoice, this.modelBank.navDestPOIDetailsBrowserPrevChoice, this.modelBank.navDestPOIDetailsBrowserMenuChoice, this.modelBank.navDestPOIDetailsBrowserSidebarChoice, this.modelBank.navDestPOIDetailsBrowserCancelButton, this.modelBank.navDestPOIDetailsBrowserReloadButton, this.modelBank.navDestPOIDetailsBrowserBookmarkButton, this.modelBank.navDestPOIDetailsBrowserInternetButton);
            this.browserHandler.setNotifications();
        } else {
            this.browserHandler = null;
        }
        return this.browserHandler;
    }

    public void browserVisible(boolean bl) {
        Navigation.getLogChannel().log(10000000, 262235, bl);
        if (bl) {
            if (this.bufferedURL != null) {
                Navigation.getLogChannel().log(10000000, 262236, (Object)this.bufferedURL, (Object)BROWSER_CONFIG_FILE);
                this.browserHandler.startBrowser(this.bufferedURL, BROWSER_CONFIG_FILE);
            }
        } else {
            Navigation.getLogChannel().log(10000000, 262237);
            this.browserHandler.stopBrowser();
        }
        this.visible = bl;
    }

    public boolean loadURL(String string) {
        Navigation.getLogChannel().log(10000000, 262238, (Object)string);
        if (string != null && !string.startsWith(URL_PREFIX) && !string.startsWith(EXTURL_PREFIX)) {
            string = URL_PREFIX + string;
        }
        this.bufferedURL = string;
        if (this.browserHandler == null) {
            Navigation.getLogChannel().log(10000, 262239);
            return false;
        }
        if (this.visible) {
            this.browserHandler.startBrowser(string, BROWSER_CONFIG_FILE);
        }
        return true;
    }

    public String printBrowserStatus() {
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append("BrowserHandler: ").append(this.browserHandler).append("\n");
        stringBuffer.append("visible: ").append(this.visible).append("\n");
        stringBuffer.append("buffered URL: ").append(this.bufferedURL).append("\n");
        stringBuffer.append("config file: /etc/browser/travelguide.cfg\n");
        return stringBuffer.toString();
    }
}

