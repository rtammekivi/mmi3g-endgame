// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tuner.app.sdars;

import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.tuner.app.TunerConfiguration;
import de.audi.tghu.tuner.ifc.IStationListHandler;
import org.dsi.ifc.sdarstuner.RadioText;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import org.dsi.ifc.sdarstuner.CategoryInfo;
import de.audi.tghu.tuner.app.TunerAudioMgmt;
import java.util.Arrays;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.atip.hmi.model.ObjectListCell;
import org.dsi.ifc.sdarstuner.StationInfo;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.tuner.app.TunerProxyManager;
import de.audi.tghu.tuner.app.AppTuner;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.atip.hmi.modelaccess.HMIModelApp;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.hmi.model.RangeListener;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.tghu.tuner.ifc.ITunerSDARSGUIHandler;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.sdars.SDARSStationListHandler;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;

public class GUIHandlerSDARS extends AbstractTuner implements ITunerSDARSGUIHandler, TooltipListener
{
    private SDARSTuner sdarsTuner;
    public static final int MAX_ROWS_CATEGORY_LIST = 256;
    public static final int MAX_COLS_CATEGORY_LIST = 4;
    public static final int MAX_ROWS_STATION_LIST = 256;
    public static final int MAX_COLS_STATION_LIST = 6;
    public int activeTooltipStationNumber;
    boolean tooltipVisible;
    private int[] channelNumbers;
    private int activeChannelIndex;
    static SDARSStationListHandler stationListHandler;
    private ModelGroup sdarsModelGroup;
    private short startingScanId;
    int focusedLine;
    boolean sdarsReady;
    public boolean cursorJoined;
    ListRow[] currentToolTipData;
    
