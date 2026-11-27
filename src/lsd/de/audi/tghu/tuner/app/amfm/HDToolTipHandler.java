/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.tuner.app.amfm;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.tghu.tuner.app.AbstractTuner;
import de.audi.tghu.tuner.app.TunerModelBank;
import de.audi.tghu.tuner.app.TunerStatus;
import de.audi.tghu.tuner.app.Utilities;
import de.audi.tghu.tuner.app.amfm.AMFMTuner;
import de.audi.tghu.tuner.app.amfm.HDStatusHandler;
import org.dsi.ifc.amfmtuner.AdditionalStationInfo;

public class HDToolTipHandler
implements TooltipListener {
    HDStatusHandler hdStateFM;
    HDStatusHandler hdStateAM;
    public static LogChannel logTunerAmFmHD;

    public HDToolTipHandler() {
        AbstractTuner.getModelPool().tunHdStationlistTooltip.setMaxRows(4);
        AbstractTuner.getModelPool().tunHdStationlistTooltip.setMaxColumns(1);
        AbstractTuner.getModelPool().tunHdStationlistTooltip.setListener(this);
        this.hdStateFM = AMFMTuner.getHDStatusHandlerFM();
        this.hdStateAM = AMFMTuner.getHDStatusHandlerAM();
        logTunerAmFmHD = Utilities.getLogChannel("App.Tuner.AMFM.HD");
    }

    public void tooltipDataRequested(int n, int n2, int n3, boolean bl) {
        HDStatusHandler hDStatusHandler;
        int n4 = AbstractTuner.getBandState().getActiveTuner();
        if (n4 == 1) {
            hDStatusHandler = this.hdStateFM;
        } else {
            hDStatusHandler = this.hdStateAM;
        }
        TunerModelBank tunerModelBank = AbstractTuner.getModelPool();
        if (TunerStatus.hdInfo && TunerStatus.hdModeOn && n3 == ((ListModelApp)tunerModelBank.getModel(n2)).getSelected()) {
            AdditionalStationInfo additionalStationInfo = hDStatusHandler.getAddStInfo();
            if (!additionalStationInfo.digitalAudioPlaying) {
                logTunerAmFmHD.log(10000000, "HDToolTipHandler: don't show tooltip because no digitalAudioPlaying");
                return;
            }
            int n5 = 0;
            String string4;
            String string3 = additionalStationInfo.getStationName();
            if (string3.trim().length() == 0) {
                logTunerAmFmHD.log(10000000, "HDToolTipHandler: don't show tooltip because name empty");
                return;
            }
            if (n4 == 1) {
                string4 = Utilities.kHzToMHz(hDStatusHandler.getStation().frequency) + " " + hDStatusHandler.getPlayingHDExtension() + " " + additionalStationInfo.getStationName();
            } else {
                string4 = hDStatusHandler.getStation().frequency + " " + additionalStationInfo.getStationName() + " HD";
            }
            String string5 = additionalStationInfo.getArtistName().trim();
            if (string5.length() == 0) {
                string5 = "-";
                ++n5;
            }
            String string2 = additionalStationInfo.getSongTitle().trim();
            if (string2.length() == 0) {
                string2 = "-";
                ++n5;
            }
            String string = additionalStationInfo.getAlbumTitle().trim();
            ListRow[] listRowArray;
            if (string.length() == 0) {
                listRowArray = new ListRow[3];
                ++n5;
            } else {
                listRowArray = new ListRow[4];
                listRowArray[3] = new ToolTipListRow(string);
            }
            listRowArray[0] = new ToolTipListRow(string4);
            listRowArray[1] = new ToolTipListRow(string5);
            listRowArray[2] = new ToolTipListRow(string2);
            ((ListModelApp)tunerModelBank.getModel(10152)).addHint(4);
            AbstractTuner.getModelPool().tunHdStationlistTooltip.setData(listRowArray);
            AbstractTuner.getModelPool().tunHdStationlistTooltip.setStatus(1);
        }
    }

    public void tooltipDataRequested(int n, int n2, ListRow listRow, boolean bl) {
    }

    public void tooltipHidden(int n, int n2) {
    }

    public void tooltipVisible(int n, int n2) {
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

