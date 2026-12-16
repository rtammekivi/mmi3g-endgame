/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.statemachine.ap.TunerActionProxy;
import de.audi.atip.sysapp.SysConst;
import de.audi.atip.timer.Timer;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.BandListHandler;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.GUIHandlerAMFM;
import de.audi.tghu.tuner.app.amfm.StationListHandler;
import de.audi.tghu.tuner.app.dab.DABBrowserHandler;
import de.audi.tghu.tuner.app.sdars.GUIHandlerSDARS;
import de.audi.tghu.tuner.app.sdars.SDARSStationListHandler;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import de.audi.tghu.tuner.ifc.IAMFMTuner;
import de.audi.tghu.tuner.ifc.IDABTuner;
import de.audi.tghu.tuner.ifc.ISDARSTuner;
import de.audi.tghu.tuner.ifc.ITunerAMFMGUIHandler;
import de.audi.tghu.tuner.ifc.ITunerSDARSGUIHandler;
import org.dsi.ifc.amfmtuner.Station;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;

public class TunerActionProxyImpl
extends AbstractTuner
implements TunerActionProxy {
    private static TunerActionProxyImpl instance = null;
    private int backupComponent = -1;
    private boolean combiEnterByMode = false;

    private TunerActionProxyImpl() {
    }

    public static TunerActionProxyImpl getInstance() {
        if (instance == null) {
            instance = new TunerActionProxyImpl();
        }
        return instance;
    }

    public void audioFocusLost() {
        AbstractTuner.logTunerSM.log(1000000, 65718);
        TunerStatus.hasAudioFocus = false;
        TunerAudioMgmt.getInstance().audioFocusLost();
        AMFMTuner.getInstance().resetTIStation();
    }

    public void autostoreAborted() {
        AbstractTuner.logTunerSM.log(1000000, "AP#autostoreAborted");
        if (TunerStatus.autostoreActive) {
            AMFMTuner.getInstance().autostore(false);
            AbstractTuner.getModelPool().storeCompleteChoice.setStatus(1);
        }
    }

    public void autostoreStarted() {
        AbstractTuner.logTunerSM.log(1000000, "AP#autostoreStarted");
        if (!TunerStatus.autostoreActive) {
            if (AbstractTuner.getBandState().getActiveTuner() == 3 && BandListHandler.lwAutostoreDone) {
                return;
            }
            if (AbstractTuner.getBandState().getActiveTuner() == 2 && BandListHandler.mwAutostoreDone) {
                return;
            }
            if (AMFMTuner.getInstance().autostore(true)) {
                AbstractTuner.getModelPool().storeCompleteChoice.setStatus(0);
            }
        }
    }

    public void browserScreenEntered() {
        AbstractTuner.logTunerSM.log(1000000, 65719);
        DABBrowserHandler.getInstance().browserEntered();
    }

    public void browserScreenLeft() {
        AbstractTuner.logTunerSM.log(1000000, 65720);
        DABBrowserHandler.getInstance().browserLeft();
    }

    public void combiMemoryListEntered() {
        AbstractTuner.logTunerSM.log(10000000, 65721);
        TunerStatus.combiMemListActive = true;
        if (this.combiEnterByMode) {
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(0);
            AbstractTuner.logTunerSM.log(10000000, "combiMemoryListEntered: COMBI_CURSOR_POSITION_BAND");
        } else if (AbstractTuner.getModelPool().memoryList.getSelected() == -1) {
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setStatus(0);
            if (AbstractTuner.getModelPool().combiMemoryList.getLength() == 0) {
                AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(0);
            } else {
                AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(1);
            }
        } else {
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setValue(1);
            AbstractTuner.getModelPool().combiMemoryListCursorChoice.setStatus(3);
        }
    }

    public void combiMemoryListLeft() {
        AbstractTuner.logTunerSM.log(10000000, 65722);
        TunerStatus.combiMemListActive = false;
        this.combiEnterByMode = false;
    }

    public void combiStationListEntered(int n) {
        AbstractTuner.logTunerSM.log(1000000, 65723, (long)n);
        AbstractTuner.logTunerSM.log(1000000, "tunAutostoreActiveChoice#Value %1, Status %2", (long)AbstractTuner.getModelPool().tunAutostoreActiveChoice.getValue(), (long)AbstractTuner.getModelPool().tunAutostoreActiveChoice.getStatus());
        if (n == 0) {
            this.combiEnterByMode = true;
            AbstractTuner.getModelPool().combiStationListAutoexitButton.setStatus(0);
            AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(0);
            AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(0);
        } else {
            AbstractTuner.getModelPool().combiStationListAutoexitButton.setStatus(1);
            AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
            AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
        }
    }

    public void deleteModeActivated() {
        AbstractTuner.getMemoryState().setOperationMode(2);
        AbstractTuner.logTunerSM.log(10000000, 65724);
    }

    public void deleteModeDeactivated() {
        AbstractTuner.getMemoryState().setOperationMode(0);
        AbstractTuner.logTunerSM.log(10000000, 65725);
    }

    public void fmPtyFilterLeft() {
    }

    public void functionWheelEntered() {
        TunerStatus.funcWheelActive = true;
        AbstractTuner.logTunerSM.log(100000000, 65726);
        ((ITunerAMFMGUIHandler)AMFMTuner.getInstance().getGUIHandler()).unblockList(true);
        ((ITunerSDARSGUIHandler)TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler()).clearToolTip();
        AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(1);
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                TunerStatus.activeScreen = 10024;
                break;
            }
            case 7: {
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
    }

    public void functionWheelLeft() {
        TunerStatus.funcWheelActive = false;
        AbstractTuner.logTunerSM.log(100000000, 65727);
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5:
                TunerProxyManager.getInstance().getDABTuner().getGUIHandler().getStationListHandler().unblockList(false);
                break;
            case 7:
                GUIHandlerSDARS gUIHandlerSDARS = (GUIHandlerSDARS) TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler();
                gUIHandlerSDARS.abortManTune();
                gUIHandlerSDARS.getStationListHandler().unblockList(false);
                break;
            default:
                Station stationStopManualTune = ((GUIHandlerAMFM) AMFMTuner.getInstance().getGUIHandler()).stopManualTune();
                if (stationStopManualTune != null) {
                    AbstractTuner.getMemoryState().highlightInMemoryList(stationStopManualTune, true);
                }
                if (TunerStatus.seekActive && !TunerStatus.scanModeIsActive) {
                    AMFMTuner.getInstance().abortSeek();
                }
                StationListHandler stationListHandler = (StationListHandler) AMFMTuner.getInstance().getGUIHandler().getStationListHandler();
                switch (AMFMTuner.getActiveStation().waveband) {
                    case 1:
                        if (stationListHandler.getIndexByStation(AbstractTuner.getModelPool().fmStationBufferedFolderList, 0, AMFMTuner.getActiveStation()) == -1) {
                            AbstractTuner.logTunerMain.log(100000000, 65728);
                            stationListHandler.highlightStation(stationStopManualTune, stationListHandler.getContentModel(), true);
                        }
                        break;
                    case 3:
                        if (!TunerStatus.scanModeIsActive) {
                            AbstractTuner.logTunerMain.log(100000000, 65729);
                            stationListHandler.highlightStation(stationStopManualTune, AbstractTuner.getModelPool().mwStationList, true);
                        }
                        break;
                    case 4:
                        if (!TunerStatus.scanModeIsActive) {
                            AbstractTuner.logTunerMain.log(100000000, 65730);
                            stationListHandler.highlightStation(stationStopManualTune, AbstractTuner.getModelPool().lwStationList, true);
                        }
                        break;
                    default:
                }
                break;
        }
        AbstractTuner.getModelPool().storeStationButton.setPressed(false);
        AbstractTuner.getModelPool().nextStationButton.setPressed(false);
        AbstractTuner.getModelPool().previousStationButton.setPressed(false);
    }

    public void hmiActivated() {
        TunerStatus.hmiActive = true;
        AnnouncementHandler.getInstance().abortAnnouncement();
        if (Utilities.isJapan()) {
            AMFMTuner.getInstance().resetTIStation();
        }
        AbstractTuner.getModelPool().hkTunerSwitchActivateChoice.setValue(0);
        Utilities.getSysApp().getModelBank().combiCurrentAudioSourceChoice.setValue(0);
        AbstractTuner.logTunerSM.log(1000000, 65731);
        AbstractTuner.logTunerHMI.log(1000000, 65732, (long)AbstractTuner.getModelPool().bandChoice.getValue(), (long)TunerStatus.activeScreen);
        StationListHandler stationListHandler = (StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler();
        switch (AbstractTuner.getBandState().getActiveTuner()) {
            case 5: {
                AMFMTuner.getInstance().setComponentUsage(false);
                TunerProxyManager.getInstance().getDABTuner().setComponentUsage(true);
                break;
            }
            case 7: {
                break;
            }
            case 1: {
                AMFMTuner.getInstance().setComponentUsage(true);
                TunerProxyManager.getInstance().getDABTuner().setComponentUsage(false);
                stationListHandler.highlightStation(AMFMTuner.getActiveStationFM(), stationListHandler.getContentModel(), true);
                break;
            }
            case 2: {
                AMFMTuner.getInstance().setComponentUsage(true);
                TunerProxyManager.getInstance().getDABTuner().setComponentUsage(false);
                stationListHandler.highlightStation(AMFMTuner.getActiveStationMW(), AbstractTuner.getModelPool().mwStationList, true);
                break;
            }
            case 3: {
                AMFMTuner.getInstance().setComponentUsage(true);
                TunerProxyManager.getInstance().getDABTuner().setComponentUsage(false);
                stationListHandler.highlightStation(AMFMTuner.getActiveStationLW(), AbstractTuner.getModelPool().lwStationList, true);
                break;
            }
            default: {
                AMFMTuner.getInstance().setComponentUsage(true);
                TunerProxyManager.getInstance().getDABTuner().setComponentUsage(false);
            }
        }
        this.requestAudio();
    }

    public void takeAudio() {
        AbstractTuner.logTunerSM.log(1000000, "AP#takeAudio");
        Utilities.getSysApp().getModelBank().combiCurrentAudioSourceChoice.setValue(0);
        this.requestAudio();
    }

    private void requestAudio() {
        if (TunerAudioMgmt.initialized) {
            TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
            AbstractTuner.logTunerMain.log(10000000, 65733);
            tunerAudioMgmt.requestAudioChannel(tunerAudioMgmt.getConnectionForActiveTuner());
            if (!TunerStatus.hasAudioFocus) {
                TunerStatus.hasAudioFocus = true;
                tunerAudioMgmt.demute();
            }
        } else {
            AbstractTuner.logTunerMain.log(100000, 65734);
        }
        TunerStatus.hasAudioFocus = true;
    }

    public void hmiDeactivated() {
        AbstractTuner.getModelPool().hkTunerSwitchActivateChoice.setValue(1);
        TunerStatus.hmiActive = false;
        AppTuner.getInstance().stopActiveActions();
        AMFMTuner.getInstance().getGUIHandler().getStationListHandler().unblockList(false);
        TunerProxyManager.getInstance().getDABTuner().getGUIHandler().getStationListHandler().unblockList(false);
        AbstractTuner.logTunerSM.log(1000000, 65735);
        if (Utilities.isNAR()) {
            try {
                ((GUIHandlerSDARS)TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler()).clearToolTip();
            }
            catch (ClassCastException classCastException) {
                AbstractTuner.logTunerMain.log(10000000, "SDARS Tuner is dummy, cannot clear tooltip");
            }
        }
    }

    public void memoryListEntered() {
        ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).unblockList(true);
        TunerStatus.activeScreen = 10064;
        AbstractTuner.getModelPool().storeStationButton.setPressed(false);
        AppTuner.getInstance().stopActiveActions();
    }

    public void releaseAudio() {
        AbstractTuner.logTunerSM.log(1000000, 65736);
        TunerStatus.hasAudioFocus = false;
        TunerAudioMgmt.getInstance().releaseEntertainmentAudio();
    }

    public void setupEntered() {
    }

    public void setupLeft() {
        AbstractTuner.logTunerSM.log(10000000, 65737);
        if (AbstractTuner.getModelPool().bandChoice.getValue() == 7) {
            SDARSStationListHandler sDARSStationListHandler = (SDARSStationListHandler)TunerProxyManager.getInstance().getSDARSTuner().getGUIHandler().getStationListHandler();
            sDARSStationListHandler.repaintCategoryList();
        }
        AbstractTuner.getStorage().flush(true);
    }

    public void stationListEntered() {
        AbstractTuner.logTunerSM.log(10000000, 65738);
        AbstractTuner.getModelPool().tunMemSaveConfirmScreenShownChoice.setValue(1);
        AbstractTuner.getModelPool().memoryListExitTypeChoice.setValue(1);
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                TunerStatus.activeScreen = 10024;
                break;
            }
            case 7: {
                TunerStatus.activeScreen = 10081;
                TunerProxyManager.getInstance().getSDARSTuner().stationListEntered();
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
    }

    public void storeModeActivated() {
        if (AbstractTuner.getModelPool().tunMemLoadModeChoice.getValue() == 1) {
            AbstractTuner.getMemoryState().setOperationMode(3);
            AbstractTuner.logTunerSM.log(10000000, 65739);
        } else {
            AbstractTuner.getMemoryState().setOperationMode(1);
            AbstractTuner.logTunerSM.log(10000000, 65740);
        }
    }

    public void storeModeDeactivated() {
        AbstractTuner.getMemoryState().setOperationMode(0);
        int n = AbstractTuner.getModelPool().memoryList.getSelected();
        if (n == -1) {
            AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
        } else {
            IntegerListCell integerListCell = (IntegerListCell)AbstractTuner.getModelPool().memoryList.getCell(n, 1);
            if (integerListCell == null) {
                AbstractTuner.getMemoryState().resetSelection();
                AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
            } else if (integerListCell.getValue() == 8) {
                AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
                AbstractTuner.getMemoryState().resetSelection();
            } else {
                AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(1);
            }
        }
        AbstractTuner.logTunerSM.log(1000000, 65741);
    }

    public void taVolumeAdjustmentActivated() {
        AbstractTuner.logTunerSM.log(10000000, 65742);
        TunerStatus.taVolumeAdjustmentActive = true;
        this.backupComponent = AbstractTuner.getModelPool().bandChoice.getValue();
        if (this.backupComponent == 1) {
            this.backupComponent = -1;
        } else {
            AMFMTuner.getInstance().setComponentUsage(true);
            AMFMTuner.getInstance().changeWaveband(1, true);
        }
    }

    public void taVolumeAdjustmentDeactivated() {
        AbstractTuner.logTunerSM.log(10000000, 65743);
        TunerAudioMgmt tunerAudioMgmt = TunerAudioMgmt.getInstance();
        if (this.backupComponent != -1) {
            switch (this.backupComponent) {
                case 2: {
                    AMFMTuner.getInstance().changeWaveband(3, true);
                    break;
                }
                case 3: {
                    AMFMTuner.getInstance().changeWaveband(4, true);
                    break;
                }
                case 5: {
                    if (TunerStatus.hasAudioFocus) {
                        tunerAudioMgmt.requestAudioChannel(26);
                        AMFMTuner.getInstance().setComponentUsage(false);
                    }
                    break;
                }
                case 7: {
                    if (TunerStatus.hasAudioFocus) {
                        tunerAudioMgmt.requestAudioChannel(28);
                        AMFMTuner.getInstance().setComponentUsage(false);
                    }
                    break;
                }
                default:
            }
            this.backupComponent = -1;
        }
        TunerStatus.taVolumeAdjustmentActive = false;
    }

    public void tunBandEntered() {
        TunerStatus.bandListVisible = true;
        ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).unblockList(true);
    }

    public void tunBandLeft() {
        TunerStatus.bandListVisible = false;
        if (AbstractTuner.getBandState().getActiveTuner() == 7) {
            SDARSTuner sDARSTuner = (SDARSTuner) TunerProxyManager.getInstance().getSDARSTuner();
            if (sDARSTuner.advisoryAfterBandList != -1) {
                sDARSTuner.reRequestAdvisory(sDARSTuner.advisoryAfterBandList);
                sDARSTuner.advisoryAfterBandList = -1;
            }
        }
    }

    public void tunMainMenuScanLeft() {
        AppTuner.getInstance().setScanMode(false);
    }

    public void tunTmpBandChangeEntered() {
        if (!TunerStatus.bandChangeAllowed || !TunerStatus.tunerVisible) {
            AbstractTuner.logTunerHMI.log(10000000, 65744);
            AbstractTuner.getModelPool().bandChoice.setStatus(1);
            return;
        }
        TunerStatus.tmpScreenActive = true;
        if (TunerStatus.scanModeIsActive) {
            AppTuner.getInstance().setScanMode(false);
        }
        AbstractTuner.logTunerHMI.log(10000000, 65745);
        IAMFMTuner iAMFMTuner = TunerProxyManager.getInstance().getAmFmTuner();
        IDABTuner iDABTuner = TunerProxyManager.getInstance().getDABTuner();
        ISDARSTuner iSDARSTuner = TunerProxyManager.getInstance().getSDARSTuner();
        iDABTuner.getGUIHandler().releaseCommonModels();
        iAMFMTuner.getGUIHandler().releaseCommonModels();
        iSDARSTuner.getGUIHandler().releaseCommonModels();
        AbstractTuner.getModelPool().bandChoice.setStatus(0);
        AbstractTuner.getModelPool().combiStationNameLabel.setText("");
        if (AbstractTuner.timerTunTemp == null) {
            AbstractTuner.timerTunTemp = new Timer("TmpScreenTimer", 5, AbstractTuner.logTunerTimer, AppTuner.getInstance(), TunerConfiguration.getTimeTmpScreen(), true);
        }
        AbstractTuner.timerTunTemp.restart();
        switch (AbstractTuner.getModelPool().bandChoice.getValue()) {
            case 5: {
                if (Utilities.getSysApp().getModelBank().sdarsAvailableChoice.getValue() == 1) {
                    AbstractTuner.getModelPool().bandChoice.setValue(7);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(7);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(7 + TunerConfiguration.combiBandChoiceOffset);
                    break;
                }
                AbstractTuner.getModelPool().bandChoice.setValue(1);
                Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(1);
                AbstractTuner.getModelPool().combiBandChoice.setValue(1 + TunerConfiguration.combiBandChoiceOffset);
                break;
            }
            case 1: {
                AbstractTuner.getModelPool().bandChoice.setValue(2);
                Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(2);
                AbstractTuner.getModelPool().combiBandChoice.setValue(2 + TunerConfiguration.combiBandChoiceOffset);
                break;
            }
            case 2: {
                int n = SysConst.getSysConst(52);
                if (n == 6 || n == 3) {
                    if (Utilities.getSysApp().getModelBank().sdarsAvailableChoice.getValue() == 1) {
                        AbstractTuner.getModelPool().bandChoice.setValue(7);
                        Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(7);
                        AbstractTuner.getModelPool().combiBandChoice.setValue(7 + TunerConfiguration.combiBandChoiceOffset);
                        break;
                    }
                    AbstractTuner.getModelPool().bandChoice.setValue(1);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(1);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(1 + TunerConfiguration.combiBandChoiceOffset);
                    break;
                }
                if (AbstractTuner.getModelPool().lwAvailableChoice.getValue() == 1) {
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(3);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(3 + TunerConfiguration.combiBandChoiceOffset);
                    AbstractTuner.getModelPool().bandChoice.setValue(3);
                    break;
                }
                if (AbstractTuner.getModelPool().dabAvailableChoice.getValue() == 1) {
                    AbstractTuner.getModelPool().bandChoice.setValue(5);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(5);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(5 + TunerConfiguration.combiBandChoiceOffset);
                    break;
                }
                AbstractTuner.getModelPool().bandChoice.setValue(1);
                Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(1);
                AbstractTuner.getModelPool().combiBandChoice.setValue(1 + TunerConfiguration.combiBandChoiceOffset);
                break;
            }
            case 3: {
                if (AbstractTuner.getModelPool().dabAvailableChoice.getValue() == 1) {
                    AbstractTuner.getModelPool().bandChoice.setValue(5);
                    Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(5);
                    AbstractTuner.getModelPool().combiBandChoice.setValue(5 + TunerConfiguration.combiBandChoiceOffset);
                    break;
                }
                AbstractTuner.getModelPool().bandChoice.setValue(1);
                Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(1);
                AbstractTuner.getModelPool().combiBandChoice.setValue(1 + TunerConfiguration.combiBandChoiceOffset);
                break;
            }
            case 7:
            default: {
                AbstractTuner.getModelPool().bandChoice.setValue(1);
                Utilities.getSysApp().getModelBank().tunerTitleBandChoice.setValue(1);
                AbstractTuner.getModelPool().combiBandChoice.setValue(1 + TunerConfiguration.combiBandChoiceOffset);
            }
        }
        TunerProxyManager tunerProxyManager = TunerProxyManager.getInstance();
        tunerProxyManager.getDABTuner().getGUIHandler().flushModelGroup();
        tunerProxyManager.getAmFmTuner().getGUIHandler().flushModelGroup();
        tunerProxyManager.getSDARSTuner().getGUIHandler().flushModelGroup();
    }

    public void tunTmpBandChangeLeft() {
        TunerStatus.tmpScreenActive = false;
        AbstractTuner.logTunerHMI.log(10000000, 65746);
        AppTuner.getInstance().itemSelected(10006, AbstractTuner.getModelPool().bandChoice.getValue(), -1);
    }

    public void resetVolumeAdjustment() {
        this.backupComponent = -1;
    }

    public void tpMemoListEntered() {
        AbstractTuner.logTunerSM.log(10000000, 65747);
        TunerStatus.timReadOutActive = true;
    }

    public void tpMemoListLeft() {
        AbstractTuner.logTunerSM.log(10000000, 65748);
        TunerStatus.timReadOutActive = false;
        TunerAudioMgmt.getInstance().restoreEntertainmentAudio();
    }

    public void advisoryCanceled() {
        TunerProxyManager.getInstance().getSDARSTuner().getAdvisoryHandler().requestAdvisory(0);
        TunerProxyManager.getInstance().getSDARSTuner().getAdvisoryHandler().finishAdvisoryTransaction();
    }

    public void setCombiEnterByMode(boolean bl) {
        AbstractTuner.logTunerSM.log(10000000, "setCombiEnterByMode: %1", bl);
        this.combiEnterByMode = bl;
    }
}