    GUIHandlerSDARS(final SDARSTuner sdarsTuner) {
        this.activeTooltipStationNumber = -1;
        this.tooltipVisible = false;
        this.sdarsModelGroup = new ModelGroup();
        this.startingScanId = -1;
        this.focusedLine = -1;
        this.sdarsReady = true;
        this.cursorJoined = false;
        this.sdarsTuner = sdarsTuner;
        GUIHandlerSDARS.stationListHandler = new SDARSStationListHandler(this);
        ((ChoiceModelApp)AbstractTuner.getModelPool().getModel(10078)).setValue(0);
        AbstractTuner.getModelPool().tunSelectSatCategoryOverList.setListListener(this);
        AbstractTuner.getModelPool().sdarsStationList.setListListener(this);
        AbstractTuner.getModelPool().combiSDARSStationList.setListListener(this);
        AbstractTuner.getModelPool().tunSelectSDARSHKReturnChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSelectSDARSHKReturnChoice.setValue(2);
        AbstractTuner.getModelPool().funcSDARSInfoButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcSDARSNextButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcSDARSPreviousButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcSDARSScanButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcSDARSStoreButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcSDARSInfoAbortButton.setButtonListener(this);
        AbstractTuner.getModelPool().funcSDARSChanRange.setRangeListener(this);
        AbstractTuner.getModelPool().categoryFilterDeactivateChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSelectSatCategoryOverList.setMaxRows(256);
        AbstractTuner.getModelPool().tunSelectSatCategoryOverList.setMaxColumns(4);
        AbstractTuner.getModelPool().sdarsStationList.setMaxRows(256);
        AbstractTuner.getModelPool().sdarsStationList.setMaxColumns(6);
        AbstractTuner.getModelPool().sdarsStationList.addHint(4);
        AbstractTuner.getModelPool().memoryList.addHint(4);
        AbstractTuner.getModelPool().combiSDARSStationList.setMaxRows(256);
        AbstractTuner.getModelPool().combiSDARSStationList.setMaxColumns(6);
        AbstractTuner.getModelPool().sdarsStationTooltip.setMaxRows(4);
        AbstractTuner.getModelPool().sdarsStationTooltip.setMaxColumns(1);
        AbstractTuner.getModelPool().sdarsStationTooltip.setListener(this);
        AbstractTuner.getModelPool().tunSetupSDARCategoryList.setMaxRows(256);
        AbstractTuner.getModelPool().tunSetupSDARCategoryList.setMaxColumns(4);
        AbstractTuner.getModelPool().tunSetupSDARCategoryDeactivateChoice.setButtonListener(this);
        AbstractTuner.getModelPool().tunSetupSDARCategoryList.setListListener(this);
        AbstractTuner.getModelPool().tunSetupSDARMainStationInfoChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.setChoiceListener(this);
        AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.setValue(1);
        AbstractTuner.getModelPool().funcSDARSTextChoice.setValue(1);
        AbstractTuner.getModelPool().funcSDARSTextChoice.setStatus(0);
        AbstractTuner.getModelPool().sdarsInitializingChoice.setValue(1);
        AbstractTuner.getModelPool().sdarsInitializingChoice.setStatus(1);
        AbstractTuner.getModelPool().sdarsCategoryNameLabel.setText("");
        AbstractTuner.getModelPool().sdarsSerialnumber1Label.setText("");
        AbstractTuner.getModelPool().sdarsSerialnumber2Label.setText("");
        AbstractTuner.getModelPool().sdarsSerialnumber2Label.setStatus(0);
        SysApp.getInstance().getModelBank().infoTmcSiriusESNsLabel.setText("");
        SysApp.getInstance().getModelBank().infoTmcSiriusESN2Label.setText("");
        SysApp.getInstance().getModelBank().infoTmcSiriusESN2Label.setStatus(0);
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().sdarsStationList);
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().sdarsStationNameLabel);
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().sdarsStationNumberLabel);
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().sdarsChannelLabel);
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().sdarsCategoryNameLabel);
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().combiSDARSStationList);
    }
    
    public void flushModelGroup() {
        this.sdarsModelGroup.flush();
    }
    
    public void setSortingByChannelNumber() {
        if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.getValue() == 1) {
            return;
        }
        AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(0);
        AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.setValue(1);
        GUIHandlerSDARS.stationListHandler.setSortAlgo(2);
        if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.getValue() == 1) {
            AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.setValue(0);
        }
        if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.getValue() == 1) {
            AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.setValue(0);
        }
        if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.getValue() == 1) {
            AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.setValue(0);
        }
    }
    
    public void itemSelected(final int n, int n2, final int n3) {
        AbstractTuner.logTunerHMI.log(10000000, 65976, n, n2);
        if (TunerStatus.scanModeIsActive) {
            AppTuner.getInstance().setScanMode(false);
        }
        switch (n) {
            case 10137:
            if (!GUIHandlerSDARS.stationListHandler.isCatFilterActive()) {
                GUIHandlerSDARS.stationListHandler.activateCatFilter(true);
            }
            TunerProxyManager.getInstance().getSDSHandler().silentAbort();
            final ListCell[] array = new ListCell[4];
            AbstractTuner.getModelPool().tunSetupSDARCategoryList.getRow(n2, array);
            final int value = ((IntegerListCell)array[1]).getValue();
            if (value == 1) {
                ((IntegerListCell)array[1]).setValue(0);
                final short catId = (short)((IntegerListCell)array[3]).getValue();
                GUIHandlerSDARS.stationListHandler.removeCatIdFromFilterList(catId);
            }
            else {
                ((IntegerListCell)array[1]).setValue(1);
                final short catId = (short)((IntegerListCell)array[3]).getValue();
                GUIHandlerSDARS.stationListHandler.addCatIdToFilterList(catId);
            }
            AbstractTuner.getModelPool().tunSetupSDARCategoryList.setRow(n2, array);
            this.sdarsTuner.tmpStation = null;
            this.sdarsTuner.currentStationList = this.sdarsTuner.receivedStationList;
            final int indexByIntValue0 = GUIHandlerSDARS.stationListHandler.getIndexByIntValue(10137, 1, 1);
            if (indexByIntValue0 == -1) {
                GUIHandlerSDARS.stationListHandler.activateCatFilter(false);
                break;
            }
            GUIHandlerSDARS.stationListHandler.setSdarsStationList(SDARSTuner.getInstance().currentStationList, true);
            break;
            case 10125:
            TunerProxyManager.getInstance().getSDSHandler().silentAbort();
            final int intValueByIndex = GUIHandlerSDARS.stationListHandler.getIntValueByIndex(10125, 2, n2);
            final int length = AbstractTuner.getModelPool().sdarsStationList.getLength();
            int n4 = -1;
            StationInfo stationInfo = null;
            for (int i = 0; i < length; ++i) {
                stationInfo = (StationInfo)((ObjectListCell)AbstractTuner.getModelPool().sdarsStationList.getCell(i, 5)).value;
                if (stationInfo.CategoryNumber == intValueByIndex && stationInfo.Subsription == 2) {
                    n4 = i;
                    break;
                }
            }
            if (n4 != -1) {
                this.sdarsTuner.selectStation(stationInfo);
            }
            AbstractTuner.getModelPool().tunSelectSatCategoryOverList.fireEvent(0);
            break;
            case 10017:
            if (this.sdarsReady) {
                if (TunerStatus.taVolumeAdjustmentActive) {
                    Utilities.getHMIService().fireSMEvent(0, 100013);
                }
                TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                if (n3 == 1) {
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                }
                final int selected = AbstractTuner.getModelPool().combiSDARSStationList.getSelected();
                if (selected != n2) {
                    int selected2;
                    if (selected != -1 && GUIHandlerSDARS.stationListHandler.isCatFilterActive()) {
                        selected2 = (n2 = this.removeCurIfNecessary(n, n2, selected));
                    }
                    else {
                        final int sid = ((IntegerListCell)AbstractTuner.getModelPool().combiSDARSStationList.getCell(n2, 4)).getValue();
                        selected2 = GUIHandlerSDARS.stationListHandler.getIndexByIntValue(10081, 4, sid);
                    }
                    AbstractTuner.getModelPool().combiSDARSStationList.setSelected(n2);
                    AbstractTuner.getModelPool().sdarsStationList.setSelected(selected2);
                    AbstractTuner.getModelPool().sdarsStationList.removeHint(1);
                    AbstractTuner.getModelPool().combiSDARSStationList.removeHint(1);
                }
                final ObjectListCell objectListCell2 = (ObjectListCell)AbstractTuner.getModelPool().combiSDARSStationList.getCell(n2, 5);
                final StationInfo stationInfo2 = (StationInfo)objectListCell2.value;
                AbstractTuner.getMemoryState().highlightInMemoryList(stationInfo2, true);
                this.sdarsTuner.selectStation(stationInfo2);
                this.flushModelGroup();
            }
            break;
            case 10081:
            if (this.sdarsReady) {
                if (TunerStatus.taVolumeAdjustmentActive) {
                    Utilities.getHMIService().fireSMEvent(0, 100013);
                }
                if (n3 == 1) {
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setValue(1);
                    AbstractTuner.getModelPool().combiStationListCursorChoice.setStatus(3);
                }
                TunerProxyManager.getInstance().getSDSHandler().silentAbort();
                final int intValueByIndex3 = GUIHandlerSDARS.stationListHandler.getIntValueByIndex(10081, 3, n2);
                if (intValueByIndex3 == 0) {
                    this.sdarsTuner.getAdvisoryHandler().requestAdvisory(3);
                }
                else {
                    if (n3 != 1) {
                        AppTuner.getInstance().startListLongPessTimer(n, n2);
                    }
                    final int selected3 = AbstractTuner.getModelPool().sdarsStationList.getSelected();
                    if (selected3 != n2) {
                        int selected4;
                        if (selected3 != -1 && GUIHandlerSDARS.stationListHandler.isCatFilterActive()) {
                            selected4 = (n2 = this.removeCurIfNecessary(n, n2, selected3));
                        }
                        else {
                            final int sid = ((IntegerListCell)AbstractTuner.getModelPool().sdarsStationList.getCell(n2, 4)).getValue();
                            selected4 = GUIHandlerSDARS.stationListHandler.getIndexByIntValue(10017, 4, sid);
                        }
                        AbstractTuner.getModelPool().combiSDARSStationList.setSelected(selected4);
                        AbstractTuner.getModelPool().sdarsStationList.setSelected(n2);
                        AbstractTuner.getModelPool().sdarsStationList.removeHint(1);
                        AbstractTuner.getModelPool().combiSDARSStationList.removeHint(1);
                    }
                    final ObjectListCell objectListCell3 = (ObjectListCell)AbstractTuner.getModelPool().sdarsStationList.getCell(n2, 5);
                    final StationInfo stationInfo3 = (StationInfo)objectListCell3.value;
                    AbstractTuner.getMemoryState().highlightInMemoryList(stationInfo3, true);
                    this.sdarsTuner.selectStation(stationInfo3);
                }
                this.flushModelGroup();
                break;
            }
            break;
            case 10143:
            if (n2 == 0) {
                TunerStatus.sdarsTooltipDisabled = this.sdarsTuner.setup.enableStationInfoToolTip();
                break;
            }
            TunerStatus.sdarsTooltipDisabled = this.sdarsTuner.setup.disableStationInfoTooltip();
            break;
            case 10138:
            if (AbstractTuner.getModelPool().tunSetupSDARCategoryDeactivateChoice.getValue() != 1) {
                GUIHandlerSDARS.stationListHandler.activateCatFilter(false);
                break;
            }
            break;
            case 10139:
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.getValue() == 1) {
                return;
            }
            AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.setValue(1);
            AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(1);
            GUIHandlerSDARS.stationListHandler.setSortAlgo(4);
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.setValue(0);
            }
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.setValue(0);
            }
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.setValue(0);
            }
            GUIHandlerSDARS.stationListHandler.resortStationList();
            break;
            case 10140:
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.getValue() == 1) {
                return;
            }
            AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(1);
            AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.setValue(1);
            GUIHandlerSDARS.stationListHandler.setSortAlgo(3);
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.setValue(0);
            }
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.setValue(0);
            }
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.setValue(0);
            }
            GUIHandlerSDARS.stationListHandler.resortStationList();
            break;
            case 10142:
            this.setSortingByChannelNumber();
            GUIHandlerSDARS.stationListHandler.resortStationList();
            break;
            case 10141:
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.getValue() == 1) {
                return;
            }
            AbstractTuner.getModelPool().categoryOverviewVisibleChoice.setValue(0);
            AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNameChoice.setValue(1);
            GUIHandlerSDARS.stationListHandler.setSortAlgo(1);
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNameChoice.setValue(0);
            }
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayChannelNrChoice.setValue(0);
            }
            if (AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.getValue() == 1) {
                AbstractTuner.getModelPool().tunSetupSDARDisplayCategoryAndChannelNrChoice.setValue(0);
            }
            GUIHandlerSDARS.stationListHandler.resortStationList();
            break;
            case 10161:
            if (TunerStatus.scanModeIsActive) {
                AppTuner.getInstance().setScanMode(false);
                break;
            }
            break;
            default:
        }
    }
    
    private int removeCurIfNecessary(final int n, int n2, final int n3) {
        boolean b = false;
        final short categoryNumber = ((StationInfo)((ObjectListCell)AbstractTuner.getModelPool().sdarsStationList.getCell(n3, 5)).value).CategoryNumber;
        final int[] filterCatIds = GUIHandlerSDARS.stationListHandler.getFilterCatIds();
        for (int i = 0; i < filterCatIds.length; ++i) {
            if (filterCatIds[i] == categoryNumber) {
                b = true;
                this.sdarsTuner.tmpStation = null;
                break;
            }
        }
        if (!b) {
            AbstractTuner.getModelPool().sdarsStationList.removeRow(n3);
            AbstractTuner.getModelPool().combiSDARSStationList.removeRow(n3);
            if (n3 < n2) {
                --n2;
            }
            if (n == 10081) {
                AbstractTuner.getModelPool().sdarsStationList.addHint(1);
            }
            else {
                AbstractTuner.getModelPool().combiSDARSStationList.addHint(1);
            }
        }
        return n2;
    }
    
    public void itemReleased(final int n, final int n2, final int n3) {
        if (n == 10081 && AbstractTuner.timerLongPress != null) {
            AbstractTuner.timerLongPress.cancel();
        }
    }
    
    public void itemFocused(final int n, final int focusedLine, final int n2) {
        if (n == 10081 && n2 == 0) {
            AbstractTuner.logTunerHMI.log(100000000, 65977, focusedLine);
            this.focusedLine = focusedLine;
            if (this.focusedLine == AbstractTuner.getModelPool().sdarsStationList.getSelected()) {
                this.cursorJoined = true;
            }
            else {
                this.cursorJoined = false;
            }
        }
    }
    
    public void keyPressed(int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65978, (long)n);
        switch (n) {
            case 10054: {
                if (!(!this.sdarsReady || this.sdarsTuner.tunerDeactivated)) {
                    AbstractTuner.getModelPool().funcSDARSNextButton.setPressed(true);
                }
                break;
            }
            case 10055: {
                if (!(!this.sdarsReady || this.sdarsTuner.tunerDeactivated)) {
                    AbstractTuner.getModelPool().funcSDARSPreviousButton.setPressed(true);
                }
                break;
            }
            case 10050: {
                if (!(!this.sdarsReady || this.sdarsTuner.tunerDeactivated)) {
                    if (AbstractTuner.getModelPool().funcSDARSChanRange.getPressed()) {
                        for (int i = 0; i < this.sdarsTuner.currentStationList.length; ++i) {
                            if (this.sdarsTuner.currentStationList[i].StationNumber == this.channelNumbers[this.activeChannelIndex]) {
                                StationInfo stationInfo = this.sdarsTuner.currentStationList[i];
                                if (stationInfo.Subsription == 1) {
                                    this.sdarsTuner.getAdvisoryHandler().requestAdvisory(3);
                                    this.sdarsTuner.updateSelectedStation(SDARSTuner.activeStation, 1);
                                    for (int j = 0; j < this.channelNumbers.length; ++j) {
                                        if (SDARSTuner.activeStation.StationNumber == this.channelNumbers[j]) {
                                            this.activeChannelIndex = j;
                                            break;
                                        }
                                    }
                                    return;
                                }
                                break;
                            }
                        }
                        AbstractTuner.getModelPool().funcSDARSChanRange.setPressed(false);
                        stationListHandler.unblockList(false);
                        this.sdarsTuner.selectStation(3, this.channelNumbers[this.activeChannelIndex]);
                        this.channelNumbers = null;
                        break;
                    }
                    AbstractTuner.getModelPool().funcSDARSChanRange.setPressed(true);
                    stationListHandler.blockList();
                    this.channelNumbers = GUIHandlerSDARS.stationListHandler.chNumNameMap.getKeys();
                    Arrays.sort(this.channelNumbers);
                    for (int i = 0; i < this.channelNumbers.length; ++i) {
                        if (SDARSTuner.activeStation.StationNumber == this.channelNumbers[i]) {
                            this.activeChannelIndex = i;
                            break;
                        }
                    }
                }
                break;
            }
            default:
        }
    }
    
    public void keyReleased(final int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65979, n);
        switch (n) {
            case 10054: {
                if (this.sdarsReady) {
                    AbstractTuner.getModelPool().funcSDARSNextButton.setPressed(false);
                    break;
                }
                break;
            }
            case 10055: {
                if (this.sdarsReady) {
                    AbstractTuner.getModelPool().funcSDARSPreviousButton.setPressed(false);
                    break;
                }
                break;
            }
            default:
        }
    }
    
    public void keyTyped(final int n) {
        AbstractTuner.logTunerHMI.log(10000000, 65980, n);
        final boolean scanModeIsActive = TunerStatus.scanModeIsActive;
        if (TunerStatus.scanModeIsActive) {
            AppTuner.getInstance().setScanMode(false);
        }
        switch (n) {
            case 10061: {
                if (!(!this.sdarsReady || this.sdarsTuner.tunerDeactivated)) {
                    if (TunerStatus.activeScreen == 10064) {
                        return;
                    }
                    if (TunerAudioMgmt.getInstance().getActiveEntCon() == 28) {
                        final StationInfo nextServiceFromList = GUIHandlerSDARS.stationListHandler.getNextServiceFromList(1, true);
                        if (nextServiceFromList != null) {
                            AbstractTuner.getModelPool().sdarsStationNameLabel.setText(nextServiceFromList.FullLabel);
                            AbstractTuner.getModelPool().sdarsChannelLabel.setText(Utilities.getFormatedStationNumber(nextServiceFromList.StationNumber));
                            AbstractTuner.getModelPool().sdarsCategoryNameLabel.setText(GUIHandlerSDARS.stationListHandler.getCategoryName(nextServiceFromList.CategoryNumber, false));
                            AbstractTuner.getModelPool().combiStationNameLabel.setText(nextServiceFromList.FullLabel);
                            this.sdarsTuner.selectStationAndHighlight(nextServiceFromList, true);
                            final int indexByIntValue = GUIHandlerSDARS.stationListHandler.getIndexByIntValue(10081, 4, nextServiceFromList.SID);
                            if (indexByIntValue != -1) {
                                AbstractTuner.getModelPool().sdarsStationList.addHint(1);
                                AbstractTuner.getModelPool().sdarsStationList.setSelected(indexByIntValue);
                                AbstractTuner.getModelPool().sdarsStationList.removeHint(1);
                                this.flushModelGroup();
                            }
                        }
                    }
                }
                break;
            }
            case 10062: {
                if (!(!this.sdarsReady || this.sdarsTuner.tunerDeactivated)) {
                    if (TunerStatus.activeScreen == 10064) {
                        return;
                    }
                    if (TunerAudioMgmt.getInstance().getActiveEntCon() == 28) {
                        final StationInfo nextServiceFromList2 = GUIHandlerSDARS.stationListHandler.getNextServiceFromList(2, true);
                        if (nextServiceFromList2 != null) {
                            AbstractTuner.getModelPool().sdarsStationNameLabel.setText(nextServiceFromList2.FullLabel);
                            AbstractTuner.getModelPool().sdarsChannelLabel.setText(Utilities.getFormatedStationNumber(nextServiceFromList2.StationNumber));
                            AbstractTuner.getModelPool().sdarsCategoryNameLabel.setText(GUIHandlerSDARS.stationListHandler.getCategoryName(nextServiceFromList2.CategoryNumber, false));
                            AbstractTuner.getModelPool().combiStationNameLabel.setText(nextServiceFromList2.FullLabel);
                            this.sdarsTuner.selectStationAndHighlight(nextServiceFromList2, true);
                            final int indexByIntValue2 = GUIHandlerSDARS.stationListHandler.getIndexByIntValue(10081, 4, nextServiceFromList2.SID);
                            if (indexByIntValue2 != -1) {
                                AbstractTuner.getModelPool().sdarsStationList.addHint(1);
                                AbstractTuner.getModelPool().sdarsStationList.setSelected(indexByIntValue2);
                                AbstractTuner.getModelPool().sdarsStationList.removeHint(1);
                                this.flushModelGroup();
                            }
                        }
                    }
                }
                break;
            }
            case 10051: {
                if (this.sdarsReady) {
                    AbstractTuner.getModelPool().funcSDARSInfoButton.fireEvent(0);
                    break;
                }
                break;
            }
            case 10052: {
                AbstractTuner.getModelPool().funcSDARSInfoAbortButton.fireEvent(0);
                break;
            }
            case 10054: {
                if (this.sdarsReady && !this.sdarsTuner.tunerDeactivated) {
                    final StationInfo nextServiceFromList3 = GUIHandlerSDARS.stationListHandler.getNextServiceFromList(1, true);
                    if (nextServiceFromList3 != null) {
                        this.sdarsTuner.selectStation(nextServiceFromList3);
                    }
                }
                break;
            }
            case 10055: {
                if (this.sdarsReady && !this.sdarsTuner.tunerDeactivated) {
                    final StationInfo nextServiceFromList4 = GUIHandlerSDARS.stationListHandler.getNextServiceFromList(2, true);
                    if (nextServiceFromList4 != null) {
                        this.sdarsTuner.selectStation(nextServiceFromList4);
                    }
                }
                break;
            }
            case 10056: {
                if (!(!this.sdarsReady || this.sdarsTuner.tunerDeactivated)) {
                    if (TunerStatus.scanModeIsActive) {
                        AbstractTuner.logTunerHMI.log(10000000, 65562);
                        break;
                    }
                    if (!scanModeIsActive) {
                        AppTuner.getInstance().setScanMode(true);
                        AbstractTuner.logTunerHMI.log(10000000, 65755);
                        AbstractTuner.getModelPool().funcSDARSScanButton.fireEvent(0);
                        break;
                    }
                }
                break;
            }
            case 10050: {
                break;
            }
            case 10057: {
                if (!this.sdarsTuner.tunerDeactivated) {
                    if (TunerStatus.scanModeIsActive) {
                        AppTuner.getInstance().setScanMode(false);
                    }
                    AbstractTuner.getModelPool().funcSDARSStoreButton.fireEvent(0);
                    break;
                }
                break;
            }
            default:
        }
    }
    
    public void decrement(final int n, final int n2) {
        if (this.sdarsReady) {
            if (this.activeChannelIndex == 0) {
                this.activeChannelIndex = this.channelNumbers.length - 1;
            }
            else {
                --this.activeChannelIndex;
            }
            final StationInfo stationInfo = (StationInfo)GUIHandlerSDARS.stationListHandler.chNumNameMap.get(this.channelNumbers[this.activeChannelIndex]);
            final CategoryInfo categoryById = this.getCategoryById(stationInfo.CategoryNumber);
            if (categoryById != null) {
                AbstractTuner.getModelPool().sdarsCategoryNameLabel.setText(categoryById.FullLabel);
            }
            AbstractTuner.getModelPool().sdarsStationNameLabel.setText(stationInfo.FullLabel);
            AbstractTuner.getModelPool().sdarsStationNumberLabel.setText(Utilities.getFormatedStationNumber(stationInfo.StationNumber));
            AbstractTuner.getModelPool().sdarsChannelLabel.setText(Utilities.getFormatedStationNumber(stationInfo.StationNumber));
            this.flushModelGroup();
        }
    }
    
    public void increment(final int n, final int n2) {
        if (this.sdarsReady) {
            if (this.activeChannelIndex == this.channelNumbers.length - 1) {
                this.activeChannelIndex = 0;
            }
            else {
                ++this.activeChannelIndex;
            }
            final StationInfo stationInfo = (StationInfo)GUIHandlerSDARS.stationListHandler.chNumNameMap.get(this.channelNumbers[this.activeChannelIndex]);
            final CategoryInfo categoryById = this.getCategoryById(stationInfo.CategoryNumber);
            if (categoryById != null) {
                AbstractTuner.getModelPool().sdarsCategoryNameLabel.setText(categoryById.FullLabel);
            }
            AbstractTuner.getModelPool().sdarsStationNameLabel.setText(stationInfo.FullLabel);
            AbstractTuner.getModelPool().sdarsStationNumberLabel.setText(Utilities.getFormatedStationNumber(stationInfo.StationNumber));
            AbstractTuner.getModelPool().sdarsChannelLabel.setText(Utilities.getFormatedStationNumber(stationInfo.StationNumber));
            this.flushModelGroup();
        }
    }
    
    private CategoryInfo getCategoryById(final short n) {
        for (int i = 0; i < GUIHandlerSDARS.stationListHandler.currentCategoryList.length; ++i) {
            if (GUIHandlerSDARS.stationListHandler.currentCategoryList[i].CategoryNumber == n) {
                return GUIHandlerSDARS.stationListHandler.currentCategoryList[i];
            }
        }
        return null;
    }
    
    public SDARSStationListHandler getSdarsListHandler() {
        return GUIHandlerSDARS.stationListHandler;
    }
    
    public void itemLongSelected(int n, int n2) {
        AbstractTuner.logTunerHMI.log(10000000, 65752, (long)n, (long)n2);
        switch (n) {
            case 10081: {
                AbstractTuner.getModelPool().sdarsStationList.fireEvent(0);
                AbstractTuner.ap.memoryListEntered();
                break;
            }
            default: {
                return;
            }
        }
    }
    
    public void tooltipDataRequested(final int n, final int n2, final int n3, final boolean b) {
        AbstractTuner.logTunerHMI.log(10000000, 65981, n, n3);
        if (!TunerStatus.sdarsTooltipDisabled && !GUIHandlerSDARS.stationListHandler.linkingActive && !this.sdarsTuner.tunerDeactivated) {
            if (n == 10082) {
                if (n2 == 10064) {
                    final TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)AbstractTuner.getModelPool().memoryList.getCell(n3, 7)).value;
                    if (tunerObjectContainer != null) {
                        AbstractTuner.logTunerHMI.log(100000000, "tooltipContainer is %1", tunerObjectContainer);
                        if (tunerObjectContainer.type == 5) {
                            final StationInfo sdarsService = tunerObjectContainer.getSDARSService();
                            if (sdarsService.Subsription == 2) {
                                final RadioText pdTforStation = this.sdarsTuner.getPDTforStation(sdarsService.StationNumber);
                                if (pdTforStation != null) {
                                    final ListRow[] generateToolTipContent = this.generateToolTipContent(pdTforStation, sdarsService.FullLabel);
                                    if (generateToolTipContent != null) {
                                        this.activeTooltipStationNumber = sdarsService.StationNumber;
                                        AbstractTuner.getModelPool().memoryList.addHint(4);
                                        AbstractTuner.getModelPool().sdarsStationTooltip.setData(generateToolTipContent);
                                        this.currentToolTipData = generateToolTipContent;
                                        AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(1);
                                    }
                                }
                                else {
                                    this.clearToolTip();
                                }
                            }
                            else {
                                AbstractTuner.logTunerHMI.log(1000000, 65982);
                                this.clearToolTip();
                            }
                        }
                    }
                }
                else {
                    final StationInfo stationInfo = (StationInfo)((ObjectListCell)AbstractTuner.getModelPool().sdarsStationList.getCell(n3, 5)).value;
                    if (stationInfo.Subsription != 2) {
                        AbstractTuner.logTunerHMI.log(1000000, 65982);
                        this.clearToolTip();
                        return;
                    }
                    if (stationInfo != null) {
                        final RadioText pdTforStation2 = this.sdarsTuner.getPDTforStation(stationInfo.StationNumber);
                        if (pdTforStation2 != null) {
                            final ListRow[] generateToolTipContent2 = this.generateToolTipContent(pdTforStation2, stationInfo.FullLabel);
                            if (generateToolTipContent2 != null) {
                                AbstractTuner.getModelPool().sdarsStationList.addHint(4);
                                this.activeTooltipStationNumber = stationInfo.StationNumber;
                                AbstractTuner.getModelPool().sdarsStationTooltip.setData(generateToolTipContent2);
                                this.currentToolTipData = generateToolTipContent2;
                                AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(1);
                            }
                        }
                        else {
                            this.clearToolTip();
                        }
                    }
                    else {
                        this.clearToolTip();
                    }
                }
            }
        }
        else {
            AbstractTuner.logTunerHMI.log(100000000, 65983, GUIHandlerSDARS.stationListHandler.linkingActive);
        }
    }
    
    public void setSDARSState(boolean bl) {
        if (this.sdarsReady != bl) {
            if (bl) {
                for (int i = 0; i < this.sdarsTuner.currentStationList.length; ++i) {
                    if (this.sdarsTuner.currentStationList[i].Subsription == 2) {
                        AbstractTuner.getMemoryState().enableSiriusChannel(this.sdarsTuner.currentStationList[i].SID);
                    }
                }
                if (AbstractTuner.getBandState().getActiveTuner() == 7) {
                    AbstractTuner.getMemoryState().highlightInMemoryList(SDARSTuner.activeStation, true);
                }
            } else {
                if (AbstractTuner.getBandState().getActiveTuner() == 7) {
                    AbstractTuner.getModelPool().memoryList.setSelected(-1);
                }
                for (int i = 0; i < AbstractTuner.getModelPool().memoryList.getLength(); ++i) {
                    int n = AbstractTuner.getMemoryState().getIntValueByIndex(10064, 1, i);
                    if (n == 7) {
                        AbstractTuner.getModelPool().memoryList.setCell(i, 11, new IntegerListCell(0));
                    }
                }
            }
        }
        this.sdarsReady = bl;
    }
    
    public void clearToolTip() {
        AbstractTuner.getModelPool().memoryList.removeHint(4);
        AbstractTuner.getModelPool().sdarsStationList.removeHint(4);
        AbstractTuner.getModelPool().sdarsStationTooltip.clear();
        this.activeTooltipStationNumber = -1;
        this.currentToolTipData = null;
    }
    
    public void abortManTune() {
        if (AbstractTuner.getModelPool().funcSDARSChanRange.getPressed()) {
            AbstractTuner.getModelPool().funcSDARSChanRange.setPressed(false);
            this.channelNumbers = null;
            this.sdarsTuner.updateSelectedStation(SDARSTuner.activeStation, 1);
        }
    }
    
    public void emptyToolTip() {
        if (this.currentToolTipData != null) {
            for (int i = 1; i < this.currentToolTipData.length; ++i) {
                this.currentToolTipData[i] = new ToolTipListRow(" - ");
            }
            if (AbstractTuner.getModelPool().bandChoice.getValue() == 7 && this.tooltipVisible) {
                AbstractTuner.getModelPool().memoryList.addHint(4);
                AbstractTuner.getModelPool().sdarsStationList.addHint(4);
                AbstractTuner.getModelPool().sdarsStationTooltip.setData(this.currentToolTipData);
                AbstractTuner.getModelPool().sdarsStationTooltip.setStatus(1);
            }
        }
    }
    
    public ListRow[] generateToolTipContent(final RadioText radioText, String s) {
        this.sdarsTuner.logRadioText.log(100000000, "generateTooltipContent for text %1 and station %2", radioText, s);
        String fullLabel = null;
        try {
            final StationInfo stationInfo = (StationInfo)GUIHandlerSDARS.stationListHandler.chNumNameMap.get(radioText.StationNumber);
            fullLabel = stationInfo.FullLabel;
        }
        catch (final Exception ex) {
            fullLabel = null;
        }
        if (fullLabel != null) {}
        this.sdarsTuner.logRadioText.log(100000000, "generateTooltipContent: %1 vs. %2", s, fullLabel);
        s = fullLabel;
        ListRow[] array;
        if (!radioText.Composer.trim().equals("")) {
            array = new ListRow[4];
            array[3] = new ToolTipListRow(radioText.Composer);
        }
        else {
            array = new ListRow[3];
        }
        final StringBuffer sb = new StringBuffer();
        sb.append(Utilities.getFormatedStationNumber(radioText.StationNumber));
        sb.append(": ");
        sb.append(s);
        array[0] = new ToolTipListRow(sb.toString());
        array[1] = new ToolTipListRow(radioText.LongArtistName);
        array[2] = new ToolTipListRow(radioText.LongProgramTitle);
        return array;
    }
    
    public void tooltipDataRequested(final int n, final int n2, final ListRow listRow, final boolean b) {
        AbstractTuner.logTunerHMI.log(100000, 65984);
    }
    
    public boolean checkCursorsForTooltip() {
        boolean memoryListCursorsJoined = true;
        if (!TunerStatus.hmiActive) {
            memoryListCursorsJoined = false;
        }
        else if (TunerStatus.activeScreen == 10081) {
            if (!this.cursorJoined) {
                memoryListCursorsJoined = false;
            }
        }
        else if (TunerStatus.activeScreen == 10064) {
            memoryListCursorsJoined = TunerStatus.memoryListCursorsJoined;
        }
        return memoryListCursorsJoined;
    }
    
    public void tooltipVisible(final int n, final int n2) {
        if (n == 10082) {
            AbstractTuner.logTunerHMI.log(10000000, 65985);
            this.tooltipVisible = true;
        }
    }
    
    public void tooltipHidden(final int n, final int n2) {
        if (n == 10082) {
            AbstractTuner.logTunerHMI.log(10000000, 65986);
            this.tooltipVisible = false;
            this.activeTooltipStationNumber = -1;
        }
    }
    
    public boolean isInitialized() {
        return this.sdarsReady;
    }
    
    public IStationListHandler getStationListHandler() {
        return GUIHandlerSDARS.stationListHandler;
    }
    
    public void setPowerState(final int n) {
    }
    
    public void occupyCommonModels() {
        this.sdarsModelGroup.add(AbstractTuner.getModelPool().combiStationNameLabel);
    }
    
    public void releaseCommonModels() {
        this.sdarsModelGroup.remove(AbstractTuner.getModelPool().combiStationNameLabel);
    }
    
    public void scan(final int n) {
        switch (n) {
            case 1: {
                if (this.sdarsTuner.tunerDeactivated) {
                    AppTuner.getInstance().setScanMode(false);
                    return;
                }
                boolean b = false;
                if (GUIHandlerSDARS.stationListHandler.isCatFilterActive()) {
                    final int[] filterCatIds = GUIHandlerSDARS.stationListHandler.getFilterCatIds();
                    for (int i = 0; i < filterCatIds.length; ++i) {
                        if (SDARSTuner.activeStation.CategoryNumber == filterCatIds[i]) {
                            b = true;
                            break;
                        }
                    }
                }
                else {
                    b = true;
                }
                if (this.startingScanId == -1 && b) {
                    this.startingScanId = SDARSTuner.activeStation.SID;
                }
                AbstractTuner.getModelPool().tunSelectSDARSHKReturnChoice.setValue(1);
                AbstractTuner.getModelPool().funcSDARSScanButton.setPressed(true);
                AbstractTuner.getModelPool().sdarsStationList.removeHint(4);
                this.sdarsTuner.selectNextStation(true);
                AppTuner.getInstance().scanNms(TunerConfiguration.getTimeIntervallScanMode());
                break;
            }
            case 0: {
                this.startingScanId = -1;
                AbstractTuner.getModelPool().funcSDARSScanButton.setPressed(false);
                AbstractTuner.getModelPool().tunMainMenuScanChoice.setStatus(1);
                AbstractTuner.getModelPool().amDoubleTunerChoice.setValue(1);
                AbstractTuner.getModelPool().tunSelectAMScanHighlightChoice.setValue(0);
                AbstractTuner.getModelPool().tunSelectSDARSHKReturnChoice.setValue(2);
                Utilities.getSysApp().getModelBank().tunerTitleScanChoice.setValue(0);
                break;
            }
            default: {
                if (this.sdarsTuner.tunerDeactivated) {
                    GUIHandlerSDARS.stationListHandler.scanPaused = false;
                    AppTuner.getInstance().setScanMode(false);
                    return;
                }
                if (GUIHandlerSDARS.stationListHandler.linkingActive) {
                    GUIHandlerSDARS.stationListHandler.scanPaused = true;
                    return;
                }
                if (this.startingScanId == -1) {
                    this.startingScanId = SDARSTuner.activeStation.SID;
                }
                else if (this.startingScanId == SDARSTuner.activeStation.SID) {
                    AppTuner.getInstance().setScanMode(false);
                    this.startingScanId = -1;
                    return;
                }
                this.sdarsTuner.selectNextStation(true);
                break;
            }
        }
    }
    
    class ToolTipListRow extends ListRow
    {
        ToolTipListRow(final String s) {
            super(new ListCell[] { new TextListCell(s) });
        }
        
        public boolean equals(final Object o) {
            return false;
        }
    }
}
