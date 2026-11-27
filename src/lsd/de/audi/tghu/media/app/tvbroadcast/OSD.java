// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.tvbroadcast;

import org.dsi.ifc.tvtuner.ServiceInfo;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.tvbroadcast.asia.TVAsia;
import org.dsi.ifc.tvtuner.ProgramInfo;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;

public class OSD
{
    private static final ListCell multiChannelNone;
    private static final ListCell multiChannelProvided;
    public static final long HIDE_TIMER = 7000L;
    private static final byte COL_COUNT = 12;
    private final IntegerListCell osdHiddenCell;
    private final IntegerListCell osdVisibleCell;
    private final IntegerListCell designAnalogCell;
    private final IntegerListCell designDigitalCell;
    private final IntegerListCell designRadioCell;
    private final IntegerListCell epgOffCell;
    private final IntegerListCell epgOnCell;
    private final IntegerListCell ttOffCell;
    private final IntegerListCell ttOnCell;
    private final TextListCell emptyTextCell;
    private final IntegerListCell emptyIntegerCell;
    private final Timer timer;
    private final TVContent tv;
    private final ListModelApp list;
    private ProgramInfo activeProgram;
    
    OSD(final TVContent tv) {
        this.osdHiddenCell = new IntegerListCell(0);
        this.osdVisibleCell = new IntegerListCell(1);
        this.designAnalogCell = new IntegerListCell(0);
        this.designDigitalCell = new IntegerListCell(1);
        this.designRadioCell = new IntegerListCell(2);
        this.epgOffCell = new IntegerListCell(0);
        this.epgOnCell = new IntegerListCell(1);
        this.ttOffCell = new IntegerListCell(0);
        this.ttOnCell = new IntegerListCell(1);
        this.emptyTextCell = new TextListCell("");
        this.emptyIntegerCell = new IntegerListCell(-1);
        this.activeProgram = null;
        this.tv = tv;
        this.list = tv.modelBank.tvOsdList;
        this.list.setMaxColumns(12);
        this.list.setMaxRows(1);
        final ListCell[] cells = new ListCell[12];
        cells[0] = this.osdHiddenCell;
        cells[1] = this.designAnalogCell;
        cells[2] = this.emptyTextCell;
        cells[3] = this.emptyTextCell;
        cells[4] = this.emptyTextCell;
        cells[5] = this.epgOffCell;
        cells[6] = this.ttOffCell;
        cells[7] = this.emptyIntegerCell;
        cells[8] = OSD.multiChannelNone;
        cells[9] = this.emptyTextCell;
        cells[10] = new IntegerListCell(11);
        cells[11] = new IntegerListCell(TVAsia.REGION_ASIA ? 1 : 0);
        this.list.addRow(cells);
        this.timer = new Timer("Infobar", 5, tv.logger.timer, new OSDTimerListener(this), 7000L, true);
    }
    
    synchronized void update(final ProgramInfo activeProgram) {
        if (activeProgram == null) {
            this.tv.logger.main.log(100000, 132147);
            this.hide();
            return;
        }
        if (activeProgram.serviceInfo == null) {
            this.tv.logger.main.log(100000, 132148, activeProgram);
            this.hide();
            return;
        }
        final IntegerListCell design = this.getDesign(activeProgram);
        final TextListCell station = this.getStation(activeProgram.serviceInfo);
        final TextListCell epgQuickInfo = this.getEPGQuickInfo(activeProgram);
        final TextListCell time = this.getTime(activeProgram);
        final IntegerListCell epgAvailable = this.getEPGAvailable(activeProgram);
        final IntegerListCell videotext = this.getVideotext(activeProgram);
        final TextListCell tvNorm = this.getTVNorm(activeProgram.serviceInfo);
        final ListCell multiChannelIcon = this.getMultiChannelIcon(activeProgram);
        final IntegerListCell contentGroup = this.getContentGroup(activeProgram);
        final IntegerListCell asiaAudioChannel = this.getAsiaAudioChannel(activeProgram);
        try {
            final boolean b = !this.equals(this.activeProgram, activeProgram);
            final ListCell listCell = b ? this.osdVisibleCell : this.list.getCell(0, 0);
            this.list.beginTransaction();
            this.list.setCell(0, 0, listCell);
            this.list.setCell(0, 1, design);
            this.list.setCell(0, 2, station);
            this.list.setCell(0, 3, epgQuickInfo);
            this.list.setCell(0, 4, time);
            this.list.setCell(0, 5, epgAvailable);
            this.list.setCell(0, 6, videotext);
            this.list.setCell(0, 9, tvNorm);
            this.list.setCell(0, 8, multiChannelIcon);
            this.list.setCell(0, 10, contentGroup);
            this.list.setCell(0, 11, asiaAudioChannel);
            this.list.endTransaction();
            if (b) {
                this.timer.restart();
            }
            else {
                this.tv.logger.timer.log(10000000, 132149);
            }
        }
        catch (final Exception ex) {
            this.tv.logger.main.log(10000, 132150, activeProgram, ex);
            this.list.abortTransaction();
        }
        this.activeProgram = activeProgram;
    }
    
    synchronized void show() {
        if (this.activeProgram != null) {
            this.list.setCell(0, 0, this.osdVisibleCell);
            this.timer.restart();
        }
        else {
            this.tv.logger.main.log(100000, 132151);
            this.hide();
        }
    }
    
    synchronized void hide() {
        if (this.list.getCell(0, 1) != this.designRadioCell) {
            this.list.setCell(0, 0, this.osdHiddenCell);
        }
    }
    
