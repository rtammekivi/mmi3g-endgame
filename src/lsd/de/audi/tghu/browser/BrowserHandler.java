/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.browser;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIService;
import de.audi.atip.hmi.model.BrowserListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ButtonModel;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.hmi.modelaccess.BrowserModelApp;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.RangeModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.browser.DSIBrowserListener;
import org.dsi.ifc.browser.Medium;

public class BrowserHandler
implements BrowserListener,
DSIBrowserListener,
ButtonListener,
ChoiceListener,
RangeListener {
    private static final boolean SIMULATION = false;
    public static final int BROWSERTYPE_NONE = 0;
    public static final int BROWSERTYPE_MANUAL = 1;
    public static final int BROWSERTYPE_DAB = 2;
    public static final int BROWSERTYPE_NAV = 3;
    public static final int BROWSERTYPE_MAX = 3;
    private static DSIBrowser[] dsiBrowser = new DSIBrowser[4];
    private BrowserModelApp browser;
    private String config;
    private LogChannel logChannel;
    private LogChannel logChannelDSI;
    private ChoiceModelApp displayContextSwitchChoice;
    private short[] attributes = new short[]{3, 1, 2, 4, 5, 6};
    private boolean browserEntered;
    private int browserHandle;
    private ChoiceModelApp choiceHome;
    private ChoiceModelApp choiceNext;
    private ChoiceModelApp choicePrev;
    private ChoiceModelApp choiceMenu;
    private RangeModelApp zoomer;
    private LabelModelApp zoomLabel;
    private ChoiceModelApp choiceSidebar;
    private ChoiceModelApp carManualEntryChoice;
    private ButtonModelApp buttonCancel;
    private ButtonModelApp buttonReload;
    private ButtonModelApp buttonBookmark;
    private ButtonModelApp buttonInternet;
    private LabelModelApp labelTitle;
    private LabelModelApp labelStatus;
    private HMIService hmiService;
    private String bufferedURL;
    private ChoiceModelApp browserState;
    private int browserType;
    private ChoiceModelApp skAvailableChoice;
    private boolean haveToStartCustomerUpdate;
    private static final int AVAILABILITY_AVAILABLE = 1;
    private static final int AVAILABILITY_NOT_AVAILABLE = 2;
    private static final int AVAILABILITY_TEMP_NOT_AVAILABLE = 3;
    boolean contentOnHDD = false;
    private SwDlObserver swDlObserver;

    public BrowserHandler(DSIBrowser dSIBrowser, BrowserModelApp browserModelApp, String string, LogChannel logChannel, LogChannel logChannel2, ChoiceModelApp choiceModelApp, int n) {
        BrowserHandler.dsiBrowser[n] = dSIBrowser;
        this.browser = browserModelApp;
        this.config = string;
        this.logChannel = logChannel;
        this.logChannelDSI = logChannel2;
        this.displayContextSwitchChoice = choiceModelApp;
        this.browserType = n;
        this.hmiService = Framework.getHMIService();
        this.browserState = Framework.getSysApp().getModelBank().browserStateChoice;
        this.browser.setBrowserListener(this);
        choiceModelApp.setValue(0);
    }

    public void setNotifications() {
        try {
            dsiBrowser[this.browserType].setNotification(this.attributes, (DSIListener)this);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000000, 2031902);
            dSINonFatalException.printStackTrace();
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000000, 0x1F011F);
            dSIFatalException.printStackTrace();
        }
    }

    public void setBrowserDSI(DSIBrowser dSIBrowser) {
        BrowserHandler.dsiBrowser[this.browserType] = dSIBrowser;
        this.setLanguageOnly(Framework.getLanguageManager().getHMILanguage());
    }

    public void setModels(ChoiceModelApp choiceModelApp, ChoiceModelApp choiceModelApp2, ChoiceModelApp choiceModelApp3, ChoiceModelApp choiceModelApp4, ChoiceModelApp choiceModelApp5, ButtonModelApp buttonModelApp, ButtonModelApp buttonModelApp2, ButtonModelApp buttonModelApp3, ButtonModelApp buttonModelApp4) {
        this.choiceHome = choiceModelApp;
        this.choiceNext = choiceModelApp2;
        this.choicePrev = choiceModelApp3;
        this.choiceMenu = choiceModelApp4;
        this.choiceSidebar = choiceModelApp5;
        if (this.choiceNext != null) {
            this.choiceNext.setValue(0);
        }
        if (this.choicePrev != null) {
            this.choicePrev.setValue(0);
        }
        if (this.choiceSidebar != null) {
            this.choiceSidebar.setChoiceListener(this);
        }
        this.buttonCancel = buttonModelApp;
        this.buttonReload = buttonModelApp2;
        this.buttonBookmark = buttonModelApp3;
        this.buttonInternet = buttonModelApp4;
        if (this.buttonCancel != null) {
            this.buttonCancel.setButtonListener(this);
        }
        if (this.buttonReload != null) {
            this.buttonReload.setButtonListener(this);
        }
        if (this.buttonBookmark != null) {
            this.buttonBookmark.setButtonListener(this);
        }
        if (this.buttonInternet != null) {
            this.buttonInternet.setButtonListener(this);
        }
    }

    public void setRangeModels(RangeModelApp rangeModelApp) {
        this.zoomer = rangeModelApp;
        if (this.zoomer != null) {
            this.zoomer.setLimits(0, 20, 1);
            this.zoomer.setValue(10);
            this.zoomer.setRangeListener(this);
            if (this.zoomLabel != null) {
                this.zoomLabel.setText("100%");
            }
        }
    }

    public void setZoomLabel(LabelModelApp labelModelApp) {
        this.zoomLabel = labelModelApp;
        if (this.zoomLabel != null) {
            labelModelApp.setText("100%");
        }
    }

    public void setLabels(LabelModelApp labelModelApp, LabelModelApp labelModelApp2) {
        this.labelTitle = labelModelApp;
        this.labelStatus = labelModelApp2;
    }

    public void setSKAvailableChoice(ChoiceModelApp choiceModelApp) {
        this.skAvailableChoice = choiceModelApp;
        this.setCapabilityState(this.skAvailableChoice, 3);
    }

    public void deleteHistory() {
        this.logChannel.log(1000000, 2031904);
        try {
            dsiBrowser[this.browserType].delHistory();
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031905, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031905, (Throwable)dSINonFatalException);
        }
    }

    public void setManualEntryChoice(ChoiceModelApp choiceModelApp) {
        this.carManualEntryChoice = choiceModelApp;
        this.carManualEntryChoice.setValue(1);
    }

    public void startBrowser() {
        this.logChannel.log(1000000, 2031906);
        if (this.haveToStartCustomerUpdate) {
            this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(): starting customer update ...");
            Framework.getCustomerUpdateManager().prepareJumpToCustomerUpdate();
            Framework.getCustomerUpdateManager().startCustomerUpdate(false);
        }
        if (this.carManualEntryChoice.getValue() == 2) {
            return;
        }
        if (this.browserType != 1 || (this.browserType == 1 && this.contentOnHDD)) {
            try {
                if (this.browserState.getValue() != this.browserType) {
                    this.logChannelDSI.log(1000000, 2031907);
                    this.displayContextSwitchChoice.setValue(0);
                    if (this.browserState.getValue() != 0) {
                        this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(): dsiBrowser.stopBrowser() ...");
                        dsiBrowser[this.browserState.getValue()].stopBrowser();
                    }
                    this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(): dsiBrowser.startBrowser() ...");
                    dsiBrowser[this.browserType].startBrowser(this.config);
                    this.browserState.setValue(this.browserType);
                } else {
                    this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(): no need to start Browser ...");
                }
            } catch (DSIFatalException e) {
                this.logChannel.log(10000, 2031909, (Throwable) e);
            } catch (DSINonFatalException e2) {
                this.logChannel.log(10000, 2031909, (Throwable) e2);
            }
        } else {
            this.logChannel.log(1000000, "BrowserHandler.startBrowser(): no content on HDD, nothing to do ...");
        }
        this.browserEntered = true;
    }

    public void startBrowser(String string, String string2) {
        this.logChannel.log(1000000, 2031906);
        try {
            if (this.browserState.getValue() != this.browserType) {
                this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(..): hiding browser layer");
                this.displayContextSwitchChoice.setValue(0);
                if (this.browserState.getValue() != 0) {
                    this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(..): dsiBrowser.stopBrowser() ...");
                    dsiBrowser[this.browserState.getValue()].stopBrowser();
                }
                this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(..): dsiBrowser.startBrowser() ...");
                dsiBrowser[this.browserType].startBrowser(string2);
                this.browserState.setValue(this.browserType);
            } else {
                this.logChannelDSI.log(1000000, "BrowserHandler.startBrowser(..): no need to start Browser ...");
            }
            this.bufferedURL = string;
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031909, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031909, (Throwable)dSINonFatalException);
        }
        this.browserEntered = true;
    }

    public void stopBrowser() {
        this.logChannel.log(1000000, 2031911);
        try {
            this.logChannelDSI.log(1000000, 2031912);
            dsiBrowser[this.browserType].stopBrowser();
            this.browserState.setValue(0);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031913, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031913, (Throwable)dSINonFatalException);
        }
        this.browserEntered = false;
    }

    public void browserScreenEnteredByHistory() {
        this.logChannel.log(1000000, "BrowserHandler.browserScreenEnteredByHistory() ...");
        if (this.contentOnHDD) {
            try {
                if (this.browserState.getValue() != this.browserType) {
                    this.logChannelDSI.log(1000000, "BrowserHandler.browserScreenEnteredByHistory: hiding browser layer");
                    this.displayContextSwitchChoice.setValue(0);
                    if (this.browserState.getValue() != 0) {
                        this.logChannelDSI.log(1000000, "BrowserHandler.browserScreenEnteredByHistory: dsiBrowser.stopBrowser() ...");
                        dsiBrowser[this.browserState.getValue()].stopBrowser();
                    }
                    this.logChannelDSI.log(1000000, "BrowserHandler.browserScreenEnteredByHistory: dsiBrowser.startBrowser() ...");
                    dsiBrowser[this.browserType].startBrowser(this.config);
                    this.browserState.setValue(this.browserType);
                } else {
                    this.logChannelDSI.log(1000000, "BrowserHandler.browserScreenEnteredByHistory: no need to start Browser ...");
                }
            }
            catch (DSIFatalException dSIFatalException) {
                this.logChannel.log(10000, "ERR: BrowserHandler.browserScreenEnteredByHistory: %1", (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logChannel.log(10000, "ERR: BrowserHandler.browserScreenEnteredByHistory: %1", (Throwable)dSINonFatalException);
            }
            this.browserEntered = true;
        } else {
            this.logChannel.log(1000000, "BrowserHandler.browserScreenEnteredByHistory(): no content on HDD, nothing to do ...");
        }
    }

    private void setCapabilityState(ChoiceModelApp choiceModelApp, int n) {
        switch (n) {
            case 1: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(1);
                break;
            }
            case 2: {
                choiceModelApp.setValue(0);
                choiceModelApp.setStatus(0);
                break;
            }
            case 3: {
                choiceModelApp.setValue(1);
                choiceModelApp.setStatus(0);
                break;
            }
            default:
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        if (n == ((ChoiceModel)this.choiceSidebar).getID()) {
            if (n2 == 0) {
                this.logChannel.log(1000000, 2031914);
                this.choiceMenu.setValue(0);
            } else {
                this.logChannel.log(1000000, 2031915);
                this.choiceMenu.setValue(1);
            }
        }
    }

    public void keyPressed(int n, int n2) {
    }

    public void keyReleased(int n, int n2) {
    }

    public void keyTyped(int n, int n2) {
        this.logChannel.log(10000000, 2031916, (long)n, (long)n2);
        this.keyTyped(n2);
    }

    public void decrement(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031917, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031918, (long)n, (long)n2);
        try {
            if (n == ((RangeModel)this.zoomer).getID()) {
                int n3 = this.zoomer.getValue() - n2;
                if (n3 < 0) {
                    n3 = 0;
                }
                this.logChannelDSI.log(1000000, 2031919, (long)(-1 * n2));
                dsiBrowser[this.browserType].zoom(-1 * n2);
            } else {
                this.logChannelDSI.log(1000000, 2031920, (long)n2);
                dsiBrowser[this.browserType].nextFocus(n2);
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031921, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031921, (Throwable)dSINonFatalException);
        }
    }

    public void increment(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031922, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031923, (long)n, (long)n2);
        try {
            if (n == ((RangeModel)this.zoomer).getID()) {
                int n3 = this.zoomer.getValue() + n2;
                if (n3 > 20) {
                    n3 = 20;
                }
                this.logChannelDSI.log(1000000, 2031919, (long)n2);
                dsiBrowser[this.browserType].zoom(n2);
            } else {
                this.logChannelDSI.log(1000000, 2031924, (long)n2);
                dsiBrowser[this.browserType].previousFocus(n2);
            }
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031925, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031925, (Throwable)dSINonFatalException);
        }
    }

    public void moveNW(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031926, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031927, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031928, (long)n2);
            dsiBrowser[this.browserType].scroll(4, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031929, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031929, (Throwable)dSINonFatalException);
        }
    }

    public void moveN(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031930, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031931, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031932, (long)n2);
            dsiBrowser[this.browserType].scroll(2, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031933, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031933, (Throwable)dSINonFatalException);
        }
    }

    public void moveNE(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031934, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031935, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031936, (long)n2);
            dsiBrowser[this.browserType].scroll(6, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031937, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031937, (Throwable)dSINonFatalException);
        }
    }

    public void moveE(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031938, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031939, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031940, (long)n2);
            dsiBrowser[this.browserType].scroll(1, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031941, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031941, (Throwable)dSINonFatalException);
        }
    }

    public void moveSE(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031942, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031943, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031944, (long)n2);
            dsiBrowser[this.browserType].scroll(7, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031945, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031945, (Throwable)dSINonFatalException);
        }
    }

    public void moveS(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031946, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031947, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031948, (long)n2);
            dsiBrowser[this.browserType].scroll(3, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031949, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031949, (Throwable)dSINonFatalException);
        }
    }

    public void moveSW(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031950, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031951, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031952, (long)n2);
            dsiBrowser[this.browserType].scroll(5, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031953, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031953, (Throwable)dSINonFatalException);
        }
    }

    public void moveW(int n, int n2) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031954, (long)n, (long)n2);
            return;
        }
        this.logChannel.log(10000000, 2031955, (long)n, (long)n2);
        try {
            this.logChannelDSI.log(1000000, 2031956, (long)n2);
            dsiBrowser[this.browserType].scroll(0, n2);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031957, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031957, (Throwable)dSINonFatalException);
        }
    }

    public void moveMiddle(int n) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031958, (long)n);
            return;
        }
        this.logChannel.log(10000000, 2031959, (long)n);
        try {
            this.logChannelDSI.log(1000000, 2031960);
            dsiBrowser[this.browserType].scroll(12, 1L);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031961, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031961, (Throwable)dSINonFatalException);
        }
    }

    public void setLanguage(String string) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031962);
            return;
        }
        this.logChannel.log(10000000, 2031963, (Object)string);
        try {
            this.logChannelDSI.log(1000000, 2031964, (Object)string);
            dsiBrowser[this.browserType].setLanguage(string);
            dsiBrowser[this.browserType].gotoHomeUrl();
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031965, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031965, (Throwable)dSINonFatalException);
        }
    }

    private void setLanguageOnly(String string) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031962);
            return;
        }
        this.logChannel.log(10000000, 2031963, (Object)string);
        try {
            this.logChannelDSI.log(1000000, 2031964, (Object)string);
            dsiBrowser[this.browserType].setLanguage(string);
        }
        catch (DSIFatalException dSIFatalException) {
            this.logChannel.log(10000, 2031965, (Throwable)dSIFatalException);
        }
        catch (DSINonFatalException dSINonFatalException) {
            this.logChannel.log(10000, 2031965, (Throwable)dSINonFatalException);
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        if (dsiBrowser[this.browserType] == null) {
            this.logChannelDSI.log(10000, 2031966, (long)n);
            return;
        }
        if (this.buttonCancel != null && n == ((ButtonModel)this.buttonCancel).getID()) {
            this.logChannel.log(10000000, 2031967);
            try {
                this.logChannelDSI.log(1000000, 2031968);
                dsiBrowser[this.browserType].cancelLoading();
            }
            catch (DSIFatalException dSIFatalException) {
                this.logChannel.log(10000, 2031969, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logChannel.log(10000, 2031969, (Throwable)dSINonFatalException);
            }
        } else if (this.buttonReload != null && n == ((ButtonModel)this.buttonReload).getID()) {
            this.logChannel.log(10000000, 2031970);
            try {
                this.logChannelDSI.log(1000000, 2031971);
                dsiBrowser[this.browserType].reloadUrl();
            }
            catch (DSIFatalException dSIFatalException) {
                this.logChannel.log(10000, 2031972, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logChannel.log(10000, 2031972, (Throwable)dSINonFatalException);
            }
        } else if (n == 17) {
            this.logChannel.log(10000000, 2031973);
            try {
                this.logChannelDSI.log(1000000, 2031974);
                dsiBrowser[this.browserType].followLink();
            }
            catch (DSIFatalException dSIFatalException) {
                this.logChannel.log(10000, 2031975, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logChannel.log(10000, 2031975, (Throwable)dSINonFatalException);
            }
        } else if (n == 12) {
            if (this.browserType == 1) {
                this.logChannel.log(10000000, 2031976);
                try {
                    this.logChannelDSI.log(1000000, 2031977);
                    dsiBrowser[this.browserType].goForward();
                }
                catch (DSIFatalException dSIFatalException) {
                    this.logChannel.log(10000, 2031978, (Throwable)dSIFatalException);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.logChannel.log(10000, 2031978, (Throwable)dSINonFatalException);
                }
            }
        } else if (n == 10) {
            if (this.browserType == 1) {
                this.logChannel.log(10000000, 2031979);
                try {
                    this.logChannelDSI.log(1000000, 2031980);
                    dsiBrowser[this.browserType].goBack();
                }
                catch (DSIFatalException dSIFatalException) {
                    this.logChannel.log(10000, 2031981, (Throwable)dSIFatalException);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.logChannel.log(10000, 2031981, (Throwable)dSINonFatalException);
                }
            }
        } else if (n == 9) {
            this.logChannel.log(10000000, 2031982);
            if (this.browserType == 1) {
                try {
                    this.logChannelDSI.log(1000000, 2031983);
                    dsiBrowser[this.browserType].gotoHomeUrl();
                }
                catch (DSIFatalException dSIFatalException) {
                    this.logChannel.log(10000, 2031984, (Throwable)dSIFatalException);
                }
                catch (DSINonFatalException dSINonFatalException) {
                    this.logChannel.log(10000, 2031984, (Throwable)dSINonFatalException);
                }
            }
        } else if (n == 11) {
            this.logChannel.log(10000000, 2031985);
            if (this.choiceSidebar.getValue() == 0) {
                this.logChannel.log(10000000, 2031986);
                this.choiceSidebar.setValue(1);
            } else {
                this.logChannel.log(10000000, 2031987);
                this.choiceSidebar.setValue(0);
            }
        } else if (this.buttonBookmark != null && n == ((ButtonModel)this.buttonBookmark).getID()) {
            this.logChannel.log(10000000, 2031988);
            try {
                this.logChannelDSI.log(1000000, 2031989);
                dsiBrowser[this.browserType].loadUrl("index.htm");
            }
            catch (DSIFatalException dSIFatalException) {
                this.logChannel.log(10000, 2031990, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logChannel.log(10000, 2031990, (Throwable)dSINonFatalException);
            }
        }
    }

    public void updateButtonActive(int n, boolean bl, int n2) {
        this.logChannelDSI.log(1000000, 2031991, (long)n, (long)(bl ? 1 : 0));
        if (n2 != 1) {
            this.logChannelDSI.log(1000000, 2031898);
            return;
        }
        switch (n) {
            case 2: {
                break;
            }
            case 1: {
                this.choiceNext.setValue(bl ? 1 : 0);
                break;
            }
            case 0: {
                this.choicePrev.setValue(bl ? 1 : 0);
                break;
            }
            case 3: {
                break;
            }
            case 4: {
                break;
            }
            default:
        }
    }

    public void updateBrowserState(final int n, final int n2) {
        this.logChannelDSI.log(1000000, 2031992, n);
        if (n2 != 1) {
            this.logChannelDSI.log(1000000, 2031898);
            return;
        }
        switch (n) {
            case 1:
                break;
            case 0:
                break;
            case 2:
                break;
            default:
        }
    }

    public void updatePageTitle(String string, int n) {
        this.logChannelDSI.log(1000000, 2031993, (Object)string);
        if (n != 1) {
            this.logChannelDSI.log(1000000, 2031898);
            return;
        }
        if (this.labelTitle != null) {
            this.labelTitle.setText(string);
        }
    }

    public void updateActiveUrl(String string, int n) {
        this.logChannelDSI.log(1000000, 2031994, (Object)string);
    }

    public void updateZoomFactor(int n, final int n2) {
        this.logChannelDSI.log(1000000, 2031995, n);
        if (n2 != 1) {
            this.logChannelDSI.log(1000000, 2031898);
            return;
        }
        if (n < 100) {
            n = 100;
        }
        else if (n > 140) {
            n = 140;
        }
        if (this.zoomer != null) {
            this.zoomer.setValue((n - 100) / 2);
        }
        if (this.zoomLabel != null) {
            int n3;
            if (n == 120) {
                n3 = 100;
            }
            else if (n < 120) {
                n3 = (n - 100) * 5 / 2 + 50;
            }
            else {
                n3 = (n - 120) * 5 + 100;
            }
            this.zoomLabel.setText(Integer.toString(n3) + "%");
        }
    }

    public void updateConfiguration(String string) {
        this.logChannelDSI.log(1000000, 2031996, (Object)string);
    }

    public void updatePreference(final int n, final int n2, final String s) {
        this.logChannelDSI.log(1000000, 2031997, n, n2);
        this.logChannelDSI.log(1000000, 2031998, s);
        switch (n) {
            case 1:
                break;
            case 121:
                break;
            case 140:
                break;
            default:
        }
    }

    public void startBrowser(int n) {
        this.logChannelDSI.log(1000000, 2031999, (long)n);
        this.browserHandle = n;
        if (this.bufferedURL != null) {
            try {
                dsiBrowser[this.browserType].loadUrl(this.bufferedURL);
                this.bufferedURL = null;
            }
            catch (DSIFatalException dSIFatalException) {
                this.logChannel.log(10000, 2032000, (Throwable)dSIFatalException);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.logChannel.log(10000, 2032000, (Throwable)dSINonFatalException);
            }
        }
        this.logChannelDSI.log(1000000, 2032001);
        this.displayContextSwitchChoice.setValue(12);
    }

    public void asyncException(int n, String string, int n2) {
        this.logChannelDSI.log(1000000, 2032002, (Object)string, (long)n, (long)n2);
    }

    public void updateButtonState(int n, int n2) {
        this.logChannelDSI.log(1000000, 2032003, (long)n, (long)n2);
        switch (n) {
            case 2: {
                break;
            }
            case 1: {
                this.choiceNext.setValue(n2 == 0 ? 1 : 0);
                break;
            }
            case 0: {
                this.choicePrev.setValue(n2 == 0 ? 1 : 0);
                break;
            }
            case 3: {
                break;
            }
            case 4: {
                break;
            }
            default:
        }
    }

    public void updateAvailableMediaList(final Medium[] array, final int n) {
        this.logChannelDSI.log(1000000, 2032004, array);
        if (n != 1) {
            this.logChannelDSI.log(1000000, 2031898);
            return;
        }
        this.contentOnHDD = false;
        boolean b = false;
        if (array == null || array.length == 0) {
            this.logChannelDSI.log(1000000, 2032005);
            this.carManualEntryChoice.setValue(1);
        }
        else {
            try {
                for (int i = 0; i < array.length; ++i) {
                    this.logChannelDSI.log(1000000, 2032006, i);
                    this.logChannelDSI.log(1000000, "BrowserHandler.availableMediaList: media = %1", (array[i] == null) ? "NULL" : array[i].toString());
                }
                for (int j = 0; j < array.length; ++j) {
                    if (array[j] == null) {
                        this.logChannelDSI.log(1000000, 2032008, j);
                    }
                    else if (array[j].getMediumType() == 0) {
                        if (array[j].getMediumState() == 2) {
                            this.contentOnHDD = true;
                            this.logChannelDSI.log(1000000, 2032009);
                        }
                    }
                    else if ((array[j].getMediumType() == 4 || array[j].getMediumType() == 5 || array[j].getMediumType() == 2 || array[j].getMediumType() == 1 || array[j].getMediumType() == 8) && array[j].getMediumState() == 2) {
                        b = true;
                        this.logChannelDSI.log(1000000, 2032010);
                    }
                }
                if (!this.contentOnHDD && b) {
                    this.logChannelDSI.log(1000000, "BrowserHandler.availableMediaList: no content on HDD AND updateMediumAvailable");
                    if (this.browserEntered) {
                        if (this.browserEntered) {
                            Framework.getCustomerUpdateManager().prepareJumpToCustomerUpdate();
                            Framework.getCustomerUpdateManager().startCustomerUpdate(false);
                        }
                        this.carManualEntryChoice.setValue(2);
                    }
                    this.haveToStartCustomerUpdate = true;
                }
                else {
                    if (this.contentOnHDD) {
                        this.logChannelDSI.log(1000000, "BrowserHandler.availableMediaList: content on HDD");
                        this.carManualEntryChoice.setValue(0);
                    }
                    else {
                        this.logChannelDSI.log(1000000, "BrowserHandler.availableMediaList: no content on HDD AND no update medium available");
                        this.carManualEntryChoice.setValue(1);
                    }
                    this.haveToStartCustomerUpdate = false;
                }
            }
            catch (final Exception ex) {
                this.logChannelDSI.log(1000000, 2032012, ex);
                System.err.println("##### BrowserHandler(" + this.browserHandle + ").availableMediaList: exception: " + ex);
                System.err.println("##### BrowserHandler.availableMediaList: availableMediaList: " + array);
            }
        }
        if (this.skAvailableChoice != null) {
            if (this.contentOnHDD || SysApp.getInstance().getStateSwdlApp().getValue() == 1) {
                this.setCapabilityState(this.skAvailableChoice, 1);
                this.logChannelDSI.log(1000000, "BrowserHandler.availableMediaList: enabled SK Manual");
            }
            else {
                this.logChannelDSI.log(1000000, 2032014);
                this.startWaitingFowSwDl();
                this.logChannelDSI.log(1000000, "BrowserHandler.availableMediaList: started waiting for SwDl");
            }
        }
        else {
            this.logChannelDSI.log(1000000, 2032015);
        }
    }

    private void startWaitingFowSwDl() {
        if (this.swDlObserver == null) {
            this.swDlObserver = new SwDlObserver(this, this.skAvailableChoice, this.logChannel);
        }
        this.swDlObserver.start();
    }

    public void updateCurrMedium(int n, int n2) {
    }

    public void updateError(int n) {
    }

    public void updateEfiUrl(String string) {
    }

    private static class SwDlObserver
    implements TimerListener {
        private Timer timer = null;
        private BrowserHandler browserHandler;
        private ChoiceModelApp skAvailableChoice;
        private LogChannel logChannel;

        SwDlObserver(BrowserHandler browserHandler, ChoiceModelApp choiceModelApp, LogChannel logChannel) {
            this.browserHandler = browserHandler;
            this.skAvailableChoice = choiceModelApp;
            this.logChannel = logChannel;
            this.timer = new Timer("SwDlObserver", 5000L, true, this);
        }

        public void start() {
            this.timer.restart();
            this.logChannel.log(1000000, "BrowserHandler: SwDlObserver started");
        }

        public void fireTimer(Timer timer) {
            if (SysApp.getInstance().getStateSwdlApp().getValue() == 1) {
                this.browserHandler.setCapabilityState(this.skAvailableChoice, 1);
                this.logChannel.log(1000000, "BrowserHandler: SwDlObserver: SwDl found, SK Manual enabled");
            } else {
                timer.restart();
                this.logChannel.log(1000000, "BrowserHandler: SwDlObserver restarted");
            }
        }

        public void cancelTimer(Timer timer) {
        }
    }
}

