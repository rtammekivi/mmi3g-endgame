/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.dab;

import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.log.LogChannel;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.atip.util.SimpleIntIntMap;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.AnnouncementHandler;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.dab.DABDataServiceHandler;
import de.audi.tghu.tuner.app.dab.DABStationListHandler;
import de.audi.tghu.tuner.app.dab.DABTuner;
import de.audi.tghu.tuner.ifc.IDABTuner;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import de.audi.tghu.tuner.ifc.ITunerDABGUIHandler;
import org.dsi.ifc.dabtuner.ComponentInfo;
import org.dsi.ifc.dabtuner.EnsembleInfo;
import org.dsi.ifc.dabtuner.ServiceInfo;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;

public class GUIHandlerDAB
extends AbstractTuner
implements ITunerDABGUIHandler,
TimerListener {
    private DABTuner dabTuner;
    private DABDataServiceHandler dabDataHandler;
    private DABStationListHandler dabListHandler;
    private Timer timerDABListBlock;
    private LogChannel logDABGUI = Utilities.getLogChannel("App.Tuner.DAB.GUI");
    private boolean initialized = false;
    private int focusedIndex = -1;
    private ModelGroup dabModelGroup = new ModelGroup();

    GUIHandlerDAB(IDABTuner iDABTuner) {
        this.dabTuner = (DABTuner)iDABTuner;
        AbstractTuner.getModelPool().dabStationBufferedFolderList.setListListener(this);
        AbstractTuner.getModelPool().combiDABStationBufferedFolderList.setListListener(this);
        AbstractTuner.getModelPool().tunSetupDABStationTraceChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupDABLBandChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().funcDABTextButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcDABScanButton.setButtonListener(this);
        AbstractTuner.getModelPool().dabStationNameLabel.setText("");
        AbstractTuner.getModelPool().funcDABNextButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcDABPreviousButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcDABStoreButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcDABInfoButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcDABInfoAbortButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcDABInfoServiceList.setListListener(this);
        AbstractTuner.getModelPool().tunSetupAnnouncementChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().dabEnsembleNameLabel.setText("");
        AbstractTuner.getModelPool().funcDABInfoListProgressChoice.setValue(1);
        AbstractTuner.getModelPool().funcDABInfoListProgressChoice.setStatus(0);
        AbstractTuner.getModelPool().funcDABInfoServiceList.setStatus(0);
        this.dabModelGroup.add(AbstractTuner.getModelPool().dabStationNameLabel);
        this.dabModelGroup.add(AbstractTuner.getModelPool().combiDABStationBufferedFolderList);
        this.dabModelGroup.add(AbstractTuner.getModelPool().dabEnsembleNameLabel);
        this.dabModelGroup.add(AbstractTuner.getModelPool().dabStationBufferedFolderList);
        this.dabListHandler = new DABStationListHandler(this.dabTuner, this);
    }

    public void flushModelGroup() {
        this.dabModelGroup.flush();
    }

    public void itemFocused(int n, int n2, int n3) {
        if (n == 10024 && !TunerStatus.scanModeIsActive) {
            this.focusedIndex = n2;
            AbstractTuner.logTunerHMI.log(10000000, 65926, (long)n2);
            int n4 = AbstractTuner.getModelPool().dabStationBufferedFolderList.getSelected();
            if (n4 != -1) {
                if (n2 == n4) {
                    if (this.dabListHandler.isListBlocked()) {
                        this.startDABListBlockTimer();
                    }
                } else {
                    this.dabListHandler.blockList();
                }
            } else {
                this.dabListHandler.unblockList(false);
            }
        }
    }

    private void persistEnsStates() {
        SimpleIntIntMap simpleIntIntMap = AbstractTuner.getModelPool().dabStationBufferedFolderList.getFolderStates();
        AbstractTuner.getStorage().storeDABLM(simpleIntIntMap);
    }

    public void scan(int n) {
        switch (n) {
            case 1: {
                AbstractTuner.getModelPool().funcDABScanButton.setPressed(true);
                this.dabListHandler.blockList();
                TunerProxyManager.getInstance().getDABTuner().selectNextService(1, false, false);
                break;
            }
            case 0: {
                AbstractTuner.getModelPool().funcDABScanButton.setPressed(false);
                AbstractTuner.getModelPool().amDoubleTunerChoice.setValue(1);
                AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice.setValue(0);
                AbstractTuner.getModelPool().tunMainMenuScanChoice.setStatus(1);
                Utilities.getSysApp().getModelBank().tunerTitleScanChoice.setValue(0);
                break;
            }
            default: {
                this.dabTuner.selectNextService(1, false, false);
            }
        }
    }

    public void itemSelected(int n, int n2, int n3) {
        AbstractTuner.logTunerHMI.log(10000000, 65927, (long)n);
        switch (n) {
            case 10015: {
                AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
            }
            case 10024: {
                if (TunerStatus.taVolumeAdjustmentActive) {
                    Utilities.getHMIService().fireSMEvent(0, 100013);
                }
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                this.dabListHandler.itemSelected(n, n2, n3);
                break;
            }
            case 10130: {
                this.dabTuner.switchLinking(n2 == 0 ? 3 : 1);
                break;
            }
            case 10129: {
                this.dabTuner.switchFrequencyTable(n2 == 0 ? 2 : 4);
                break;
            }
            case 10036: {
                AbstractTuner.logTunerHMI.log(10000000, 65928, (long)n2);
                this.dabDataHandler.itemSelectedOnInfoList(n2);
                break;
            }
            case 10128: {
                this.dabTuner.switchAnnouncementMode(n2 == 0 ? 0 : 1);
                AnnouncementHandler.getInstance().switchAdditionalDABAnnouncements(n2 == 0);
                break;
            }
            default: {
                return;
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
        AbstractTuner.logTunerHMI.log(10000000, 65929, (long)n);
        if (AbstractTuner.timerLongPress != null) {
            AbstractTuner.timerLongPress.cancel();
        }
    }

    public void itemLongSelected(int n, int n2) {
        AbstractTuner.logTunerHMI.log(10000000, 65752, (long)n, (long)n2);
        switch (n) {
            case 10024: {
                AbstractTuner.getModelPool().dabStationBufferedFolderList.fireEvent(0);
                AbstractTuner.ap.memoryListEntered();
                break;
            }
            default: {
                return;
            }
        }
    }

    public void keyPressed(int n) {
        switch (n) {
            case 10040: {
                AbstractTuner.getModelPool().funcDABScanButton.setPressed(!AbstractTuner.getModelPool().funcDABScanButton.getPressed());
                AbstractTuner.getModelPool().tunMainMenuScanChoice.setStatus(AbstractTuner.getModelPool().funcDABScanButton.getPressed() ? 0 : 1);
                break;
            }
            case 10038: {
                AbstractTuner.getModelPool().funcDABNextButton.setPressed(true);
                break;
            }
            case 10039: {
                AbstractTuner.getModelPool().funcDABPreviousButton.setPressed(true);
                break;
            }
            default: {
                AbstractTuner.logTunerHMI.log(10000000, 65930, (long)n);
            }
        }
    }

    public void keyReleased(int n) {
        switch (n) {
            case 10038: {
                AbstractTuner.getModelPool().funcDABNextButton.setPressed(false);
                break;
            }
            case 10039: {
                AbstractTuner.getModelPool().funcDABPreviousButton.setPressed(false);
                break;
            }
            default: {
                AbstractTuner.logTunerHMI.log(10000000, 65931, (long)n);
            }
        }
    }

    private void resetRadioText() {
        this.dabTuner.restartRadioTextTimer();
        AbstractTuner.getModelPool().funcDABTextChoice.setStatus(-2);
        AbstractTuner.getModelPool().funcDABTextChoice.setStatus(0);
        AbstractTuner.getModelPool().funcDABTextLabel.setText("");
    }

    public void setActiveTunerObject(final TunerObjectContainer tunerObjectContainer, final boolean b) {
        try {
            this.logDABGUI.log(1000000, 65932, tunerObjectContainer);
            if (tunerObjectContainer == null) {
                return;
            }
            switch (tunerObjectContainer.type) {
                case 0: {
                    final ServiceInfo activeService = (ServiceInfo)tunerObjectContainer.object;
                    String s = activeService.getFullName();
                    if (s == null) {
                        s = "";
                    }
                    s.trim();
                    if (s.equals("")) {
                        s = this.dabListHandler.getNameForService(activeService);
                        this.logDABGUI.log(1000000, 65933, s);
                        activeService.ShortName = Utilities.getShortName(s, activeService.getAbbreviationMatrix());
                    }
                    activeService.FullName = s;
                    AbstractTuner.getModelPool().dabStationNameLabel.setText(s);
                    if (AbstractTuner.getBandState().getActiveTuner() == 5) {
                        if (TunerStatus.activeScreen == 10064) {
                            AbstractTuner.getMemoryState().highlightInMemoryList(activeService, false);
                        }
                        else {
                            AbstractTuner.getMemoryState().highlightInMemoryList(activeService, true);
                        }
                    }
                    final EnsembleInfo ensembleById = this.dabListHandler.getEnsembleById(activeService.EnsID, activeService.EnsECC);
                    if (activeService.SID != DABTuner.getActiveService().SID) {
                        this.resetRadioText();
                        AbstractTuner.getStorage().storeLastDABService(activeService, ensembleById);
                        AbstractTuner.getModelPool().dabEnsembleNameLabel.setText(ensembleById.ShortName);
                    }
                    else if (activeService.FullName.equals("")) {
                        activeService.FullName = DABTuner.getActiveService().FullName;
                        activeService.ShortName = DABTuner.getActiveService().ShortName;
                    }
                    if (AbstractTuner.getBandState().getActiveTuner() == 5) {
                        if (activeService.getShortName() != null) {
                            AbstractTuner.getModelPool().combiStationNameLabel.setText(activeService.getShortName());
                        }
                        else if (activeService.getFullName() != null) {
                            AbstractTuner.getModelPool().combiStationNameLabel.setText(activeService.getFullName());
                        }
                        else {
                            AbstractTuner.getModelPool().combiStationNameLabel.setText("Service");
                        }
                    }
                    DABTuner.setActiveEnsemble(ensembleById);
                    DABTuner.setActiveService(activeService);
                    DABTuner.setActiveComponent(new ComponentInfo());
                    if (b) {
                        if (Utilities.isQnx()) {
                            if (DABTuner.getActiveComponent() != null && DABTuner.getActiveComponent().EnsID == 0) {
                                this.dabListHandler.highlightItem(tunerObjectContainer, false);
                            }
                        }
                        else {
                            this.dabListHandler.highlightItem(tunerObjectContainer, false);
                        }
                    }
                }
                break;
                case 1: {
                    final ComponentInfo activeComponent = (ComponentInfo)tunerObjectContainer.object;
                    final EnsembleInfo ensembleById2 = this.dabListHandler.getEnsembleById(activeComponent.EnsID, activeComponent.EnsECC);
                    final ServiceInfo service = this.dabListHandler.getService(activeComponent.SID, activeComponent.EnsECC, activeComponent.EnsID);
                    DABTuner.setActiveComponent(activeComponent);
                    DABTuner.setActiveEnsemble(ensembleById2);
                    DABTuner.setActiveService(service);
                    if (activeComponent != null) {
                        if (activeComponent.EnsID > 0) {
                            if (b) {
                                this.dabListHandler.highlightItem(tunerObjectContainer, false);
                            }
                            if (activeComponent.getFullName() == null) {
                                activeComponent.FullName = "";
                            }
                            AbstractTuner.getModelPool().dabStationNameLabel.setText(activeComponent.getFullName());
                            if (AbstractTuner.getBandState().getActiveTuner() == 5) {
                                if (activeComponent.getShortName() != null) {
                                    AbstractTuner.getModelPool().combiStationNameLabel.setText(activeComponent.getShortName());
                                }
                                else if (activeComponent.getFullName() != null) {
                                    AbstractTuner.getModelPool().combiStationNameLabel.setText(activeComponent.getFullName());
                                }
                                else {
                                    AbstractTuner.getModelPool().combiStationNameLabel.setText("Service");
                                }
                            }
                        }
                        else {
                            this.setActiveServcieAsActiveObject();
                        }
                    }
                    else {
                        this.setActiveServcieAsActiveObject();
                    }
                }
                break;
                default:
            }
        }
        catch (final Exception ex) {
            this.logDABGUI.log(10000, 65934, ex);
        }
    }

    private void setActiveServcieAsActiveObject() {
        TunerObjectContainer tunerObjectContainer = new TunerObjectContainer();
        tunerObjectContainer.type = 0;
        tunerObjectContainer.object = DABTuner.getActiveService();
        this.setActiveTunerObject(tunerObjectContainer, true);
    }

    public void keyTyped(int n) {
        switch (n) {
            case 10041: {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                AbstractTuner.getModelPool().funcDABStoreButton.fireEvent(0);
                break;
            }
            case 10038: {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                this.dabListHandler.unblockList(false);
                this.dabTuner.seekStation(1);
                break;
            }
            case 10061: {
                if (TunerStatus.activeScreen == 10064) {
                    return;
                }
                if (TunerAudioMgmt.getInstance().getActiveEntCon() == 26) {
                    this.dabTuner.selectNextService(1, false, true);
                }
                break;
            }
            case 10039: {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                this.dabListHandler.unblockList(false);
                this.dabTuner.seekStation(2);
                break;
            }
            case 10062: {
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                }
                if (TunerStatus.activeScreen == 10064) {
                    return;
                }
                if (TunerAudioMgmt.getInstance().getActiveEntCon() == 26) {
                    this.dabTuner.selectNextService(2, false, true);
                }
                break;
            }
            case 10042: {
                AbstractTuner.logTunerHMI.log(10000000, 65935);
                AbstractTuner.getModelPool().funcDABTextButton.fireEvent(0);
                break;
            }
            case 10034: {
                AbstractTuner.logTunerHMI.log(10000000, 65936);
                AbstractTuner.getModelPool().funcDABInfoButton.fireEvent(0);
                break;
            }
            case 10035: {
                AbstractTuner.getModelPool().funcDABInfoAbortButton.fireEvent(0);
                break;
            }
            case 10040: {
                AbstractTuner.logTunerHMI.log(10000000, 65937);
                if (TunerStatus.scanModeIsActive) {
                    AppTuner.getInstance().setScanMode(false);
                    this.logDABGUI.log(10000000, 65562);
                    break;
                }
                AppTuner.getInstance().setScanMode(true);
                this.logDABGUI.log(10000000, 65755);
                AbstractTuner.getModelPool().funcDABScanButton.fireEvent(0);
                break;
            }
            default:
        }
    }

    public void init() {
        this.dabListHandler.init();
        if (this.dabDataHandler == null) {
            this.dabDataHandler = new DABDataServiceHandler();
        }
        this.initialized = true;
    }

    public void deinit() {
        this.dabListHandler = null;
        this.initialized = false;
    }

    public DABStationListHandler getDabListHandler() {
        return this.dabListHandler;
    }

    public DABDataServiceHandler getDabDataHandler() {
        if (this.dabDataHandler == null) {
            this.dabDataHandler = new DABDataServiceHandler();
        }
        return this.dabDataHandler;
    }

    public void decrement(int n, int n2) {
    }

    public void increment(int n, int n2) {
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.timerDABListBlock)) {
            if (this.focusedIndex == AbstractTuner.getModelPool().dabStationBufferedFolderList.getSelected() && !TunerStatus.scanModeIsActive) {
                this.dabListHandler.unblockList(false);
            } else {
                timer.restart();
            }
        }
    }

    public void cancelTimer(Timer timer) {
    }

    public void startDABListBlockTimer() {
        if (this.timerDABListBlock == null) {
            this.timerDABListBlock = new Timer("DABListBlockTimer", 5, AbstractTuner.logTunerTimer, this, 3000L, true);
        }
        this.timerDABListBlock.restart();
    }

    public void cancelDABListBlockTimer() {
        if (this.timerDABListBlock != null) {
            this.timerDABListBlock.cancel();
        }
    }

    public boolean isInitialized() {
        return this.initialized;
    }

    public IStationListHandler getStationListHandler() {
        return this.dabListHandler;
    }

    public void setPowerState(int n) {
        if (n == 3) {
            this.persistEnsStates();
        }
    }

    public void occupyCommonModels() {
        this.dabModelGroup.add(AbstractTuner.getModelPool().combiStationNameLabel);
    }

    public void releaseCommonModels() {
        this.dabModelGroup.remove(AbstractTuner.getModelPool().combiStationNameLabel);
        this.dabListHandler.unblockList(false);
    }
}

