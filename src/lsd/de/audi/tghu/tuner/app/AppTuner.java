/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.BandListHandler;
import de.audi.tghu.tuner.app.MemoryListHandler;
import de.audi.tghu.tuner.app.MemoryListToolTipHandler;
import de.audi.tghu.tuner.app.TunerActionProxyImpl;
import de.audi.tghu.tuner.app.TunerActivator;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerSetupHandler;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.TunerStorage;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.tghu.tuner.ifc.ISDSHandler;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.browser.DSIBrowser;
import org.dsi.ifc.tunerannouncement.DSITunerAnnouncement;
import org.dsi.ifc.amfmtuner.DSIAMFMTuner;
import org.dsi.ifc.sdarstuner.DSISDARSTuner;
import org.dsi.ifc.dabtuner.DSIDABTuner;
import org.dsi.ifc.audiomanagement.DSIAudioManagement;
import de.audi.atip.hmi.model.ListCell;

public class AppTuner
extends AbstractTuner
implements HMIApplication,
TimerListener,
PowerEventListener,
MessageListener,
ButtonListener,
ListListener,
ChoiceListener {
    private static boolean firstOn = true;
    private int longPressListId = -1;
    private int longPressListIndex = -1;
    private boolean initialized;
    private boolean hkBlockedByPowerState = false;
    private static AppTuner instance;

    public AppTuner() {
    }

    private AppTuner(int n) {
        AbstractTuner.logTunerHMI = Utilities.getLogChannel("App.Tuner.HMI");
        AbstractTuner.logTunerAmFmDSI = Utilities.getLogChannel("App.Tuner.AMFM.DSI");
        AbstractTuner.logTunerAmFmHD = Utilities.getLogChannel("App.Tuner.AMFM.HD");
        AbstractTuner.logTunerAmFmList = Utilities.getLogChannel("App.Tuner.AMFM.List");
        AbstractTuner.logTunerMain = Utilities.getLogChannel("App.Tuner.Main");
        AbstractTuner.logTunerSM = Utilities.getLogChannel("App.Tuner.SM");
        AbstractTuner.logTunerDd = Utilities.getLogChannel("App.Tuner.DeepDebug");
        AbstractTuner.logTunerTimer = Utilities.getLogChannel("App.Tuner.Timer");
        AbstractTuner.ap = TunerActionProxyImpl.getInstance();
        TunerModelBank tunerModelBank = new TunerModelBank();
        AbstractTuner.setModelPool(tunerModelBank);
        AbstractTuner.getModelPool().hkTunerSwitchActivateChoice.setValue(1);
        tunerModelBank.tunerEnableSOP2FeaturesChoice.setValue(0);
        Utilities.getSysApp().getModelBank().tpTitleChoice.setValue(0);
        tunerModelBank.tunSetupFMFilterDeactivateChoice.setValue(1);
        tunerModelBank.nextStationButton.setButtonListener(this);
        tunerModelBank.previousStationButton.setButtonListener(this);
        tunerModelBank.scanModeButton.setButtonListener(this);
        tunerModelBank.storeStationButton.setButtonListener(this);
        tunerModelBank.taAbortButton.setButtonListener(this);
        Utilities.getSysApp().getModelBank().combiTAPTYStatusChoice.setChoiceListener(this);
        tunerModelBank.autostoreButton.setButtonListener(this);
        tunerModelBank.clearLastStationsButton.setButtonListener(this);
        tunerModelBank.clearMemoryListButton.setButtonListener(this);
        tunerModelBank.hkNextButton.setButtonListener(this);
        tunerModelBank.hkPrevButton.setButtonListener(this);
        tunerModelBank.functionAbortButton.setButtonListener(this);
        tunerModelBank.storeAbortButton.setButtonListener(this);
        tunerModelBank.tunMemLoadModeChoice.setValue(1);
        tunerModelBank.combiStationNameLabel.setText("");
        tunerModelBank.combiStationListAutoexitButton.setButtonListener(this);
        tunerModelBank.combiBandList.setMaxRows(8);
        tunerModelBank.combiBandList.setMaxColumns(1);
        tunerModelBank.combiBandList.setListListener(this);
        tunerModelBank.combiMemoryButton.setButtonListener(this);
        tunerModelBank.bandChoice.setChoiceListener(this);
        tunerModelBank.moveCursorReplacementChoice.setChoiceListener(this);
        tunerModelBank.combiStationListCursorChoice.forceUpdate(true);
        tunerModelBank.dabAvailableChoice.setStatus(0);
        Utilities.getSysApp().getModelBank().sdarsAvailableChoice.setStatus(0);
        Utilities.getSysApp().getModelBank().sdarsAvailableChoice.setValue(0);
        tunerModelBank.tunSetupAnnFilterFilterDeactivateChoice.setChoiceListener(this);
        tunerModelBank.tunSetupAnnFilterFilterDeactivateChoice.setValue(1);
        tunerModelBank.developerModeChoice.setValue(1);
        tunerModelBank.combiMemoryList.setListListener(this);
        tunerModelBank.memoryList.setListListener(this);
        tunerModelBank.bandSelectList.setListListener(this);
        tunerModelBank.tunSetupAnnFilterList.setListListener(this);
        AbstractTuner.setStorage(new TunerStorage());
        tunerModelBank.bandChoice.setStatus(0);
        int n2 = AbstractTuner.getStorage().loadLastMode();
        switch (n2) {
            case 5: {
                if (SysConst.getSysConst(31) == 1) {
                    AbstractTuner.logTunerMain.log(1000000, 65542);
                    TunerStatus.activeScreen = 10024;
                    break;
                }
                AbstractTuner.logTunerMain.log(1000000, 65543);
                TunerStatus.activeScreen = 10152;
                n2 = 1;
                break;
            }
            case 7: {
                if (SysConst.getSysConst(32) == 1) {
                    TunerStatus.activeScreen = 10081;
                } else {
                    TunerStatus.activeScreen = 10152;
                    n2 = 1;
                }
                TunerStatus.activeScreen = 10081;
                break;
            }
            case 3: {
                TunerStatus.activeScreen = 10063;
                break;
            }
            case 2: {
                TunerStatus.activeScreen = 10066;
                break;
            }
            default: {
                TunerStatus.activeScreen = 10152;
            }
        }
        tunerModelBank.bandChoice.setValue(n2);
        Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(n2);
        tunerModelBank.combiBandChoice.setValue(n2 + TunerConfiguration.combiBandChoiceOffset);
        tunerModelBank.moveCursorReplacementChoice.setValue(n2);
        AbstractTuner.setTunerSetup(new TunerSetupHandler());
        AbstractTuner.setMemoryState(new MemoryListHandler());
        AbstractTuner.setMemoryTTH(new MemoryListToolTipHandler());
        AbstractTuner.ap.deleteModeDeactivated();
        tunerModelBank.scanModeLabel.setText("");
        tunerModelBank.stationNameLabel.setText("");
        tunerModelBank.frequencyUnitLabel.setText("");
        tunerModelBank.frequencyLabel.setText("");
        tunerModelBank.frequenceNameLabel.setText("");
        tunerModelBank.hdNameExtensionLabel.setText("");
        AbstractTuner.setBandState(new BandListHandler());
        tunerModelBank.amDoubleTunerChoice.setValue(TunerConfiguration.isAMDoubleTuner() ? 0 : 1);
    }

    public static synchronized AppTuner getInstance() {
        if (instance == null) {
            instance = new AppTuner(0);
        }
        return instance;
    }

    public void init(final int n) {
        try {
            final TunerAudioMgmt instance = TunerAudioMgmt.getInstance();
            TunerActivator.registerDSIListener(3);
            if (!TunerAudioMgmt.found) {
                Utilities.getJDSIAdmin().startDSIService(DSIAudioManagement.class.getName(), 0);
            }
            switch (n) {
                case 1000: {
                    TunerStatus.hasAudioFocus = true;
                    Utilities.getSysApp().getModelBank().combiCurrentAudioSourceChoice.setValue(0);
                    switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
                        case 5: {
                            TunerProxyManager.getInstance().getDABTuner().getGUIHandler();
                            if (TunerProxyManager.getInstance().getDABTuner().getType() == 2) {
                                TunerActivator.registerDSIListener(2);
                                if (!TunerProxyManager.getInstance().getDABTuner().getDsiState()) {
                                    Utilities.getJDSIAdmin().startDSIService(DSIDABTuner.class.getName(), 0);
                                }
                                AbstractTuner.getBandState().switchBand(5, false, true, false);
                                break;
                            }
                            break;
                        }
                        case 7: {
                            if (TunerProxyManager.getInstance().getSDARSTuner().getType() == 3) {
                                TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler();
                                TunerActivator.registerDSIListener(4);
                                if (!TunerProxyManager.getInstance().getSDARSTuner().getDsiState()) {
                                    Utilities.getJDSIAdmin().startDSIService(DSISDARSTuner.class.getName(), 0);
                                }
                                AbstractTuner.getBandState().switchBand(7, false, true, false);
                                break;
                            }
                            break;
                        }
                        case 1: {
                            AMFMTuner.getInstance().getGUIHandler();
                            TunerActivator.registerDSIListener(1);
                            if (!AMFMTuner.getInstance().getDsiState()) {
                                Utilities.getJDSIAdmin().startDSIService(DSIAMFMTuner.class.getName(), 0);
                            }
                            instance.requestAudioChannel(instance.getConnectionByComponentId(1));
                            break;
                        }
                        case 2:
                        case 3:
                        case 4: {
                            AMFMTuner.getInstance().getGUIHandler();
                            TunerActivator.registerDSIListener(1);
                            if (!AMFMTuner.getInstance().getDsiState()) {
                                Utilities.getJDSIAdmin().startDSIService(DSIAMFMTuner.class.getName(), 0);
                            }
                            instance.requestAudioChannel(instance.getConnectionByComponentId(2));
                            break;
                        }
                    }
                    break;
                }
                case 1001: {
                    switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
                        case 5: {
                            if (TunerProxyManager.getInstance().getDABTuner().getType() == 2) {
                                TunerProxyManager.getInstance().getDABTuner().getGUIHandler();
                                TunerActivator.registerDSIListener(2);
                                if (!TunerProxyManager.getInstance().getDABTuner().getDsiState()) {
                                    Utilities.getJDSIAdmin().startDSIService(DSIDABTuner.class.getName(), 0);
                                }
                                instance.requestAudioChannel(instance.getConnectionByComponentId(5));
                                break;
                            }
                            break;
                        }
                        case 7: {
                            if (TunerProxyManager.getInstance().getSDARSTuner().getType() == 3) {
                                TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler();
                                TunerActivator.registerDSIListener(4);
                                if (!TunerProxyManager.getInstance().getSDARSTuner().getDsiState()) {
                                    Utilities.getJDSIAdmin().startDSIService(DSISDARSTuner.class.getName(), 0);
                                }
                                instance.requestAudioChannel(instance.getConnectionByComponentId(7));
                                break;
                            }
                            break;
                        }
                        case 1: {
                            AMFMTuner.getInstance().getGUIHandler();
                            TunerActivator.registerDSIListener(1);
                            if (!AMFMTuner.getInstance().getDsiState()) {
                                Utilities.getJDSIAdmin().startDSIService(DSIAMFMTuner.class.getName(), 0);
                            }
                            instance.requestAudioChannel(instance.getConnectionByComponentId(1));
                            break;
                        }
                        case 2:
                        case 3:
                        case 4: {
                            AMFMTuner.getInstance().getGUIHandler();
                            TunerActivator.registerDSIListener(1);
                            if (!AMFMTuner.getInstance().getDsiState()) {
                                Utilities.getJDSIAdmin().startDSIService(DSIAMFMTuner.class.getName(), 0);
                            }
                            instance.requestAudioChannel(instance.getConnectionByComponentId(2));
                            break;
                        }
                    }
                    break;
                }
                default: {
                    AnnouncementHandler.getInstance();
                    TunerActivator.registerDSIListener(6);
                    Utilities.getJDSIAdmin().startDSIService(DSITunerAnnouncement.class.getName(), 0);
                    AMFMTuner.getInstance().getGUIHandler();
                    TunerProxyManager.getInstance().getDABTuner().getGUIHandler();
                    TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler();
                    AbstractTuner.getMemoryState().initMemoryList();
                    TunerActivator.registerDSIListener(1);
                    if (!AMFMTuner.getInstance().getDsiState()) {
                        Utilities.getJDSIAdmin().startDSIService(DSIAMFMTuner.class.getName(), 0);
                    }
                    if (SysConst.getSysConst(31) == 1) {
                        TunerActivator.registerDSIListener(2);
                        if (!TunerProxyManager.getInstance().getDABTuner().getDsiState()) {
                            Utilities.getJDSIAdmin().startDSIService(DSIDABTuner.class.getName(), 0);
                        }
                        Utilities.getJDSIAdmin().startDSIService(DSIBrowser.class.getName(), 1);
                    }
                    if (SysConst.getSysConst(32) == 1) {
                        TunerActivator.registerDSIListener(4);
                        if (!TunerProxyManager.getInstance().getSDARSTuner().getDsiState()) {
                            Utilities.getJDSIAdmin().startDSIService(DSISDARSTuner.class.getName(), 0);
                        }
                    }
                    AbstractTuner.getTunerSetup().setSetup(AbstractTuner.getStorage().loadAMFMSetup());
                    TunerSetupHandler.protectSettings = false;
                    this.initialized = true;
                    break;
                }
            }
        }
        catch (final Exception ex) {
            AbstractTuner.logTunerMain.log(1000000, 65544, ex);
            TunerSetupHandler.protectSettings = false;
            ex.printStackTrace();
        }
    }

    public void startListLongPessTimer(int n, int n2) {
        this.longPressListId = n;
        this.longPressListIndex = n2;
        if (AbstractTuner.timerLongPress == null) {
            AbstractTuner.timerLongPress = new Timer("TunerListLongPress", 5, AbstractTuner.logTunerTimer, this, TunerConfiguration.getListLongPressTime(), true);
        }
        AbstractTuner.timerLongPress.restart();
    }

    public void setScanMode(boolean bl) {
        TunerStatus.scanModeIsActive = bl;
        if (bl) {
            TunerConfiguration.combiBandChoiceOffset = 8;
            Utilities.getSysApp().getModelBank().tunerTitleScanChoice.setValue(1);
        } else {
            if (AbstractTuner.timerScan != null) {
                AbstractTuner.timerScan.cancel();
            }
            TunerConfiguration.combiBandChoiceOffset = 0;
            TunerStatus.scanTimerStarted = false;
            TunerStatus.startingScanFrequency = -1L;
        }
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().scan(bl ? 1 : 0);
                break;
            }
            case 7: {
                TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().scan(bl ? 1 : 0);
                break;
            }
            case 1: 
            case 2: 
            case 3: {
                AMFMTuner.getInstance().getGUIHandler().scan(bl ? 1 : 0);
                break;
            }
            default: {
                AbstractTuner.logTunerMain.log(100000, 65545);
            }
        }
    }

    public ButtonModelGUI getVirtualButton(int n) {
        switch (n) {
            case 1: {
                return (ButtonModelGUI)((Object)AbstractTuner.getModelPool().getModel(10062));
            }
            case 2: {
                return (ButtonModelGUI)((Object)AbstractTuner.getModelPool().getModel(10061));
            }
        }
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return new ButtonModelGUI[0];
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void cancelTimer(Timer timer) {
    }

    public void deinit() {
    }

    public void fireTimer(Timer timer) {
        if (timer == AbstractTuner.timerScan) {
            if (TunerAudioMgmt.activeAnnouncement == 14) {
                AbstractTuner.logTunerMain.log(1000000, 65546);
                switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
                    case 5: {
                        TunerProxyManager.getInstance().getDABTuner().getGUIHandler().scan(2);
                        break;
                    }
                    case 7: {
                        TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().scan(2);
                        break;
                    }
                    case 1: 
                    case 2: 
                    case 3: 
                    case 4: {
                        AMFMTuner.getInstance().getGUIHandler().scan(2);
                        break;
                    }
                    default: {
                        AbstractTuner.logTunerMain.log(10000, 65545);
                    }
                }
                TunerStatus.scanTimerStarted = false;
            } else {
                AbstractTuner.logTunerMain.log(10000000, 65547);
                this.scanNms(TunerConfiguration.getTimeIntervallScanMode());
            }
        } else if (timer == AbstractTuner.timerLongPress) {
            AbstractTuner.logTunerMain.log(10000000, 65548);
            AbstractTuner.getModelPool().memoryListExitTypeChoice.setValue(0);
            switch (this.longPressListId) {
                case 10063: 
                case 10066: 
                case 10152: {
                    AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(0);
                    AMFMTuner.getInstance().getGUIHandler().itemLongSelected(this.longPressListId, this.longPressListIndex);
                    break;
                }
                case 10024: {
                    AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(0);
                    TunerProxyManager.getInstance().getDABTuner().getGUIHandler().itemLongSelected(this.longPressListId, this.longPressListIndex);
                    break;
                }
                case 10081: {
                    AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(0);
                    TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().itemLongSelected(this.longPressListId, this.longPressListIndex);
                    break;
                }
                case 10064: {
                    TunerStatus.memoryLongpressActive = true;
                    AbstractTuner.getModelPool().memoryList.fireEvent(0);
                    break;
                }
                default: {
                    break;
                }
            }
        } else if (timer == AbstractTuner.timerTunTemp) {
            System.err.println("TmpTimer");
            AbstractTuner.getModelPool().bandChoice.setStatus(1);
        }
    }

    public void itemFocused(int n, int n2, int n3) {
        if (n == 10064) {
            if (n2 != -1) {
                String string = ((TextListCell)AbstractTuner.getModelPool().memoryList.getCell(n2, 8)).getText();
                AbstractTuner.getModelPool().moveCursorCurrentEntryLabel.setText(string);
                if (AbstractTuner.getModelPool().memoryList.getSelected() == n2) {
                    TunerStatus.memoryListCursorsJoined = true;
                } else {
                    TunerStatus.memoryListCursorsJoined = false;
                }
            }
        } else if (n == 10016 && n2 != -1) {
            if (AbstractTuner.getModelPool().combiMemoryList.getSelected() == n2) {
                TunerStatus.combiMemoryListCursorsJoined = true;
            } else {
                TunerStatus.combiMemoryListCursorsJoined = false;
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        AbstractTuner.logTunerHMI.log(10000000, 65549, (long)n, (long)n2);
        switch (n) {
            case 10016:
                int n4 = AbstractTuner.getMemoryState().getOperationMode();
                if (n4 == 1 || n4 == 3 || n4 == 2) {
                    AbstractTuner.logTunerHMI.log(10000000, "select in combi -> stop other actions");
                    if (TunerStatus.memoryLongpressActive) {
                        TunerStatus.memoryLongpressActive = false;
                        AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(1);
                        AbstractTuner.getModelPool().memoryListExitTypeChoice.setValue(1);
                    }
                    AbstractTuner.getModelPool().memoryList.fireEvent(0);
                    AbstractTuner.getMemoryState().setOperationMode(0);
                }
                AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                AbstractTuner.logTunerHMI.log(10000000, 65550);
                TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                AbstractTuner.getMemoryState().tuneFromMemoryList(n2, n);
                break;
            case 10064: {
                n4 = AbstractTuner.getMemoryState().getOperationMode();
                AbstractTuner.logTunerHMI.log(10000000, 65551, (long)n4);
                try {
                    AbstractTuner.logTunerHMI.log(10000000, 65550);
                    TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                    int n6;
                    int n7;
                    switch (n4) {
                        case 1: {
                            n6 = AbstractTuner.getModelPool().bandChoice.getValue();
                            AbstractTuner.logTunerHMI.log(10000000, 65552, (long)n6);
                            if (n6 == 5) {
                                AbstractTuner.logTunerHMI.log(10000000, 65553);
                                AbstractTuner.getMemoryState().storeStationAtIndex(n2, new TunerObjectContainer(0, DABTuner.getActiveService(), 0, 0), -1);
                            } else if (n6 == 7) {
                                AbstractTuner.logTunerHMI.log(10000000, 65554);
                                AbstractTuner.getMemoryState().storeStationAtIndex(n2, new TunerObjectContainer(5, SDARSTuner.activeStation, 0, 0), -1);
                            } else {
                                AbstractTuner.logTunerHMI.log(10000000, 65555);
                                AbstractTuner.getMemoryState().storeStationAtIndex(n2, new TunerObjectContainer(3, AMFMTuner.getActiveStation(), 0, 0), -1);
                            }
                            AbstractTuner.logTunerSM.log(10000000, 65556);
                            AbstractTuner.getModelPool().memoryList.fireEvent(0);
                            break;
                        }
                        case 2: {
                            n7 = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, n2);
                            if (n7 != -1) {
                                TunerProxyManager.getInstance().getSDSHandler().sendVEDeleteEvent(n7);
                            }
                            AbstractTuner.getMemoryState().deleteStationAtIndex(n2);
                            AbstractTuner.getStorage().storeList(10064);
                            break;
                        }
                        case 3: {
                            int n8 = -1;
                            int n9 = -1;
                            switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
                                case 5: {
                                    n9 = AbstractTuner.getMemoryState().getIndexByLongValue(10064, 2, DABTuner.getActiveService().SID);
                                    n8 = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, n9);
                                    AbstractTuner.getMemoryState().deleteStationAtIndex(n9);
                                    AbstractTuner.getMemoryState().storeStationAtIndex(n2, new TunerObjectContainer(0, DABTuner.getActiveService(), 0, 0), n8);
                                    break;
                                }
                                case 7: {
                                    n9 = AbstractTuner.getMemoryState().getIndexByIntValue(10064, 4, SDARSTuner.activeStation.SID);
                                    n8 = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, n9);
                                    AbstractTuner.getMemoryState().deleteStationAtIndex(n9);
                                    AbstractTuner.getMemoryState().storeStationAtIndex(n2, new TunerObjectContainer(5, SDARSTuner.activeStation, 0, 0), n8);
                                    break;
                                }
                                default: {
                                    int n10 = 1;
                                    Station station = AMFMTuner.getActiveStation();
                                    if (station.waveband == 1) {
                                        n10 = AMFMTuner.getHDStatusHandlerFM().getPlayingChannel();
                                    }
                                    n9 = AbstractTuner.getMemoryState().getIndexByStationHD(AbstractTuner.getModelPool().memoryList, 0, station, n10);
                                    n8 = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 3, n9);
                                    AbstractTuner.getMemoryState().deleteStationAtIndex(n9);
                                    AbstractTuner.getMemoryState().storeStationAtIndex(n2, new TunerObjectContainer(3, AMFMTuner.getActiveStation(), 0, 0), n8);
                                }
                            }
                            AbstractTuner.logTunerHMI.log(10000000, 65557, (long)n8);
                            if (TunerStatus.memoryLongpressActive) {
                                TunerStatus.memoryLongpressActive = false;
                                AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(1);
                                AbstractTuner.getModelPool().memoryListExitTypeChoice.setValue(1);
                            }
                            AbstractTuner.getModelPool().memoryList.fireEvent(0);
                            break;
                        }
                        default: {
                            if (n3 != 1) {
                                this.startListLongPessTimer(n, n2);
                            }
                            AbstractTuner.getMemoryState().tuneFromMemoryList(n2, n);
                        }
                    }
                }
                catch (Exception exception) {
                    AbstractTuner.logTunerMain.log(10000, 65558, (Throwable)exception);
                }
                break;
            }
            case 10126:
                IntegerListCell integerListCell = (IntegerListCell)AbstractTuner.getModelPool().tunSetupAnnFilterList.getCell(n2, 1);
                integerListCell.setValue(integerListCell.getValue() == 1 ? 0 : 1);
                AbstractTuner.getModelPool().tunSetupAnnFilterList.setCell(n2, 1, integerListCell);
                break;
            case 10127: {
                AbstractTuner.getModelPool().tunSetupAnnFilterFilterDeactivateChoice.setValue(AbstractTuner.getModelPool().tunSetupAnnFilterFilterDeactivateChoice.getValue() == 1 ? 0 : 1);
                break;
            }
            case 10006: {
                boolean bl = false;
                if (n3 == -1) {
                    TunerStatus.bandChangeTriggeredByCombi = false;
                    bl = true;
                } else {
                    if (n3 == 1) {
                        TunerStatus.bandChangeTriggeredByCombi = true;
                    } else {
                        TunerStatus.bandChangeTriggeredByCombi = false;
                    }
                }
                AbstractTuner.getBandState().switchBand(n2, false, bl, false);
                break;
            }
            case 10012: {
                if (((IntegerListCell)AbstractTuner.getModelPool().combiBandList.getCell(n2, 0)).getValue() == BandListHandler.DISPLAY_OFF) {
                    Framework.getPowerManager().displayButtonTyped();
                    break;
                }
                TunerStatus.bandChangeTriggeredByCombi = true;
                AbstractTuner.getBandState().switchBand(((IntegerListCell)AbstractTuner.getModelPool().combiBandList.getCell(n2, 0)).getValue(), false, false, false);
                AbstractTuner.getModelPool().combiBandList.fireEvent(1);
                AbstractTuner.logTunerHMI.log(1000000, "switchBand, bandChangeTriggeredByCombi-> setting combiStationListCursorChoice ");
                TunerActionProxyImpl.getInstance().setCombiEnterByMode(false);
                AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                break;
            }
            default: {
                AbstractTuner.logTunerMain.log(100000, 65559, (long)n);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        AbstractTuner.logTunerHMI.log(10000000, 65560, (long)n);
        if (AbstractTuner.timerLongPress != null && n == this.longPressListId) {
            AbstractTuner.timerLongPress.cancel();
        }
    }

    public void keyPressed(int n) {
        if (!TunerStatus.hmiActive) {
            return;
        }
        AbstractTuner.logTunerHMI.log(10000000, 65561, (long)n);
        if (TunerStatus.scanModeIsActive && n != 10071) {
            this.setScanMode(false);
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65562);
        }
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().keyPressed(n);
                break;
            }
            case 7: {
                TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().keyPressed(n);
                break;
            }
            default: {
                AMFMTuner.getInstance().getGUIHandler().keyPressed(n);
            }
        }
    }

    public void keyReleased(int n) {
        if (!TunerStatus.hmiActive) {
            return;
        }
        AbstractTuner.logTunerHMI.log(10000000, 65563, (long)n);
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().keyReleased(n);
                break;
            }
            case 7: {
                TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().keyReleased(n);
                break;
            }
            default: {
                AMFMTuner.getInstance().getGUIHandler().keyReleased(n);
            }
        }
    }

    public void keyTyped(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65564, (long)n);
        block0 : switch (n) {
            case 22: {
                if (SysApp.getInstance().getModelBank().combiTAPTYStatusChoice.getValue() == 0) {
                    return;
                }
            }
            case 10094: {
                TunerProxyManager.getInstance().getSDSHandler().sendResumeEvent(true);
                AnnouncementHandler.getInstance().abortAnnouncement();
                break;
            }
            case 10148: {
                AbstractTuner.logTunerSM.log(10000000, 65565);
                AbstractTuner.getModelPool().combiStationListAutoexitButton.fireEvent(1);
                break;
            }
            case 10092: {
                AbstractTuner.getModelPool().storeStationButton.fireEvent(0);
                break;
            }
            case 10151: {
                TunerActionProxyImpl.getInstance().setCombiEnterByMode(false);
                if (TunerStatus.combiMemListActive) {
                    AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(1);
                    AbstractTuner.getModelPool().combiMemoryListCursorChoice.setStatus(3);
                }
                AbstractTuner.getModelPool().combiMemoryButton.fireEvent(1);
                break;
            }
            case 10011: {
                AbstractTuner.getMemoryState().clearMemoryList();
                ISDSHandler iSDSHandler = TunerProxyManager.getInstance().getSDSHandler();
                iSDSHandler.sendVEDeleteEvent(-1);
                iSDSHandler.updateTEFContent();
                AbstractTuner.getModelPool().clearMemoryListButton.fireEvent(0);
                break;
            }
            case 10065: {
                AbstractTuner.getModelPool().moveCursorReplacementChoice.fireEvent(0);
                break;
            }
            case 10060: {
                this.stopActiveActions();
                break;
            }
            case 10061: {
                this.handleHkPrevHkNext(false);
                break;
            }
            case 10062: {
                if (TunerStatus.scanModeIsActive) {
                    this.setScanMode(false);
                }
                this.handleHkPrevHkNext(true);
                break;
            }
            default: {
                switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
                    case 5: {
                        TunerProxyManager.getInstance().getDABTuner().getGUIHandler().keyTyped(n);
                        break block0;
                    }
                    case 7: {
                        TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().keyTyped(n);
                        break block0;
                    }
                }
                AMFMTuner.getInstance().getGUIHandler().keyTyped(n);
            }
        }
    }

    public void popupHidden(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65566, (long)n);
    }

    public void popupRemoved(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65567, (long)n);
    }

    public void popupVisible(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65568, (long)n);
    }

    public void processMessage(int n) {
        switch (n) {
            case 32: {
                AbstractTuner.logTunerMain.log(1000000, 65569);
                TunerProxyManager.getInstance().getDABTuner().resetToDefaultSettings();
                AMFMTuner.getInstance().resetToDefaultSettings();
                TunerProxyManager.getInstance().getSDARSTuner().resetToDefaultSettings();
                AbstractTuner.getTunerSetup().setSetup(null);
                AbstractTuner.getMemoryState().clearMemoryList();
                break;
            }
            case 4: {
                break;
            }
            case 43: {
                AbstractTuner.logTunerMain.log(100000, 65570);
                TunerStatus.diagnosisActive = true;
                break;
            }
            case 44: {
                AbstractTuner.logTunerMain.log(100000, 65571);
                TunerStatus.diagnosisActive = false;
                break;
            }
            default:
        }
    }

    public void processPowerEvent(int n) {
        AbstractTuner.logTunerHMI.log(1000000, 65572, (long)n);
        switch (n) {
            case 1: {
                this.hkBlockedByPowerState = false;
                AbstractTuner.logTunerMain.log(10000000, 65573);
                if (firstOn) {
                    firstOn = false;
                    TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
                    switch (TunerAudioMgmt.activeAnnouncementConnection) {
                        case 34: {
                            AbstractTuner.logTunerMain.log(10000000, 65574);
                            tunerAudioMgmt.requestAudioChannel(34);
                            break;
                        }
                        case 32: {
                            AbstractTuner.logTunerMain.log(10000000, 65575);
                            tunerAudioMgmt.requestAudioChannel(32);
                            break;
                        }
                        case 33: {
                            AbstractTuner.logTunerMain.log(10000000, 65576);
                            tunerAudioMgmt.requestAudioChannel(33);
                            break;
                        }
                        case 31: {
                            AbstractTuner.logTunerMain.log(10000000, 65577);
                            tunerAudioMgmt.requestAudioChannel(31);
                            break;
                        }
                        default: {
                            AbstractTuner.logTunerMain.log(10000000, 65578);
                            break;
                        }
                    }
                } else if (Utilities.isBasicCD()) {
                    AbstractTuner.logTunerMain.log(1000000, 65579);
                    TunerSetupHandler.protectSettings = false;
                    AnnouncementHandler.getInstance().setTpByPowerState(true);
                }
                TunerStatus.bandChangeAllowed = true;
                break;
            }
            case 3: {
                this.hkBlockedByPowerState = true;
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().setPowerState(3);
                TunerStatus.bandChangeAllowed = false;
                if (Utilities.isBasicCD()) {
                    AbstractTuner.logTunerMain.log(1000000, 65580);
                    TunerSetupHandler.protectSettings = true;
                    AnnouncementHandler.getInstance().setTpByPowerState(false);
                }
                break;
            }
            case 5: {
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().setPowerState(3);
                this.hkBlockedByPowerState = true;
                TunerStatus.bandChangeAllowed = false;
                break;
            }
            case 2: 
            case 6: {
                this.hkBlockedByPowerState = false;
                TunerStatus.bandChangeAllowed = false;
                break;
            }
            default:
        }
    }

    public void scanNms(int n) {
        AbstractTuner.logTunerMain.log(10000000, 65581, (long)n);
        if (AbstractTuner.timerScan == null) {
            AbstractTuner.timerScan = new Timer("ScanTimer", 5, AbstractTuner.logTunerTimer, this, n, true);
            TunerStatus.scanTimerStarted = true;
            AbstractTuner.timerScan.start();
        } else {
            TunerStatus.scanTimerStarted = true;
            AbstractTuner.timerScan.restart();
        }
    }

    public void screenHidden(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65582, (long)n);
        if (n / 10000 == 1) {
            AbstractTuner.getModelPool().hkTunerSwitchActivateChoice.setValue(1);
        }
    }

    public void screenVisible(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65583, (long)n);
        if (n / 10000 == 1) {
            AbstractTuner.getModelPool().hkTunerSwitchActivateChoice.setValue(0);
        }
    }

    public void searchBkwd() {
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: 
            case 6: 
            case 7: {
                break;
            }
            default: {
                AMFMTuner.getInstance().seekStep(2, TunerConfiguration.getTuningStepWidth(AMFMTuner.getActiveStation().waveband, false));
            }
        }
    }

    public void searchFwd() {
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                break;
            }
            case 7: {
                break;
            }
            case 6: {
                break;
            }
            default: {
                AMFMTuner.getInstance().seekStep(1, TunerConfiguration.getTuningStepWidth(AMFMTuner.getActiveStation().waveband, false));
            }
        }
    }

    public void stopActiveActions() {
        if (TunerStatus.scanModeIsActive) {
            this.setScanMode(false);
            AbstractTuner.logTunerAmFmDSI.log(10000000, 65562);
        }
        if (TunerStatus.seekActive) {
            AMFMTuner.getInstance().abortSeek();
            TunerStatus.seekActive = false;
        }
    }

    public void itemLongSelected(int n, int n2) {
    }

    private void handleHkPrevHkNext(boolean bl) {
        if (SysApp.getInstance().getModelBank().tmcReadoutActiveChoice.getValue() == 0) {
            AbstractTuner.logTunerHMI.log(10000000, 65584, bl, (long)TunerStatus.activeScreen);
            if (this.hkBlockedByPowerState) {
                AbstractTuner.logTunerHMI.log(10000000, 65585);
                return;
            }
            if (TunerStatus.taVolumeAdjustmentActive) {
                Utilities.getHMIService().fireSMEvent(0, 100013);
            }
            switch (TunerStatus.activeScreen) {
                case 10064: {
                    int n = TunerAudioMgmt.getInstance().getActiveEntCon();
                    if (n != 13 && n != 14 && n != 12 && n != 26 && n != 28) {
                        AbstractTuner.logTunerMain.log(1000000, 65586);
                        return;
                    }
                    if (!TunerStatus.hasAudioFocus) {
                        AbstractTuner.logTunerMain.log(1000000, 65587);
                        return;
                    }
                    int n2 = AbstractTuner.getMemoryState().getOperationMode();
                    if (n2 == 1 || n2 == 3) {
                        AbstractTuner.getMemoryState().resetSelection();
                        AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(1);
                        AbstractTuner.getModelPool().memoryList.fireEvent(0);
                        return;
                    }
                    int n3 = -1;
                    if (bl) {
                        n3 = AbstractTuner.getMemoryState().getIndexOfPrevStation();
                    } else {
                        n3 = AbstractTuner.getMemoryState().getIndexOfNextStation();
                    }
                    if (n3 == -1) {
                        return;
                    }
                    this.itemSelected(10064, n3, 0);
                    this.itemReleased(10064, n3, 0);
                    break;
                }
                case 10024: {
                    if (bl) {
                        TunerProxyManager.getInstance().getDABTuner().getGUIHandler().keyTyped(10062);
                        break;
                    }
                    TunerProxyManager.getInstance().getDABTuner().getGUIHandler().keyTyped(10061);
                    break;
                }
                case 10081: {
                    if (bl) {
                        TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().keyTyped(10062);
                        break;
                    }
                    TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().keyTyped(10061);
                    break;
                }
                default: {
                    if (bl) {
                        AMFMTuner.getInstance().getGUIHandler().keyTyped(10062);
                        break;
                    }
                    AMFMTuner.getInstance().getGUIHandler().keyTyped(10061);
                    break;
                }
            }
        } else {
            AbstractTuner.logTunerHMI.log(10000000, 65588, bl);
        }
    }

    public boolean isInitialized() {
        return this.initialized;
    }

    public IStationListHandler getStationListHandler() {
        return null;
    }

    public void setPowerState(int n) {
    }

}

