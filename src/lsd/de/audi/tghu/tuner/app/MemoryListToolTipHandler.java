/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app;

import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ObjectListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.app.TunerObjectContainer;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.HDStatusHandler;
import de.audi.tghu.tuner.app.sdars.SDARSStationListHandler;
import de.audi.tghu.tuner.app.sdars.SDARSTuner;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;
import org.dsi.ifc.sdarstuner.RadioText;
import org.dsi.ifc.sdarstuner.StationInfo;

public class MemoryListToolTipHandler
implements TooltipListener {
    private static final int STATION_INVALID = -1;
    private static final int STATION_HD_ACTIVE = -2;
    HDStatusHandler hdStateFM;
    HDStatusHandler hdStateAM;
    SDARSTuner tunerSDARS;
    boolean sdarsAvailable = false;
    private volatile int activeTooltipStationNumber = -1;
    private boolean tooltipVisible;
    private ListRow[] currentToolTipData;
    private boolean amFmInitialized = false;

    public MemoryListToolTipHandler() {
        AbstractTuner.getModelPool().memoryListStationTooltip.setMaxRows(4);
        AbstractTuner.getModelPool().memoryListStationTooltip.setMaxColumns(1);
        AbstractTuner.getModelPool().memoryListStationTooltip.setListener(this);
    }

    public void initAMFMPart(HDStatusHandler hDStatusHandler, HDStatusHandler hDStatusHandler2) {
        this.hdStateFM = hDStatusHandler;
        this.hdStateAM = hDStatusHandler2;
        this.amFmInitialized = true;
    }

    public void initSDARSPart(SDARSTuner sDARSTuner) {
        this.tunerSDARS = sDARSTuner;
        this.sdarsAvailable = true;
    }

    public void tooltipDataRequested(final int n, final int n2, final int n3, final boolean b) {
        final ListCell[] array = new ListCell[16];
        final ListModelApp listModelApp = (ListModelApp)AbstractTuner.getModelPool().getModel(10064);
        listModelApp.getRow(n3, array);
        final int value = ((IntegerListCell)array[1]).getValue();
        final boolean b2 = ((IntegerListCell)array[11]).getValue() == 1;
        final int selected = listModelApp.getSelected();
        final TunerModelBank modelPool = AbstractTuner.getModelPool();
        if (this.amFmInitialized && TunerStatus.hdInfo && TunerStatus.hdModeOn && value == 1 && selected == n3) {
            final ListRow[] generateToolTipContentAMFM = this.generateToolTipContentAMFM(this.hdStateFM, value);
            if (generateToolTipContentAMFM != null) {
                ((ListModelApp)modelPool.getModel(10064)).addHint(4);
                AbstractTuner.getModelPool().memoryListStationTooltip.setData(generateToolTipContentAMFM);
                AbstractTuner.getModelPool().memoryListStationTooltip.setStatus(1);
                this.setActiveTooltipStationNumber(-2);
            }
            else {
                this.setActiveTooltipStationNumber(-1);
            }
        }
        else if (this.amFmInitialized && TunerStatus.hdInfo && TunerStatus.hdModeOn && value == 2 && selected == n3) {
            final ListRow[] generateToolTipContentAMFM2 = this.generateToolTipContentAMFM(this.hdStateAM, value);
            if (generateToolTipContentAMFM2 != null) {
                ((ListModelApp)modelPool.getModel(10064)).addHint(4);
                AbstractTuner.getModelPool().memoryListStationTooltip.setData(generateToolTipContentAMFM2);
                AbstractTuner.getModelPool().memoryListStationTooltip.setStatus(1);
                this.setActiveTooltipStationNumber(-2);
            }
            else {
                this.setActiveTooltipStationNumber(-1);
            }
        }
        else if (this.sdarsAvailable && !TunerStatus.sdarsTooltipDisabled && value == 7 && b2) {
            if (!((SDARSStationListHandler)SDARSTuner.getInstance().getGUIHandler().getStationListHandler()).linkingActive && !this.tunerSDARS.tunerDeactivated) {
                final TunerObjectContainer tunerObjectContainer = (TunerObjectContainer)((ObjectListCell)listModelApp.getCell(n3, 7)).value;
                if (tunerObjectContainer != null && tunerObjectContainer.type == 5) {
                    final StationInfo sdarsService = tunerObjectContainer.getSDARSService();
                    if (sdarsService.Subsription == 2) {
                        final RadioText pdTforStation = this.tunerSDARS.getPDTforStation(sdarsService.StationNumber);
                        if (pdTforStation != null) {
                            final ListRow[] generateToolTipContent = this.generateToolTipContent(pdTforStation, sdarsService.FullLabel);
                            if (generateToolTipContent != null) {
                                this.setActiveTooltipStationNumber(sdarsService.StationNumber);
                                listModelApp.addHint(4);
                                AbstractTuner.getModelPool().memoryListStationTooltip.setData(generateToolTipContent);
                                this.setCurrentToolTipData(generateToolTipContent);
                                AbstractTuner.getModelPool().memoryListStationTooltip.setStatus(1);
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
            if (this.sdarsAvailable) {
                this.clearToolTip();
            }
            this.setActiveTooltipStationNumber(-1);
        }
    }

    private ListRow[] generateToolTipContentAMFM(HDStatusHandler hDStatusHandler, int n) {
        AdditionalStationInfo additionalStationInfo = hDStatusHandler.getAddStInfo();
        if (!additionalStationInfo.digitalAudioPlaying) {
            AbstractTuner.logTunerAmFmHD.log(10000000, "HDToolTipHandler: don't show tooltip because no digitalAudioPlaying");
            return null;
        }
        String string4;
        String string3 = additionalStationInfo.getStationName();
        if (string3.trim().length() == 0) {
            AbstractTuner.logTunerAmFmHD.log(10000000, "HDToolTipHandler: don't show tooltip because name empty");
            return null;
        }
        if (n == 1) {
            string4 = Utilities.kHzToMHz(hDStatusHandler.getStation().frequency) + " " + hDStatusHandler.getPlayingHDExtension() + " " + additionalStationInfo.getStationName();
        } else {
            string4 = hDStatusHandler.getStation().frequency + " HD " + additionalStationInfo.getStationName();
        }
        String string5 = additionalStationInfo.getArtistName().trim();
        if (string5.length() == 0) {
            string5 = "-";
        }
        String string2 = additionalStationInfo.getSongTitle().trim();
        if (string2.length() == 0) {
            string2 = "-";
        }
        String string = additionalStationInfo.getAlbumTitle().trim();
        ListRow[] listRowArray;
        if (string.length() == 0) {
            listRowArray = new ListRow[3];
        } else {
            listRowArray = new ListRow[4];
            listRowArray[3] = new ToolTipListRow(string);
        }
        listRowArray[0] = new ToolTipListRow(string4);
        listRowArray[1] = new ToolTipListRow(string5);
        listRowArray[2] = new ToolTipListRow(string2);
        return listRowArray;
    }

    public void tooltipDataRequested(int n, int n2, ListRow listRow, boolean bl) {
        AbstractTuner.logTunerDd.log(10000000, "tooltipDataRequested ListRow xx terminal %1");
    }

    public void tooltipHidden(int n, int n2) {
        AbstractTuner.logTunerDd.log(10000000, "tooltipHidden ");
        this.setTooltipVisible(false);
        this.setActiveTooltipStationNumber(-1);
    }

    public void tooltipVisible(int n, int n2) {
        AbstractTuner.logTunerDd.log(10000000, "tooltipVisible");
        this.setTooltipVisible(true);
    }

    public void setActiveTooltipStationNumber(int n) {
        this.activeTooltipStationNumber = n;
    }

    public int getActiveTooltipStationNumber() {
        return this.activeTooltipStationNumber;
    }

    public void setTooltipVisible(boolean bl) {
        this.tooltipVisible = bl;
    }

    private boolean isTooltipVisible() {
        return this.tooltipVisible;
    }

    public void setCurrentToolTipData(ListRow[] listRowArray) {
        this.currentToolTipData = listRowArray;
    }

    ListRow[] getCurrentToolTipData() {
        return this.currentToolTipData;
    }

    public void clearToolTip() {
        ((ListModelApp)((Object)AbstractTuner.getModelPool().getModel(10064))).removeHint(4);
        AbstractTuner.getModelPool().memoryListStationTooltip.clear();
        this.setActiveTooltipStationNumber(-1);
        this.setCurrentToolTipData(null);
    }

    public void resetTooltip() {
        ListModelApp listModelApp = (ListModelApp)((Object)AbstractTuner.getModelPool().getModel(10064));
        int n = listModelApp.getSelected();
        if (n != -1) {
            listModelApp.removeHint(4);
            listModelApp.setSelected(n);
            listModelApp.addHint(4);
        }
    }

    public void updateHDTooltip() {
        int n;
        if (this.getActiveTooltipStationNumber() == -2 && (n = ((ListModelApp)((Object)AbstractTuner.getModelPool().getModel(10064))).getSelected()) != -1) {
            AbstractTuner.logTunerDd.log(10000000, "caling tooltipDataRequested by myself");
            this.tooltipDataRequested(10064, 10064, n, false);
        }
    }

    public ListRow[] generateToolTipContent(RadioText radioText, String string) {
        ListRow[] listRowArray;
        SDARSTuner.getInstance().logRadioText.log(100000000, "generateTooltipContent for text %1 and station %2", (Object)radioText, (Object)string);
        if (!radioText.Composer.trim().equals("")) {
            listRowArray = new ListRow[4];
            listRowArray[3] = new ToolTipListRow(radioText.Composer);
        } else {
            listRowArray = new ListRow[3];
        }
        StringBuffer stringBuffer = new StringBuffer();
        stringBuffer.append(Utilities.getFormatedStationNumber(radioText.StationNumber));
        stringBuffer.append(": ");
        stringBuffer.append(string);
        listRowArray[0] = new ToolTipListRow(stringBuffer.toString());
        listRowArray[1] = new ToolTipListRow(radioText.LongArtistName);
        listRowArray[2] = new ToolTipListRow(radioText.LongProgramTitle);
        return listRowArray;
    }

    class ToolTipListRow
    extends ListRow {
        ToolTipListRow(String string) {
            super(new ListCell[]{new TextListCell(string)});
        }

        public boolean equals(Object object) {
            return false;
        }
    }
}