    private TextListCell getTVNorm(ServiceInfo serviceInfo) {
        String string;
        switch (serviceInfo.normArea) {
            case 19: {
                string = "PAL_I";
                break;
            }
            case 21: {
                string = "SECAM_K1";
                break;
            }
            case 9: {
                string = "PAL_N";
                break;
            }
            case 34: {
                string = "NTSC_M";
                break;
            }
            case 32: {
                string = "PAL_BG";
                break;
            }
            case 7: {
                string = "PAL_B";
                break;
            }
            case 8: {
                string = "PAL_M";
                break;
            }
            case 1: {
                string = "PAL_BG";
                break;
            }
            case 37: {
                string = "PAL_I";
                break;
            }
            case 24: {
                string = "PAL_BG";
                break;
            }
            case 25: {
                string = "PAL_BG";
                break;
            }
            case 17: {
                string = "PAL_DK";
                break;
            }
            case 4: {
                string = "SECAM_DK";
                break;
            }
            case 5: {
                string = "SECAM_L";
                break;
            }
            case 20: {
                string = "SECAM_BG";
                break;
            }
            case 36: {
                string = "";
                break;
            }
            case 2: {
                string = "PAL_BG";
                break;
            }
            case 22: {
                string = "NTSC_M";
                break;
            }
            case 23: {
                string = "SECAM_BG";
                break;
            }
            case 16: {
                string = "PAL_BG";
                break;
            }
            case 6: {
                string = "NTSC_M";
                break;
            }
            case 35: {
                string = "SECAM_DK";
                break;
            }
            case 33: {
                string = "NTSC_M";
                break;
            }
            case 3: {
                string = "PAL_I";
                break;
            }
            case 18: {
                string = "PAL_DK";
                break;
            }
            default: {
                this.tv.logger.main.log(100000, 132152, (long)serviceInfo.normArea);
                string = "";
            }
        }
        return new TextListCell(string);
    }
    
    private TextListCell getStation(final ServiceInfo serviceInfo) {
        if (serviceInfo.name != null) {
            return new TextListCell(serviceInfo.name);
        }
        return this.emptyTextCell;
    }
    
    private TextListCell getEPGQuickInfo(final ProgramInfo programInfo) {
        if (programInfo.epgQuickInfo != null) {
            return new TextListCell(programInfo.epgQuickInfo);
        }
        return this.emptyTextCell;
    }
    
    private IntegerListCell getDesign(final ProgramInfo programInfo) {
        switch (programInfo.serviceInfo.tvtype) {
            case 2:
            case 6:
            case 8:
            case 10:
            case 12: {
                return this.designDigitalCell;
            }
            case 3:
            case 7:
            case 9:
            case 11:
            case 13: {
                return this.designRadioCell;
            }
            default: {
                return this.designAnalogCell;
            }
        }
    }
    
    private IntegerListCell getEPGAvailable(final ProgramInfo programInfo) {
        if (programInfo.epgFlag == 2) {
            return this.epgOnCell;
        }
        return this.epgOffCell;
    }
    
    private IntegerListCell getVideotext(final ProgramInfo programInfo) {
        if (programInfo.ttFlag == 2) {
            return this.ttOnCell;
        }
        return this.ttOffCell;
    }
    
    private TextListCell getTime(final ProgramInfo programInfo) {
        if (programInfo.nowStartTime == null || programInfo.nowStartTime.Hour == 99 || programInfo.nowStartTime.Minute == 99 || programInfo.nowEndTime == null || programInfo.nowEndTime.Hour == 99 || programInfo.nowEndTime.Minute == 99) {
            return this.emptyTextCell;
        }
        return new TextListCell(TVUtil.toString(programInfo.nowStartTime) + " - " + TVUtil.toString(programInfo.nowEndTime));
    }
    
    private IntegerListCell getContentGroup(ProgramInfo programInfo) {
        int n = TVUtil.toHMIContentGroup(programInfo.contentGroup);
        return new IntegerListCell(n);
    }
    
    private ListCell getMultiChannelIcon(final ProgramInfo programInfo) {
        if (programInfo.availableAudioFormat < 3) {
            return OSD.multiChannelNone;
        }
        return OSD.multiChannelProvided;
    }
    
    private IntegerListCell getAsiaAudioChannel(final ProgramInfo programInfo) {
        if (!TVAsia.REGION_ASIA) {
            return new IntegerListCell(0);
        }
        if (programInfo.availableAudioFormat < 3) {
            return new IntegerListCell(1);
        }
        switch (programInfo.selectedAudioFormat) {
            case 1: {
                return new IntegerListCell(2);
            }
            case 2: {
                return new IntegerListCell(3);
            }
            default: {
                return new IntegerListCell(1);
            }
        }
    }
    
    private boolean equals(final ProgramInfo programInfo, final ProgramInfo programInfo2) {
        try {
            return programInfo.serviceInfo.id == programInfo2.serviceInfo.id;
        }
        catch (final Exception ex) {
            return false;
        }
    }
    
    static {
        multiChannelNone = new IntegerListCell(-1);
        multiChannelProvided = new IntegerListCell(0);
    }
    
    private static class OSDTimerListener implements TimerListener
    {
        private final OSD osd;
        
        OSDTimerListener(final OSD osd) {
            this.osd = osd;
        }
        
        public void cancelTimer(final Timer timer) {
        }
        
        public void fireTimer(final Timer timer) {
            this.osd.hide();
        }
    }
}
