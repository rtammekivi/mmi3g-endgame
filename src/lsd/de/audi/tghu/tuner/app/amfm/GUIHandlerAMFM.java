/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.amfm;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.tuner.app.AbstractListHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.StationListHandler;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import de.audi.tghu.tuner.ifc.ITunerAMFMGUIHandler;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Comparator;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.amfmtuner.RadioText;
import org.dsi.ifc.amfmtuner.Station;
import org.dsi.ifc.amfmtuner.WavebandInfo;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.tghu.tuner.ifc.ISimpleTuner;

public class GUIHandlerAMFM
extends AbstractTuner
implements ITunerAMFMGUIHandler,
TimerListener {
    private FunctionWheelHandler fmWheel;
    private FunctionWheelHandler amWheel;
    private FunctionWheelHandler lwWheel;
    private WavebandInfo fmInfo = new WavebandInfo(1, 87500L, 108000L, 100L, 1000L);
    private WavebandInfo mwInfo = new WavebandInfo(3, 531L, 1620L, 9L, 1000L);
    private WavebandInfo lwInfo = new WavebandInfo(4, 153L, 282L, 3L, 1000L);
    private boolean stationDisplayModeOverrideByScan = false;
    private int bestLWFrequency = 0;
    private int bestMWFrequency = 1;
    private int scanningSteps = -1;
    long tmpFrequency = -1L;
    boolean blockDuringManualTune = false;
    boolean blockUpdates = false;
    private boolean blockPTYUpdate = false;
    private boolean resortlist = false;
    StationListHandler stationListHandler;
    private Timer radioTextTimer;
    private Timer timerFMListBlock;
    private Timer timerPTYBlock;
    private Timer manTuneTimer;
    boolean stationDisplayModeVar = true;
    private ModelGroup amfmModelGroup = new ModelGroup();

    GUIHandlerAMFM() {
        this.stationListHandler = new StationListHandler(this);
        this.stationListHandler.init();
        AbstractTuner.getModelPool().fmStationBufferedFolderList.setListListener(this);
        AbstractTuner.getModelPool().mwStationList.setListListener(this);
        AbstractTuner.getModelPool().lwStationList.setListListener(this);
        AbstractTuner.getModelPool().swStationList.setListListener(this);
        AbstractTuner.getModelPool().tunSetupFMFilterDeactivateChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().funcFMTextChoice.setStatus(0);
        AbstractTuner.getModelPool().funcFMTextChoice.setValue(1);
        AbstractTuner.getModelPool().tunMemLoadModeChoice.setValue(0);
        AbstractTuner.getModelPool().tunSetupFMStationTraceChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupFMStationNameChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupFMStationSortChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupFMLocalStationsChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().receptionPreferenceChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupHDStatusChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupHDStationInfoChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().regionalChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().showLastStationsChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().taActiveChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().amTaActiveChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().funcFMAMStoreButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcFMManRange.setRangeListener(this);
        AbstractTuner.getModelPool().funcAMManRange.setRangeListener(this);
        AbstractTuner.getModelPool().funcTextButton.setButtonListener(this);
        AbstractTuner.getModelPool().taStationLabel.setText("");
        AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice.setChoiceListener(this);
        this.stationListHandler.initStationList(1);
        this.stationListHandler.initStationList(2);
        this.stationListHandler.initStationList(3);
        this.amfmModelGroup.add(AbstractTuner.getModelPool().fmStationBufferedFolderList);
        this.amfmModelGroup.add(AbstractTuner.getModelPool().mwStationList);
        this.amfmModelGroup.add(AbstractTuner.getModelPool().lwStationList);
        this.amfmModelGroup.add(AbstractTuner.getModelPool().stationNameLabel);
        this.amfmModelGroup.add(AbstractTuner.getModelPool().frequencyLabel);
        this.amfmModelGroup.add(AbstractTuner.getModelPool().frequencyUnitLabel);
        ((LabelModelApp)((Object)this.getModel(10169))).setStatus(Utilities.isNAR() ? 1 : 0);
        AbstractTuner.getBandState().addToBandList(1);
        this.fmWheel = new FunctionWheelHandler();
        this.amWheel = new FunctionWheelHandler();
        this.lwWheel = new FunctionWheelHandler();
    }

    public void cancelFMListBlockTimer() {
        if (this.timerFMListBlock != null) {
            this.timerFMListBlock.cancel();
        }
    }

    public void flushModelGroup() {
        this.amfmModelGroup.flush();
    }

    public void cancelTimer(Timer timer) {
    }

    public void scan(int n) {
        int n2 = AbstractTuner.getBandState().getActiveTuner();
        switch (n) {
            case 1: {
                AbstractTuner.getModelPool().scanModeButton.setPressed(true);
                AbstractTuner.getModelPool().tunMainMenuScanChoice.setStatus(0);
                if (n2 == 1) {
                    this.blockList();
                    if (AbstractTuner.getModelPool().tunSetupFMStationNameChoice.getValue() == 0) {
                        ((GUIHandlerAMFM)TunerProxyManager.getInstance().getAmFmTuner().getGUIHandler()).switchStationNameDisplayMode(1);
                        this.stationDisplayModeOverrideByScan = true;
                    }
                    this.scanningSteps = AbstractTuner.getModelPool().fmStationBufferedFolderList.getLength();
                    TunerStatus.startingScanFrequency = AMFMTuner.getActiveStation().frequency;
                    TunerStatus.startingScanFrequencyLeft = false;
                    this.stationListHandler.handleHkNextPrev(false, false);
                    break;
                }
                if (!(n2 != 3 && n2 != 2)) {
                    if (this.stationDisplayModeOverrideByScan) {
                        this.switchStationNameDisplayMode(0);
                        this.stationDisplayModeOverrideByScan = false;
                    }
                    TunerStatus.startingScanFrequency = AMFMTuner.getActiveStation().frequency;
                    AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice.setValue(1);
                    AMFMTuner.getInstance().seekStation(1);
                    AbstractTuner.getModelPool().amDoubleTunerChoice.setValue(0);
                    AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
                }
                break;
            }
            case 0: {
                AMFMTuner.getInstance().abortSeek();
                AbstractTuner.getModelPool().scanModeButton.setPressed(false);
                ((GUIHandlerAMFM)AMFMTuner.getInstance().getGUIHandler()).unblockList(false);
                this.setScanModeModels(true);
                AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice.setValue(0);
                AbstractTuner.getModelPool().tunMainMenuScanChoice.setStatus(1);
                AbstractTuner.getModelPool().amDoubleTunerChoice.setValue(1);
                switch (AbstractTuner.getBandState().getActiveTuner()) {
                    case 2: {
                        if (!TunerStatus.scanModeIsActive) {
                            this.stationListHandler.highlightStation(AMFMTuner.getActiveStationMW(), AbstractTuner.getModelPool().mwStationList, false);
                        }
                        break;
                    }
                    case 3: {
                        if (!TunerStatus.scanModeIsActive) {
                            this.stationListHandler.highlightStation(AMFMTuner.getActiveStationLW(), AbstractTuner.getModelPool().lwStationList, false);
                        }
                        break;
                    }
                    default:
                }
                Utilities.getSysApp().getModelBank().tunerTitleScanChoice.setValue(0);
                this.flushModelGroup();
                this.setScanModeModels(false);
                break;
            }
            default: {
                if (n2 == 1) {
                    if (Utilities.isNAR()) {
                        ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).handleHkNextPrev(false, false);
                        break;
                    }
                    if (--this.scanningSteps > 0) {
                        ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).handleHkNextPrev(false, false);
                        break;
                    }
                    AppTuner.getInstance().setScanMode(false);
                    this.scanningSteps = 0;
                    break;
                }
                if (AMFMTuner.getActiveStation().frequency == TunerStatus.startingScanFrequency) {
                    AppTuner.getInstance().setScanMode(false);
                    break;
                }
                AMFMTuner.getInstance().seekStation(1);
            }
        }
    }

    public void setWavebandInfo(WavebandInfo[] wavebandInfoArray) {
        block5: for (int i = 0; i < wavebandInfoArray.length; ++i) {
            switch (wavebandInfoArray[i].waveband) {
                case 1: {
                    this.fmInfo = wavebandInfoArray[i];
                    this.fmWheel.setBounds(this.fmInfo.upperLimit, this.fmInfo.lowerLimit);
                    this.fmWheel.setWaveband(1);
                    continue block5;
                }
                case 3: {
                    this.mwInfo = wavebandInfoArray[i];
                    this.amWheel.setBounds(this.mwInfo.upperLimit, this.mwInfo.lowerLimit);
                    this.amWheel.setWaveband(3);
                    continue block5;
                }
                case 4: {
                    this.lwInfo = wavebandInfoArray[i];
                    this.lwWheel.setBounds(this.lwInfo.upperLimit, this.lwInfo.lowerLimit);
                    this.lwWheel.setWaveband(4);
                    continue block5;
                }
            }
        }
    }

    public void decrement(int n, int n2) {
        switch (n) {
            case 10046: {
                this.restartManTuneTimer();
                this.fmWheel.decrement((int)((long)n2 * this.fmInfo.stepWidth));
                break;
            }
            case 10033: {
                this.restartManTuneTimer();
                if (AbstractTuner.getBandState().getActiveTuner() == 2) {
                    this.amWheel.decrement((int)((long)n2 * this.mwInfo.stepWidth));
                    break;
                }
                if (AbstractTuner.getBandState().getActiveTuner() == 3) {
                    this.lwWheel.decrement((int)((long)n2 * this.lwInfo.stepWidth));
                }
                break;
            }
            default:
        }
        this.flushModelGroup();
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.radioTextTimer)) {
            if (AbstractTuner.getModelPool().funcFMTextChoice.getStatus() == 0) {
                AbstractTuner.getModelPool().funcFMTextChoice.setValue(-2);
                AbstractTuner.getModelPool().funcFMTextChoice.setStatus(1);
            }
        } else if (timer.equals(this.manTuneTimer)) {
            this.blockDuringManualTune = false;
            TunerProxyManager.getInstance().getSDSHandler().updateTEFContent();
        } else if (timer.equals(this.timerPTYBlock)) {
            this.setBlockPTYUpdate(false);
        } else if (timer.equals(this.timerFMListBlock)) {
            if (TunerStatus.scanModeIsActive) {
                AbstractTuner.logTunerHMI.log(1000000, 65749);
                this.timerFMListBlock.restart();
            } else if (TunerProxyManager.getInstance().getSDSHandler().isSDSSessionActive()) {
                AbstractTuner.logTunerHMI.log(1000000, 65750);
                this.timerFMListBlock.restart();
            } else if (TunerProxyManager.getInstance().getAmFmTuner().getSelectStatus() == 1) {
                this.timerFMListBlock.restart();
            } else {
                this.blockUpdates = false;
                this.stationListHandler.unblockList(false);
            }
        }
    }

    public IStationListHandler getStationListHandler() {
        return this.stationListHandler;
    }

    public void increment(int n, int n2) {
        switch (n) {
            case 10046: {
                this.fmWheel.increment((int)((long)n2 * this.fmInfo.stepWidth));
                this.restartManTuneTimer();
                break;
            }
            case 10033: {
                if (AbstractTuner.getBandState().getActiveTuner() == 2) {
                    this.amWheel.increment((int)((long)n2 * this.mwInfo.stepWidth));
                } else if (AbstractTuner.getBandState().getActiveTuner() == 3) {
                    this.lwWheel.increment((int)((long)n2 * this.lwInfo.stepWidth));
                }
                this.restartManTuneTimer();
                break;
            }
            default:
        }
        this.flushModelGroup();
    }

    public boolean isInitialized() {
        return true;
    }

    public void itemFocused(int n, int n2, int n3) {
        if (n == 10152 && !TunerStatus.funcWheelActive && !TunerStatus.scanModeIsActive) {
            AbstractTuner.logTunerHMI.log(100000000, 65751, (long)n2);
            if (!this.resortlist) {
                if (n2 == AbstractTuner.getModelPool().fmStationBufferedFolderList.getSelected()) {
                    this.unblockList(false);
                } else {
                    this.blockList();
                }
            } else {
                this.resortlist = false;
            }
        }
    }

    public void itemLongSelected(int n, int n2) {
        AbstractTuner.logTunerHMI.log(10000000, 65752, (long)n, (long)n2);
        switch (n) {
            case 10152: {
                AbstractTuner.getModelPool().fmStationBufferedFolderList.fireEvent(0);
                AbstractTuner.ap.memoryListEntered();
                break;
            }
            case 10066: {
                AbstractTuner.getModelPool().mwStationList.fireEvent(0);
                AbstractTuner.ap.memoryListEntered();
                break;
            }
            case 10063: {
                AbstractTuner.getModelPool().lwStationList.fireEvent(0);
                AbstractTuner.ap.memoryListEntered();
                break;
            }
            case 10093: {
                AbstractTuner.getModelPool().swStationList.fireEvent(0);
                AbstractTuner.ap.memoryListEntered();
                break;
            }
            default: {
                return;
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        AbstractTuner.logTunerHMI.log(10000000, 65753, (long)n);
        if (AbstractTuner.timerLongPress != null) {
            AbstractTuner.timerLongPress.cancel();
        }
    }

    public void itemSelected(final int n, final int value, final int n2) {
        AbstractTuner.logTunerHMI.log(100000000, 65754, n, value);
        switch (n) {
            case 10152: {
                this.blockList();
                if (n2 == 1) {
                    AbstractTuner.logTunerHMI.log(1000000, "itemSelectedAMFM, -> setting combiStationListCursorChoice ");
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                }
                TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                if (TunerStatus.seekActive) {
                    AMFMTuner.getInstance().abortSeek();
                }
                final Station station = (Station)((ObjectListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell(value, 12)).value;
                final int value2 = ((IntegerListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell(value, 16)).getValue();
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                AbstractTuner.getStorage().storeLastStation(station);
                this.setActiveStationValues(station, value);
                AMFMTuner.setActiveStation(station);
                AMFMTuner.setActiveStationFM(station);
                this.stationListHandler.getContentModel().removeHint(4);
                this.stationListHandler.setSelectedInContentModel(value);
                this.stationListHandler.getContentModel().addHint(4);
                AMFMTuner.getHDStatusHandlerFM().getAddStInfo().programPlaying = (short)value2;
                if (AbstractTuner.getBandState().getActiveTuner() == 1) {
                    AbstractTuner.getMemoryState().highlightInMemoryList(station, true);
                }
                this.resetRadioText();
                this.flushModelGroup();
                if (n2 != 1) {
                    AppTuner.getInstance().startListLongPessTimer(n, value);
                }
                AMFMTuner.getInstance().tuneStation(station.frequency, station.pi, value2);
                break;
            }
            case 10066: {
                TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                if (TunerStatus.taVolumeAdjustmentActive) {
                    Utilities.getHMIService().fireSMEvent(0, 100013);
                }
                if (TunerStatus.seekActive) {
                    AMFMTuner.getInstance().abortSeek();
                }
                if (n2 == 1) {
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                }
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                else if (n2 != 1) {
                    AppTuner.getInstance().startListLongPessTimer(n, value);
                }
                final Station station2 = (Station)((ObjectListCell)AbstractTuner.getModelPool().mwStationList.getCell(value, 3)).value;
                AbstractTuner.getStorage().storeLastStation(station2);
                AbstractTuner.getModelPool().mwStationList.removeHint(4);
                AbstractTuner.getModelPool().mwStationList.setSelected(value);
                AbstractTuner.getModelPool().mwStationList.addHint(4);
                this.setActiveStationValues(station2, value);
                AMFMTuner.setActiveStation(station2);
                AMFMTuner.setActiveStationMW(station2);
                AbstractTuner.getMemoryState().highlightInMemoryList(station2, true);
                this.flushModelGroup();
                AMFMTuner.getInstance().tuneStation(station2.frequency, 0, 1);
                break;
            }
            case 10063: {
                TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                if (TunerStatus.taVolumeAdjustmentActive) {
                    Utilities.getHMIService().fireSMEvent(0, 100013);
                }
                if (TunerStatus.seekActive) {
                    AMFMTuner.getInstance().abortSeek();
                }
                if (n2 == 1) {
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                }
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                else if (n2 != 1) {
                    AppTuner.getInstance().startListLongPessTimer(n, value);
                }
                final Station station3 = (Station)((ObjectListCell)AbstractTuner.getModelPool().lwStationList.getCell(value, 3)).value;
                AbstractTuner.getStorage().storeLastStation(station3);
                AbstractTuner.getModelPool().lwStationList.setSelected(value);
                this.setActiveStationValues(station3, value);
                AMFMTuner.setActiveStation(station3);
                AMFMTuner.setActiveStationLW(station3);
                AbstractTuner.getMemoryState().highlightInMemoryList(station3, true);
                this.flushModelGroup();
                AMFMTuner.getInstance().tuneStation(station3.frequency, 0, 1);
                break;
            }
            case 10095: {
                AnnouncementHandler.getInstance().switchTrafficAnnouncements(value == 0);
                break;
            }
            case 10121: {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                    AbstractTuner.logTunerAmFmDSI.log(10000000, 65562);
                    break;
                }
                break;
            }
            case 10134: {
                this.unblockList(true);
                AbstractTuner.getModelPool().tunSetupFMStationSortChoice.setValue((value == 0) ? 0 : 1);
                this.stationListHandler.setSortAlgo((value == 0) ? 0 : 1);
                this.stationListHandler.sortStationList(this.stationListHandler.getContentModel(), true);
                this.stationListHandler.highlightStation(AMFMTuner.getActiveStationFM(), this.stationListHandler.getContentModel(), false);
                AbstractTuner.getTunerSetup().setStationSortChoice();
                this.amfmModelGroup.flush();
                break;
            }
            case 10135: {
                AMFMTuner.getInstance().switchAF(value == 0);
                break;
            }
            case 10167: {
                AMFMTuner.getInstance().switchHD(value == 0);
                AbstractTuner.getModelPool().tunSetupHDStatusChoice.setValue(value);
                AbstractTuner.getStorage().storeAMFMSetup();
                break;
            }
            case 10168: {
                TunerStatus.hdInfo = (value == 0);
                AbstractTuner.getModelPool().tunSetupHDStationInfoChoice.setValue(value);
                AbstractTuner.getStorage().storeAMFMSetup();
                break;
            }
            case 10004: {
                this.itemSelected(10095, value, n2);
                break;
            }
            case 10070: {
                AMFMTuner.getInstance().switchReg((value == 0) ? 1 : 0);
                break;
            }
            case 10133: {
                AbstractTuner.getTunerSetup().switchStationDisplayMode(value);
                break;
            }
            case 10132: {
                AMFMTuner.getInstance().switchReg((value == 0) ? 1 : 0);
                break;
            }
            default: {
                return;
            }
        }
    }

    public void keyPressed(int n) {
        switch (n) {
            case 10046: {
                AppTuner.getInstance().stopActiveActions();
                if (AbstractTuner.getModelPool().funcFMManRange.getPressed()) {
                    this.stopManualTune();
                }
                else {
                    this.unblockList(true);
                    AbstractTuner.getModelPool().funcFMManRange.setPressed(true);
                }
                break;
            }
            case 10033: {
                AppTuner.getInstance().stopActiveActions();
                if (AbstractTuner.getModelPool().funcAMManRange.getPressed()) {
                    this.stopManualTune();
                }
                else {
                    AbstractTuner.getModelPool().funcAMManRange.setPressed(true);
                }
                break;
            }
            case 10071: {
                try {
                    this.stopManualTune();
                    if (TunerStatus.scanModeIsActive) {
                        AppTuner.getInstance().setScanMode(false);
                        AbstractTuner.logTunerAmFmDSI.log(10000000, 65562);
                    }
                    else {
                        AppTuner.getInstance().setScanMode(true);
                        AbstractTuner.logTunerAmFmDSI.log(10000000, 65755);
                        AbstractTuner.getModelPool().scanModeButton.fireEvent(0);
                    }
                }
                catch (Exception exception) {
                    exception.printStackTrace();
                }
                break;
            }
            case 10092: {
                if (TunerStatus.seekActive) {
                    AMFMTuner.getInstance().abortSeek();
                }
                this.stopManualTune();
                AbstractTuner.getModelPool().storeStationButton.setPressed(true);
                break;
            }
            case 10067: {
                this.stopManualTune();
                AbstractTuner.getModelPool().nextStationButton.setPressed(true);
                break;
            }
            case 10068: {
                this.stopManualTune();
                AbstractTuner.getModelPool().previousStationButton.setPressed(true);
                break;
            }
            case 10060: {
                if (TunerStatus.seekActive) {
                    AMFMTuner.getInstance().abortSeek();
                }
                this.stopManualTune();
                AbstractTuner.getModelPool().functionAbortButton.setPressed(true);
                break;
            }
            default: {
                return;
            }
        }
    }

    public void keyReleased(int n) {
        switch (n) {
            case 10092: {
                AbstractTuner.getModelPool().storeStationButton.setPressed(false);
                break;
            }
            case 10067: {
                AbstractTuner.getModelPool().nextStationButton.setPressed(false);
                break;
            }
            case 10068: {
                AbstractTuner.getModelPool().previousStationButton.setPressed(false);
                break;
            }
            case 10060: {
                AbstractTuner.getModelPool().functionAbortButton.setPressed(false);
                break;
            }
            default: {
                return;
            }
        }
    }

    public void keyTyped(int n) {
        TunerModelBank tunerModelBank = AbstractTuner.getModelPool();
        switch (n) {
            case 10061: {
                this.handleHkNextPrev(false, true);
                break;
            }
            case 10062: {
                this.handleHkNextPrev(true, true);
                break;
            }
            case 10059: {
                AbstractTuner.logTunerHMI.log(10000000, 65756);
                tunerModelBank.funcTextButton.fireEvent(0);
                break;
            }
            case 10067: {
                this.unblockList(true);
                if (this.isNextHDAvailable(true)) {
                    this.stationListHandler.handleHkNextPrev(false, true);
                    break;
                }
                AMFMTuner.getInstance().seekStation(1);
                break;
            }
            case 10068: {
                this.unblockList(true);
                if (this.isNextHDAvailable(false)) {
                    this.stationListHandler.handleHkNextPrev(true, true);
                    break;
                }
                this.blockDuringManualTune = false;
                AMFMTuner.getInstance().seekStation(2);
                break;
            }
            case 10092: {
                tunerModelBank.storeStationButton.fireEvent(0);
                break;
            }
            case 10005: {
                AMFMTuner.getInstance().autostore(true);
                break;
            }
            case 10045: {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                tunerModelBank.funcFMAMStoreButton.fireEvent(0);
                break;
            }
            case 10090: {
                AMFMTuner.getInstance().autostore(false);
                tunerModelBank.tunAutostoreActiveChoice.setValue(0);
                tunerModelBank.storeCompleteChoice.setStatus(1);
                tunerModelBank.storeAbortButton.fireEvent(0);
                tunerModelBank.storeAbortButton.fireEvent(1);
                break;
            }
            case 10010: {
                tunerModelBank.clearLastStationsButton.fireEvent(0);
                break;
            }
            default: {
                return;
            }
        }
    }

    private boolean isNextHDAvailable(boolean bl) {
        if (AbstractTuner.getBandState().getActiveTuner() == 1) {
            return AMFMTuner.getHDStatusHandlerFM().isNextHDAvailable(bl);
        }
        return false;
    }

    public void setPowerState(int n) {
    }

    public void setRadioText(RadioText radioText) {
        if (TunerAudioMgmt.activeAnnouncement == 14 && AMFMTuner.getActiveStationFM().pi == radioText.pi) {
            radioText.text = radioText.text.trim();
            if (radioText.text.equals("")) {
                return;
            }
            TunerModelBank tunerModelBank = AbstractTuner.getModelPool();
            tunerModelBank.funcFMTextChoice.setValue(1);
            tunerModelBank.funcFMTextLabel.setText(radioText.text);
            tunerModelBank.funcFMTextChoice.setStatus(1);
        }
    }

    private boolean syncToActiveStation(Station station) {
        if (!Utilities.isNAR() && !station.rds) {
            AbstractTuner.logTunerAmFmDSI.log(10000000, "syncToActiveStation#System is not NAR and station has no RDS");
            station.name = Utilities.kHzToMHz(station.frequency) + " MHz";
        }
        ListModelApp listModelApp = this.stationListHandler.getContentModel();
        if (this.stationDisplayModeVar) {
            AbstractTuner.logTunerHMI.log(1000000, 65757, this.stationDisplayModeVar);
            if (Utilities.isNAR() && !station.rds) {
                AbstractTuner.logTunerHMI.log(10000000, "NAR System and Station has no RDS, sync to active station aborted");
                return false;
            }
            int n = this.stationListHandler.getIndexByStation(AbstractTuner.getModelPool().fmStationBufferedFolderList, 0, station);
            TextListCell textListCell;
            if (n != -1 && !(textListCell = (TextListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell(n, 5)).getText().equals(station.name) && !station.name.equals(Utilities.kHzToMHz(station.frequency))) {
                AbstractTuner.logTunerAmFmDSI.log(10000000, "syncToActiveStation#name list: %1, name station: %2", (Object)textListCell.getText(), (Object)station.name);
                listModelApp.setCell(n, 12, new ObjectListCell(station));
                textListCell.setText(station.name);
                listModelApp.setCell(n, 9, new IntegerListCell((int)station.frequency));
                listModelApp.setCell(n, 5, textListCell);
                if (!station.scrollingPS) {
                    AbstractTuner.logTunerAmFmDSI.log(100000, 65758);
                    return true;
                }
            }
        } else if (!station.scrollingPS && !station.name.trim().equals("") || !AMFMTuner.getActiveStationFM().rds && station.rds) {
            int n = this.stationListHandler.getIndexByStation(listModelApp, 0, station);
            if (n == -1 || n >= listModelApp.getLength()) {
                return false;
            }
            TextListCell textListCell = new TextListCell(station.name);
            listModelApp.setCell(n, 5, textListCell);
            listModelApp.setCell(n, 9, new IntegerListCell((int)station.frequency));
            listModelApp.setCell(n, 12, new ObjectListCell(station));
            return true;
        }
        return false;
    }

    private boolean checkWaveBandGUIDependency(Station station) {
        int n = AbstractTuner.getComponentIdByWaveband(station.waveband);
        if (n == AbstractTuner.getBandState().getActiveTuner()) {
            return true;
        }
        return false;
    }

    private void checkStationConsistency(Station station) {
        switch (station.waveband) {
            case 1:
                if (station.frequency < this.fmInfo.lowerLimit || station.frequency > this.fmInfo.upperLimit) {
                    if (station.frequency >= this.mwInfo.lowerLimit && station.frequency <= this.mwInfo.upperLimit) {
                        station.waveband = 3;
                        break;
                    } else if (station.frequency >= this.lwInfo.lowerLimit && station.frequency <= this.lwInfo.upperLimit) {
                        station.waveband = 4;
                        break;
                    }
                }
                break;
            case 3:
                if (station.frequency < this.mwInfo.lowerLimit || station.frequency > this.mwInfo.upperLimit) {
                    if (station.frequency >= this.fmInfo.lowerLimit && station.frequency <= this.fmInfo.upperLimit) {
                        station.waveband = 1;
                        break;
                    } else if (station.frequency >= this.lwInfo.lowerLimit && station.frequency <= this.lwInfo.upperLimit) {
                        station.waveband = 4;
                        break;
                    }
                }
                break;
            case 4:
                if (AbstractTuner.getModelPool().mwAvailableChoice.getValue() == 1) {
                    if (station.frequency < this.lwInfo.lowerLimit || station.frequency > this.lwInfo.upperLimit) {
                        if (station.frequency >= this.mwInfo.lowerLimit && station.frequency <= this.mwInfo.upperLimit) {
                            station.waveband = 3;
                        } else if (station.frequency >= this.fmInfo.lowerLimit && station.frequency <= this.fmInfo.upperLimit) {
                            station.waveband = 1;
                        }
                    }
                } else {
                    station = AMFMTuner.getActiveStationFM();
                }
                break;
            default:
        }
    }

    private String getNameByFrequency(long l) {
        ListCell[] listCellArray = new ListCell[20];
        for (int i = 0; i < AbstractTuner.getModelPool().fmStationBufferedFolderList.getLength(); ++i) {
            AbstractTuner.getModelPool().fmStationBufferedFolderList.getRow(i, listCellArray);
            if ((long)((IntegerListCell)listCellArray[9]).getValue() == l) {
                return ((TextListCell)listCellArray[5]).getText();
            }
        }
        return "";
    }

    public void setSelectedStation(Station station) {
        this.resortlist = false;
        AbstractTuner.logTunerAmFmDSI.log(10000000, "setSelectedStation: %1", (Object)station);
        this.checkStationConsistency(station);
        if (!this.checkWaveBandGUIDependency(station)) {
            if (TunerStatus.diagnosisActive) {
                switch (station.waveband) {
                    case 1: {
                        AMFMTuner.setActiveStationFM(station);
                        AbstractTuner.getBandState().switchBand(1, false, false, true);
                        break;
                    }
                    case 3: {
                        AMFMTuner.setActiveStationMW(station);
                        AbstractTuner.getBandState().switchBand(2, false, false, true);
                        break;
                    }
                    case 4: {
                        AMFMTuner.setActiveStationLW(station);
                        AbstractTuner.getBandState().switchBand(3, false, false, true);
                        break;
                    }
                    default:
                }
                return;
            }
            AbstractTuner.logTunerMain.log(10000, 65760);
            return;
        }
        if ((station.waveband != 1 || station.frequency != AMFMTuner.getActiveStationFM().frequency || !station.rds || AMFMTuner.getActiveStationFM().rds) && this.blockUpdates) {
            AbstractTuner.logTunerHMI.log(10000000, 65761);
            this.stationListHandler.setBlockedStation(station);
            return;
        }
        this.stationListHandler.setBlockedStation(null);
        if (!TunerStatus.scanModeIsActive && !TunerStatus.seekActive) {
            AbstractTuner.getStorage().storeLastStation(station);
        }
        switch (station.waveband) {
            case 1: {
                int n;
                if (AbstractTuner.getModelPool().funcFMManRange.getPressed() && (n = this.stationListHandler.getIndexByIntValue(10152, 9, (int)station.frequency)) != -1) {
                    station = (Station)((ObjectListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell((int)n, (int)12)).value;
                }
                if (this.blockDuringManualTune && station.frequency != this.fmWheel.getPosition()) {
                    return;
                }
                if (AbstractListHandler.compareStation(station, AMFMTuner.getActiveStationFM())) {
                    AbstractTuner.logTunerAmFmDSI.log(100000000, 65762);
                    this.resortlist = this.syncToActiveStation(station);
                    if (this.resortlist) {
                        this.stationListHandler.sortFMStationList();
                    }
                } else {
                    if (!(Utilities.isNAR() || station.rds && !station.name.trim().equals(""))) {
                        station.name = this.getNameByFrequency(station.frequency);
                        if (station.name.equals("")) {
                            station.name = Utilities.kHzToMHz(station.frequency) + " MHz";
                        }
                    }
                    this.resetRadioText();
                }
                n = -1;
                if (!TunerStatus.seekActive) {
                    n = this.stationListHandler.highlightStation(station, this.stationListHandler.getContentModel(), false);
                }
                if (!this.blockPTYUpdate) {
                    int n3 = this.stationListHandler.getIndexByStation(this.stationListHandler.getContentModel(), 0, station);
                    int n2;
                    if (n3 != -1 && (n2 = ((IntegerListCell)this.stationListHandler.getContentModel().getCell(n3, 10)).getValue()) != station.ptyCode) {
                        this.stationListHandler.getContentModel().setCell(n3, 10, new IntegerListCell(station.ptyCode));
                    }
                }
                this.setActiveStationValues(station, n);
                AMFMTuner.setActiveStationFM(station);
                break;
            }
            case 3: {
                if (this.blockDuringManualTune && station.frequency != this.amWheel.getPosition()) {
                    return;
                }
                if (!TunerStatus.scanModeIsActive && !TunerStatus.seekActive) {
                    this.stationListHandler.highlightStation(station, AbstractTuner.getModelPool().mwStationList, false);
                }
                String string = String.valueOf(station.frequency);
                if (Utilities.isNAR()) {
                    if (station.name == null || station.name.length() == 0) {
                        station.name = string;
                    }
                } else {
                    station.name = string + " kHz";
                }
                this.setActiveStationValues(station, -1);
                AMFMTuner.setActiveStationMW(station);
                this.flushModelGroup();
                break;
            }
            case 4: {
                if (this.blockDuringManualTune && station.frequency != this.lwWheel.getPosition()) {
                    return;
                }
                if (!TunerStatus.scanModeIsActive && !TunerStatus.seekActive) {
                    this.stationListHandler.highlightStation(station, AbstractTuner.getModelPool().lwStationList, false);
                }
                String string = String.valueOf(station.frequency);
                station.name = string + " kHz";
                this.setActiveStationValues(station, -1);
                AMFMTuner.setActiveStationLW(station);
                this.flushModelGroup();
                break;
            }
            default: {
                return;
            }
        }
        if (AbstractTuner.getBandState().getActiveTuner() != 5 && AbstractTuner.getBandState().getActiveTuner() != 7) {
            if (TunerStatus.activeScreen == 10064 || TunerStatus.combiMemListActive) {
                AbstractTuner.getMemoryState().highlightInMemoryList(station, false);
            } else {
                AbstractTuner.getMemoryState().highlightInMemoryList(station, true);
            }
        }
    }

    public void setHDStationInfo(Station station, AdditionalStationInfo additionalStationInfo, boolean bl) {
        this.stationListHandler.setHDStationInfo(station, additionalStationInfo, bl);
    }

    public void setHDMode(boolean bl) {
        this.stationListHandler.switchHDMode(bl);
    }

    public void setRawAMList(final int[] array, final int n) {
        int n2;
        if (n == 4) {
            n2 = (int)AMFMTuner.getActiveStationLW().frequency;
            if (array.length > 0) {
                this.bestLWFrequency = array[0];
            }
        }
        else {
            n2 = (int)AMFMTuner.getActiveStationMW().frequency;
            if (array.length > 0) {
                this.bestMWFrequency = array[0];
            }
        }
        for (int i = 0; i < array.length; ++i) {
            if (array[i] == n2) {
                n2 = -1;
            }
        }
        final ArrayList list = new ArrayList(array.length + 1);
        for (int j = 1; j < array.length; ++j) {
            final Station station = new Station();
            station.frequency = array[j];
            if (Utilities.isNAR()) {
                station.name = array[j] + "";
            }
            else {
                station.name = array[j] + " kHz";
            }
            station.waveband = n;
            list.add(station);
        }
        if (n2 > 0) {
            this.tmpFrequency = n2;
            final Station station2 = new Station();
            station2.frequency = n2;
            if (Utilities.isNAR()) {
                station2.name = n2 + "";
            }
            else {
                station2.name = n2 + " kHz";
            }
            station2.waveband = n;
            list.add(station2);
        }
        final Station[] stationList = (Station[])(Object)list.toArray(new Station[0]);
        Arrays.sort(stationList, new AMSorter());
        this.setStationList(stationList);
    }

    public void setStationList(Station[] stationArray) {
        AbstractTuner.logTunerAmFmDSI.log(1000000, 65763);
        for (int i = 0; i < stationArray.length; ++i) {
            AbstractTuner.logTunerDd.log(100000000, 65764, (Object)stationArray[i]);
        }
        switch (stationArray[0].waveband) {
            case 1: {
                this.stationListHandler.setStationList(10152, stationArray);
                break;
            }
            case 3: {
                this.stationListHandler.setStationList(10066, stationArray);
                break;
            }
            case 4: {
                this.stationListHandler.setStationList(10063, stationArray);
                break;
            }
            default:
        }
    }

    public void startFMListBlockTimer() {
        if (this.timerFMListBlock == null) {
            this.timerFMListBlock = new Timer("FMListBlockTimer", 5, AbstractTuner.logTunerTimer, this, 5000L, true);
        }
        this.timerFMListBlock.restart();
    }

    public Station stopManualTune() {
        Station station = null;
        AbstractTuner.getModelPool().funcAMManRange.setPressed(false);
        AbstractTuner.getModelPool().funcFMManRange.setPressed(false);
        int n = AbstractTuner.getBandState().getActiveTuner();
        if (n == 1) {
            if (this.fmWheel.isTimerRunning()) {
                this.fmWheel.stopTimer();
                this.fmWheel.fireTimer(null);
            }
            station = new Station();
            station.frequency = this.fmWheel.getPosition();
            station.waveband = 1;
            AMFMTuner.setActiveStation(station);
        } else if (n == 2) {
            if (this.amWheel.isTimerRunning()) {
                this.amWheel.stopTimer();
                this.amWheel.fireTimer(null);
            }
            station = new Station();
            station.frequency = this.amWheel.getPosition();
            station.waveband = 3;
            AMFMTuner.setActiveStation(station);
        } else if (n == 3) {
            if (this.lwWheel.isTimerRunning()) {
                this.lwWheel.stopTimer();
                this.lwWheel.fireTimer(null);
            }
            station = new Station();
            station.frequency = this.lwWheel.getPosition();
            station.waveband = 4;
            AMFMTuner.setActiveStation(station);
        }
        if (this.manTuneTimer != null) {
            this.manTuneTimer.cancel();
        }
        this.blockDuringManualTune = false;
        return station;
    }

    private void handleHkNextPrev(boolean bl, boolean bl2) {
        if (TunerStatus.funcWheelActive) {
            int n = AbstractTuner.getBandState().getActiveTuner();
            if (n == 3 || n == 2) {
                if (bl) {
                    AMFMTuner.getInstance().seekStation(2);
                } else {
                    AMFMTuner.getInstance().seekStation(1);
                }
            } else {
                this.stationListHandler.handleHkNextPrev(bl, bl2);
            }
        } else {
            this.stationListHandler.handleHkNextPrev(bl, bl2);
        }
    }

    public synchronized void unblockList(boolean bl) {
        if (this.stationListHandler.isListBlocked()) {
            if (bl) {
                this.cancelFMListBlockTimer();
                this.blockUpdates = false;
                this.stationListHandler.unblockList(false);
            } else {
                this.startFMListBlockTimer();
            }
        }
    }

    public synchronized void blockList() {
        this.cancelFMListBlockTimer();
        this.stationListHandler.blockList();
        this.blockUpdates = true;
    }

    public void switchStationNameDisplayMode(int n) {
        switch (n) {
            case 0: {
                this.stationDisplayModeVar = true;
                TunerStatus.displayStationNames = true;
                if (StationListHandler.recordSetCellFM.getValue() == 3) {
                    StationListHandler.recordSetCellFM.setValue(2);
                }
                AbstractTuner.getMemoryState().disableStationNames(false);
                break;
            }
            case 1: {
                this.stationDisplayModeVar = false;
                TunerStatus.displayStationNames = true;
                if (StationListHandler.recordSetCellFM.getValue() == 3) {
                    StationListHandler.recordSetCellFM.setValue(2);
                }
                AbstractTuner.getMemoryState().disableStationNames(false);
                break;
            }
            case 2: {
                this.stationDisplayModeVar = false;
                TunerStatus.displayStationNames = false;
                StationListHandler.recordSetCellFM.setValue(3);
                AbstractTuner.getMemoryState().disableStationNames(true);
                break;
            }
            default: {
                return;
            }
        }
        if (Utilities.isNAR() && AbstractTuner.getBandState().getActiveTuner() == 1) {
            this.setActiveStationValues(AMFMTuner.getActiveStationFM(), -1);
        }
        AbstractTuner.getModelPool().tunSetupFMStationNameChoice.setValue(n);
    }

    public void resetRadioText() {
        AbstractTuner.getModelPool().funcFMTextChoice.setStatus(0);
        AbstractTuner.getModelPool().funcFMTextLabel.setText("");
        this.restartRadioTextTimer();
    }

    private void restartRadioTextTimer() {
        if (this.radioTextTimer == null) {
            this.radioTextTimer = new Timer(TunerConfiguration.getTimeIntervallRadioTextTimer(), true, this);
        }
        this.radioTextTimer.restart();
    }

    void restartManTuneTimer() {
        this.blockDuringManualTune = true;
        if (this.manTuneTimer == null) {
            this.manTuneTimer = new Timer(30000L, true, this);
        }
        this.manTuneTimer.restart();
    }

    public void setActiveStationValues(Station station, int n) {
        AbstractTuner.logTunerAmFmDSI.log(10000000, "GUIHandlerAMFM->setActiveStationValues: index %2, station %1", (Object)station, (long)n);
        if (station.frequency != AMFMTuner.getActiveStation().frequency && AbstractTuner.getModelPool().tunSetupFMStationTraceChoice.getValue() != 0 && !TunerStatus.scanModeIsActive && !TunerStatus.seekActive) {
            this.itemSelected(10135, 0, 0);
        }
        if (station.name == null) {
            station.name = Utilities.kHzToMHz(station.frequency) + "MHz";
        }
        station.name = station.name.trim();
        switch (station.waveband) {
            case 1: {
                this.fmWheel.setPosition((int)station.frequency);
                String string = Utilities.kHzToMHz(station.frequency);
                AbstractTuner.getModelPool().frequencyLabel.setText(string);
                AbstractTuner.getModelPool().frequencyUnitLabel.setText("MHz");
                if (Utilities.isNAR()) {
                    if (!TunerStatus.displayStationNames) {
                        AbstractTuner.getModelPool().frequenceNameLabel.setText("");
                    } else if (!station.name.equals("") && !station.name.equals(string)) {
                        AbstractTuner.getModelPool().frequenceNameLabel.setText(string + " ");
                    } else {
                        AbstractTuner.getModelPool().frequenceNameLabel.setText("");
                    }
                }
                if (n == -1 && !TunerStatus.seekActive) {
                    n = this.stationListHandler.getIndexByStation(this.stationListHandler.getContentModel(), 0, station);
                }
                if (this.stationDisplayModeVar || n == -1) {
                    if (station.name.equals("") || !station.rds && !station.hd || !TunerStatus.displayStationNames) {
                        if (Utilities.isNAR()) {
                            AbstractTuner.logTunerAmFmDSI.log(10000000, "!!!!overwrite name with %1", (Object)string);
                            station.name = string;
                        } else {
                            station.name = string + " MHz";
                        }
                    }
                    if (AbstractListHandler.compareStation(station, AMFMTuner.getActiveStation())) {
                        if (this.stationDisplayModeVar || !station.scrollingPS || !AMFMTuner.getActiveStation().rds && station.rds) {
                            AbstractTuner.getModelPool().stationNameLabel.setText(station.name);
                            AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #5 %1", (Object)AbstractTuner.getModelPool().stationNameLabel.getText());
                            if (AbstractTuner.getBandState().getActiveTuner() != 5 && AbstractTuner.getBandState().getActiveTuner() != 7) {
                                if (Utilities.isNAR()) {
                                    AbstractTuner.getModelPool().combiStationNameLabel.setText(Utilities.kHzToMHz(station.frequency));
                                    AbstractTuner.getModelPool().tunMemMoveCursorNarLabel.setText(AbstractTuner.getModelPool().combiStationNameLabel.getText());
                                }
                                else {
                                    AbstractTuner.getModelPool().combiStationNameLabel.setText(station.name);
                                }
                            }
                        }
                    }
                    else {
                        AbstractTuner.getModelPool().stationNameLabel.setText(station.name);
                        AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #1 %1", (Object)station.name);
                        if (AbstractTuner.getBandState().getActiveTuner() != 5 && AbstractTuner.getBandState().getActiveTuner() != 7) {
                            if (Utilities.isNAR()) {
                                AbstractTuner.getModelPool().combiStationNameLabel.setText(Utilities.kHzToMHz(station.frequency));
                                AbstractTuner.getModelPool().tunMemMoveCursorNarLabel.setText(AbstractTuner.getModelPool().combiStationNameLabel.getText());
                            }
                            else {
                                AbstractTuner.getModelPool().combiStationNameLabel.setText(station.name);
                            }
                        }
                    }
                }
                else {
                String string2 = this.stationListHandler.getStringValueByIndex(10152, 5, n);
                if (Utilities.isNAR() && (string2.trim().equals("") || !TunerStatus.displayStationNames)) {
                    string2 = string;
                }
                AbstractTuner.getModelPool().stationNameLabel.setText(string2);
                AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #6 %1", (Object)AbstractTuner.getModelPool().stationNameLabel.getText());
                if (AbstractTuner.getBandState().getActiveTuner() != 5 && AbstractTuner.getBandState().getActiveTuner() != 7) {
                    if (Utilities.isNAR()) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(Utilities.kHzToMHz(station.frequency));
                        AbstractTuner.getModelPool().tunMemMoveCursorNarLabel.setText(AbstractTuner.getModelPool().combiStationNameLabel.getText());
                    }
                    else {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(string2);
                    }
                }
                }
                break;
            }
            default: {
                if (station.waveband == 4) {
                    this.lwWheel.setPosition((int)station.frequency);
                } else {
                    this.amWheel.setPosition((int)station.frequency);
                }
                String string = Long.toString(station.frequency);
                AbstractTuner.getModelPool().frequencyLabel.setText(string);
                AbstractTuner.getModelPool().frequencyUnitLabel.setText("kHz");
                if (Utilities.isNAR()) {
                    AbstractTuner.getModelPool().stationNameLabel.setText(station.name);
                    AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #7 %1", (Object)AbstractTuner.getModelPool().stationNameLabel.getText());
                    if (AbstractTuner.getBandState().getActiveTuner() != 5 && AbstractTuner.getBandState().getActiveTuner() != 7) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(string);
                        AbstractTuner.getModelPool().tunMemMoveCursorNarLabel.setText(AbstractTuner.getModelPool().combiStationNameLabel.getText());
                    }
                }
                else {
                    AbstractTuner.getModelPool().stationNameLabel.setText(string + " kHz");
                    AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #8 %1", (Object)AbstractTuner.getModelPool().stationNameLabel.getText());
                    if (AbstractTuner.getBandState().getActiveTuner() != 5 && AbstractTuner.getBandState().getActiveTuner() != 7) {
                        AbstractTuner.getModelPool().combiStationNameLabel.setText(string + " kHz");
                    }
                }
            }
        }
    }

    public int getBestLWFrequency() {
        return this.bestLWFrequency;
    }

    public int getBestMWFrequency() {
        return this.bestMWFrequency;
    }

    public void occupyCommonModels() {
        this.amfmModelGroup.add(AbstractTuner.getModelPool().combiStationNameLabel);
    }

    public void setScanModeModels(boolean bl) {
        if (bl) {
            this.amfmModelGroup.add(AbstractTuner.getModelPool().tunMainMenuScanChoice);
            this.amfmModelGroup.add(Utilities.getSysApp().getModelBank().tunerTitleScanChoice);
            this.amfmModelGroup.add(AbstractTuner.getModelPool().amDoubleTunerChoice);
            this.amfmModelGroup.add(AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice);
        } else {
            this.amfmModelGroup.remove(AbstractTuner.getModelPool().tunMainMenuScanChoice);
            this.amfmModelGroup.remove(Utilities.getSysApp().getModelBank().tunerTitleScanChoice);
            this.amfmModelGroup.add(AbstractTuner.getModelPool().amDoubleTunerChoice);
            this.amfmModelGroup.add(AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice);
        }
    }

    public void releaseCommonModels() {
        this.amfmModelGroup.remove(AbstractTuner.getModelPool().combiStationNameLabel);
    }

    public boolean isBlockPTYUpdate() {
        return this.blockPTYUpdate;
    }

    public void setBlockPTYUpdate(boolean bl) {
        this.blockPTYUpdate = bl;
        if (this.timerPTYBlock == null) {
            this.timerPTYBlock = new Timer("PTYBlock", 5000L, true, this);
        }
        this.timerPTYBlock.restart();
    }

    public boolean isStationDisplayModeVar() {
        return this.stationDisplayModeVar;
    }

    private static class AMSorter
    implements Comparator {
        private AMSorter() {
        }

        public int compare(Object object, Object object2) {
            long l = ((Station)object).frequency;
            long l2 = ((Station)object2).frequency;
            if (l < l2) {
                return -1;
            }
            if (l > l2) {
                return 1;
            }
            return 0;
        }
    }

    private static class FunctionWheelHandler
    implements TimerListener {
        private String label;
        private Timer myTimer;
        private int waveband;
        private long lower;
        private long position;
        private long result;
        private long upper;

        private FunctionWheelHandler() {
        }

        public void cancelTimer(Timer timer) {
            this.myTimer = null;
        }

        public boolean isTimerRunning() {
            if (this.myTimer != null) {
                return this.myTimer.isRunning();
            }
            return false;
        }

        public void fireTimer(Timer timer) {
            AMFMTuner.getInstance().tuneStation(this.result, 0, 1);
            if (AbstractTuner.getBandState().getComponentByFrequency((int)this.result) == 1) {
                AMFMTuner.getHDStatusHandlerFM().resetHD();
            } else {
                AMFMTuner.getHDStatusHandlerAM().resetHD();
            }
        }

        void decrement(int n) {
            this.result = this.position - (long)n;
            if (this.result < this.lower) {
                this.result = this.upper;
            }
            this.position = this.result;
            this.setResultName(this.result);
            this.triggerTimer();
        }

        void increment(int n) {
            this.result = this.position + (long)n;
            if (this.result > this.upper) {
                this.result = this.lower;
            }
            this.position = this.result;
            this.setResultName(this.result);
            this.triggerTimer();
        }

        void setBounds(long l, long l2) {
            this.upper = l;
            this.lower = l2;
        }

        void setPosition(int n) {
            this.position = n;
        }

        void setWaveband(int n) {
            this.waveband = n;
        }

        void stopTimer() {
            if (this.myTimer != null) {
                this.myTimer.cancel();
            }
        }

        private void triggerTimer() {
            if (this.myTimer == null) {
                this.myTimer = new Timer("FuncWheelTimer" + this.waveband, 5, AbstractTuner.logTunerTimer, this, 100L, true);
                this.myTimer.start();
            } else {
                this.myTimer.restart();
            }
        }

        private void setResultName(final long n) {
            if (this.waveband == 1) {
                this.label = Utilities.kHzToMHz(this.result);
                AbstractTuner.getModelPool().frequencyLabel.setText(this.label);
                if (Utilities.isNAR()) {
                    AbstractTuner.getModelPool().combiStationNameLabel.setText(this.label);
                    AbstractTuner.getModelPool().frequenceNameLabel.setText("");
                    if (TunerStatus.displayStationNames) {
                        final int indexByIntValue = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getIndexByIntValue(10152, 9, (int)this.result);
                        if (indexByIntValue != -1) {
                            AbstractTuner.getModelPool().stationNameLabel.setText(((TextListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell(indexByIntValue, 5)).getText());
                            AbstractTuner.getModelPool().frequenceNameLabel.setText(this.label + " ");
                            AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #2 %1", AbstractTuner.getModelPool().stationNameLabel.getText());
                        }
                        else {
                            AbstractTuner.getModelPool().stationNameLabel.setText(this.label);
                            AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #3 %1", AbstractTuner.getModelPool().stationNameLabel.getText());
                        }
                    }
                    else {
                        AbstractTuner.getModelPool().stationNameLabel.setText(this.label);
                        AbstractTuner.logTunerHMI.log(100000000, "stationNameLabel.setText: #4 %1", AbstractTuner.getModelPool().stationNameLabel.getText());
                    }
                }
                else {
                    String s;
                    final int indexByIntValue2 = ((StationListHandler)AMFMTuner.getInstance().getGUIHandler().getStationListHandler()).getIndexByIntValue(10152, 9, (int)this.result);
                    if (indexByIntValue2 != -1) {
                        s = ((TextListCell)AbstractTuner.getModelPool().fmStationBufferedFolderList.getCell(indexByIntValue2, 5)).getText();
                    }
                    else {
                        s = this.label + " MHz";
                    }
                    AbstractTuner.getModelPool().stationNameLabel.setText(s);
                    AbstractTuner.getModelPool().combiStationNameLabel.setText(s);
                    AbstractTuner.getModelPool().frequenceNameLabel.setText("");
                }
            }
            else {
                final String string = Long.toString(this.result);
                AbstractTuner.getModelPool().frequencyLabel.setText(string);
                if (Utilities.isNAR()) {
                    AbstractTuner.getModelPool().stationNameLabel.setText(string);
                    AbstractTuner.getModelPool().combiStationNameLabel.setText(string);
                }
                else {
                    AbstractTuner.getModelPool().stationNameLabel.setText(this.result + " kHz");
                    AbstractTuner.getModelPool().combiStationNameLabel.setText(this.result + " kHz");
                }
            }
        }

        public long getPosition() {
            return this.position;
        }
    }
}

