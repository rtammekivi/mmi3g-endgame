/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.LongListCell;
import de.audi.atip.hmi.model.ModelGroup;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.LabelModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.media.app.tvbroadcast.TVContent;
import de.audi.tghu.media.app.tvbroadcast.TVUtil;
import org.dsi.ifc.tvtuner.EPGFullInfo;
import org.dsi.ifc.tvtuner.EPGFullProgramInfo;
import org.dsi.ifc.tvtuner.EPGShortInfo;
import de.audi.atip.hmi.modelaccess.HMIModelApp;

public class EPG
implements ButtonListener,
ListListener,
TimerListener {
    private static final String TIME_FALLBACK_STRING = "--:--";
    private static final int STATUS_PROGRESS_VISIBLE = 0;
    private static final int STATUS_PROGRESS_HIDDEN = 1;
    private static final int COL_COUNT = 7;
    private static final int COL_STATION_NAME = 0;
    private static final int COL_START_TIME = 1;
    private static final int COL_PROGRAM_INFO = 2;
    private static final int COL_LLD = 3;
    private static final int COL_SERVICE_ID = 4;
    private static final int COL_SERVICE_TYPE = 5;
    private static final int COL_NOW_OR_NEXT = 6;
    private static final IntegerListCell EPG_NOW_INFO = new IntegerListCell(0);
    private static final IntegerListCell EPG_NEXT_INFO = new IntegerListCell(1);
    private static final ListCell LLD_STATIONNAME = new IntegerListCell(1);
    private static final ListCell LLD_NOW_NEXT_INFO = new IntegerListCell(0);
    private final TVContent tv;
    private final ListModelApp epgList;
    private final LabelModelApp epgDetailsLabel;
    private final LabelModelApp epgDetailsSubtitleLabel;
    private final ModelGroup epgDetailsModelGroup = new ModelGroup();
    private final Timer timerListPress;
    private final Timer timerDetailsLongPress;
    private final Timer timerProgressVisibility;
    private IntegerListCell activeNowOrNextInfo = EPG_NOW_INFO;
    private int selectedRow = -1;
    private long tunedServiceID = -1L;
    private int tunedServiceType = -1;

    EPG(TVContent tVContent) {
        this.tv = tVContent;
        this.epgList = this.tv.modelBank.epgDataList;
        this.epgDetailsLabel = this.tv.modelBank.epgDataLabel;
        this.epgDetailsSubtitleLabel = this.tv.modelBank.tvEpgDetailsSubtitleLabel;
        this.timerListPress = new Timer("EPGListPressTimer", 5, this.tv.logger.timer, this, 400L, true);
        this.timerDetailsLongPress = new Timer("EPGDetailsLongPressTimer", 5, this.tv.logger.timer, this, 400L, true);
        this.timerProgressVisibility = new Timer("EPGProgressTimer", 5, this.tv.logger.timer, this, 30000L, true);
        this.epgList.setListListener(this);
        this.epgList.setMaxColumns(7);
        this.tv.modelBank.tvEpgDetailsButton.setButtonListener(this);
        this.tv.modelBank.mediaTvEPGListInfoList.setMaxColumns(2);
        this.tv.modelBank.mediaTvEPGListInfoList.setMaxRows(1);
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell("");
        listCellArray[1] = new IntegerListCell(11);
        this.tv.modelBank.mediaTvEPGListInfoList.addRow(listCellArray);
        this.epgDetailsModelGroup.add(this.epgDetailsLabel);
        this.epgDetailsModelGroup.add(this.epgDetailsSubtitleLabel);
        this.epgDetailsModelGroup.add(this.tv.modelBank.mediaTvEPGListInfoList);
    }

    void enable(boolean bl) {
        this.tv.dsi.enableEPG(bl);
    }

    void updateEPGList(EPGShortInfo[] ePGShortInfoArray) {
        try {
            this.epgList.beginTransaction();
            this.epgList.clear();
            this.epgList.setMaxRows(3 * ePGShortInfoArray.length);
            for (int i = 0; i < ePGShortInfoArray.length; ++i) {
                EPGShortInfo ePGShortInfo = ePGShortInfoArray[i];
                if (ePGShortInfo == null || ePGShortInfo.NowProgramInfo == null || ePGShortInfo.NextProgramInfo == null) {
                    this.tv.logger.dsi.log(10000, 132163, (Object)ePGShortInfo);
                    continue;
                }
                LongListCell longListCell = new LongListCell(ePGShortInfo.id);
                IntegerListCell integerListCell = new IntegerListCell(ePGShortInfo.tvtype);
                TextListCell textListCell = new TextListCell(ePGShortInfo.stationName);
                ListCell[] listCellArray = new ListCell[7];
                listCellArray[3] = LLD_STATIONNAME;
                listCellArray[0] = textListCell;
                listCellArray[4] = longListCell;
                listCellArray[5] = integerListCell;
                listCellArray[6] = EPG_NOW_INFO;
                ListCell[] listCellArray2 = new ListCell[7];
                listCellArray2[3] = LLD_NOW_NEXT_INFO;
                listCellArray2[0] = textListCell;
                listCellArray2[1] = new TextListCell(TVUtil.toString(ePGShortInfo.NowProgramInfo.startTime, TIME_FALLBACK_STRING));
                listCellArray2[2] = new TextListCell(ePGShortInfo.NowProgramInfo.programInfo);
                listCellArray2[4] = longListCell;
                listCellArray2[5] = integerListCell;
                listCellArray2[6] = EPG_NOW_INFO;
                ListCell[] listCellArray3 = new ListCell[7];
                listCellArray3[3] = LLD_NOW_NEXT_INFO;
                listCellArray3[0] = textListCell;
                listCellArray3[1] = new TextListCell(TVUtil.toString(ePGShortInfo.NextProgramInfo.startTime, TIME_FALLBACK_STRING));
                listCellArray3[2] = new TextListCell(ePGShortInfo.NextProgramInfo.programInfo);
                listCellArray3[4] = longListCell;
                listCellArray3[5] = integerListCell;
                listCellArray3[6] = EPG_NEXT_INFO;
                this.epgList.addRow(listCellArray);
                this.epgList.addRow(listCellArray2);
                this.epgList.addRow(listCellArray3);
            }
            this.epgList.endTransaction();
            this.updateSelectedService(this.tunedServiceID, this.tunedServiceType);
        }
        catch (Exception exception) {
            this.tv.logger.main.log(10000, 132164, (Throwable)exception);
            this.epgList.abortTransaction();
        }
    }

    void updateEPGPDetails(EPGFullInfo ePGFullInfo) {
        this.updateEPGDetailScreen(ePGFullInfo);
    }

    void updateEPGProgress(byte b) {
        int i = b != 100 ? 0 : 1;
        if (i != this.tv.modelBank.tvEpgProgressChoice.getStatus()) {
            this.tv.modelBank.tvEpgProgressChoice.setStatus(i);
        }
        if (b == 0) {
            this.timerProgressVisibility.restart();
        } else if (this.timerProgressVisibility.isRunning()) {
            this.timerProgressVisibility.cancel();
        }
    }

    void updateSelectedService(final long tunedServiceID, final int tunedServiceType) {
        this.tunedServiceID = tunedServiceID;
        this.tunedServiceType = tunedServiceType;
        int selected = -1;
        final int length = this.epgList.getLength();
        int i = 0;
        try {
            while (i < length) {
                final long value = ((LongListCell)this.epgList.getCell(i, 4)).getValue();
                final int value2 = ((IntegerListCell)this.epgList.getCell(i, 5)).getValue();
                if (value == tunedServiceID && value2 == tunedServiceType) {
                    selected = i;
                    break;
                }
                i += 3;
            }
        }
        catch (final Exception ex) {
            this.tv.logger.main.log(1000000, 132165, tunedServiceID, tunedServiceType);
        }
        this.tv.logger.main.log(10000000, 132166, this.tunedServiceID, this.tunedServiceType, selected);
        this.epgList.setSelected(selected);
    }

    public void clearDetailData() {
        this.tv.logger.main.log(10000000, "EPG.clearDetailData()");
        this.tv.modelBank.mediaTvEPGListInfoList.setCell(0, 0, new TextListCell(""));
        this.tv.modelBank.mediaTvEPGListInfoList.setCell(0, 1, new IntegerListCell(11));
        this.epgDetailsSubtitleLabel.setText("");
        this.epgDetailsLabel.setText("");
        this.epgDetailsModelGroup.flush();
    }

    public void itemSelected(int n, int n2, int n3) {
        this.tv.logger.hmi.log(10000000, 132167, (long)n, (long)n2);
        this.selectedRow = n2;
        this.timerListPress.restart();
    }

    public void itemReleased(int n, int n2, int n3) {
        this.tv.logger.hmi.log(10000000, 132168, (long)n, (long)n2);
        this.timerListPress.cancel();
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void keyPressed(int n) {
        this.tv.logger.hmi.log(10000000, 132169, (long)n);
        this.timerDetailsLongPress.restart();
    }

    public void keyReleased(int n) {
        this.tv.logger.hmi.log(10000000, 132170, (long)n);
        this.timerDetailsLongPress.cancel();
    }

    public void keyTyped(int n) {
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.timerListPress) || timer.equals(this.timerDetailsLongPress)) {
            int n = this.selectedRow;
            try {
                long l = ((LongListCell)this.epgList.getCell(n, 4)).getValue();
                int n2 = ((IntegerListCell)this.epgList.getCell(n, 5)).getValue();
                this.tv.logger.main.log(10000000, 132171, l, (long)n2);
                this.tv.dsi.selectService(l, n2);
            }
            catch (Exception exception) {
                this.tv.logger.main.log(10000, 132172, (Throwable)exception);
            }
        } else if (timer.equals(this.timerProgressVisibility)) {
            this.tv.logger.main.log(10000000, 132173);
            this.updateEPGProgress((byte)100);
        }
    }

    public void cancelTimer(Timer timer) {
        if (timer.equals(this.timerListPress)) {
            int n = this.selectedRow;
            this.activeNowOrNextInfo = (IntegerListCell)this.epgList.getCell(n, 6);
            long l = ((LongListCell)this.epgList.getCell(n, 4)).getValue();
            this.tv.logger.main.log(10000000, 132174, (long)n, l);
            IntegerListCell integerListCell = (IntegerListCell)this.epgList.getCell(n, 5);
            this.tv.dsi.getEPGDetailData(l, integerListCell.getValue());
            this.epgList.fireEvent(0);
        }
    }

    private void updateEPGDetailScreen(EPGFullInfo ePGFullInfo) {
        EPGFullProgramInfo ePGFullProgramInfo = this.activeNowOrNextInfo == EPG_NOW_INFO ? ePGFullInfo.NowProgramInfo : ePGFullInfo.NextProgramInfo;
        StringBuffer stringBuffer = new StringBuffer(22);
        try {
            if (this.selectedRow != -1) {
                stringBuffer.append(((TextListCell)this.epgList.getCell(this.selectedRow, 0)).getText());
                stringBuffer.append(' ');
                stringBuffer.append(TVUtil.toString(ePGFullProgramInfo.shortInfo.startTime, TIME_FALLBACK_STRING));
            }
        }
        catch (Exception exception) {
            stringBuffer = new StringBuffer("");
        }
        String string = ePGFullProgramInfo.shortInfo.programInfo != null ? ePGFullProgramInfo.shortInfo.programInfo : "";
        int n = 11;
        StringBuffer stringBuffer2 = new StringBuffer(1100);
        stringBuffer2.append(ePGFullProgramInfo.epgPage1 != null ? ePGFullProgramInfo.epgPage1 : "");
        stringBuffer2.append(ePGFullProgramInfo.epgPage2 != null ? ePGFullProgramInfo.epgPage2 : "");
        stringBuffer2.append(ePGFullProgramInfo.epgPage3 != null ? ePGFullProgramInfo.epgPage3 : "");
        stringBuffer2.append(ePGFullProgramInfo.epgPage4 != null ? ePGFullProgramInfo.epgPage4 : "");
        this.tv.modelBank.mediaTvEPGListInfoList.setCell(0, 0, new TextListCell(string));
        this.tv.modelBank.mediaTvEPGListInfoList.setCell(0, 1, new IntegerListCell(n));
        this.epgDetailsSubtitleLabel.setText(stringBuffer.toString());
        this.epgDetailsLabel.setText(stringBuffer2.toString());
        this.epgDetailsModelGroup.flush();
    }
}

