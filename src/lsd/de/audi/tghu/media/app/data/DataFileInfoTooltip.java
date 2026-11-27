// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.model.TooltipModel;
import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.TooltipListener;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaModelBank;

class DataFileInfoTooltip
{
    private static final int ROW_TITLE = 0;
    private static final int ROW_ARTIST = 1;
    private static final int ROW_ALBUM = 2;
    private final DataContent content;
    private final AbstractDataList list;
    private MediaModelBank modelBank;
    private Logger logger;
    private ModelListener modelListener;
    private boolean visible;
    private DataListRow tooltipListRow;
    
    public DataFileInfoTooltip(final DataContent content, final AbstractDataList list) {
        this.modelListener = new ModelListener();
        this.visible = false;
        this.content = content;
        this.list = list;
        this.logger = content.getLogger();
        this.modelBank = content.getModelBank();
        this.initModels();
    }
    
    private void initModels() {
        this.modelBank.dataTrackInfoTooltip.setListener(this.modelListener);
        this.modelBank.dataTrackInfoTooltip.setMaxColumns(3);
        this.modelBank.dataTrackInfoTooltip.setMaxRows(3);
    }
    
    public boolean isVisible() {
        return this.visible;
    }
    
    public void clear() {
        this.modelBank.dataTrackInfoTooltip.clear();
        this.tooltipListRow = null;
    }
    
    public void setEnabled(final boolean status) {
        this.modelBank.dataTrackInfoTooltip.setStatus(status ? 1 : 0);
    }
    
    public boolean isEnabled() {
        return this.modelBank.dataTrackInfoTooltip.getStatus() == 1;
    }
    
    public void setCorruptedTrackInfo(final String titleInfo) {
        final TooltipRow[] data = new TooltipRow[2];
        data[0] = new TooltipRow();
        data[0].setTitleInfo(titleInfo);
        data[1] = new TooltipRow();
        data[1].setCorrupted();
        this.modelBank.dataTrackInfoTooltip.setData(data);
    }
    
    public void setDRMprotectedTrackInfo(final String titleInfo) {
        final TooltipRow[] data = new TooltipRow[2];
        data[0] = new TooltipRow();
        data[0].setTitleInfo(titleInfo);
        data[1] = new TooltipRow();
        data[1].setDRMprotected();
        this.modelBank.dataTrackInfoTooltip.setData(data);
    }
    
    public void setTrackInfo(final String s, final String s2, final String s3) {
        this.setTrackInfo(s, s2, s3, null);
    }
    
    public void setTrackInfo(String str, String str2, String str3, String str4) {
        TooltipRow[] tooltipRowArr = new TooltipRow[3];
        tooltipRowArr[0] = new TooltipRow();
        tooltipRowArr[0].setTitleInfo(str, str4);
        tooltipRowArr[1] = new TooltipRow();
        if (str2 != null) {
            tooltipRowArr[1].setArtistInfo(str2);
        } else {
            tooltipRowArr[1].setArtistInfo("-");
        }
        tooltipRowArr[2] = new TooltipRow();
        if (str3 != null) {
            tooltipRowArr[2].setAlbumInfo(str3);
        } else {
            tooltipRowArr[2].setAlbumInfo("-");
        }
        this.modelBank.dataTrackInfoTooltip.setData(tooltipRowArr);
    }
    
    public void updatePlaytime(final String text) {
        if (((TooltipModel)this.modelBank.dataTrackInfoTooltip).getLength() != 0) {
            final TextListCell textListCell = (TextListCell)((TooltipModel)this.modelBank.dataTrackInfoTooltip).getCell(0, 2);
            if (text == null || !text.equals(textListCell.getText())) {
                textListCell.setText(text);
                this.modelBank.dataTrackInfoTooltip.updateData(0, 2, textListCell);
            }
        }
    }
    
    private class ModelListener implements TooltipListener
    {
        public void tooltipDataRequested(final int n, final int n2, final int n3, final boolean b) {
            DataFileInfoTooltip.this.logger.hmi.log(10000000, 131767, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
        }
        
        public void tooltipDataRequested(final int n, final int n2, final ListRow listRow, final boolean b) {
            DataFileInfoTooltip.this.logger.hmi.log(10000000, 131767, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
            switch (n) {
                case 20043: {
                    final DataListRow dataListRow = (DataListRow)listRow;
                    if (dataListRow == null) {
                        return;
                    }
                    if (!dataListRow.equals(DataFileInfoTooltip.this.tooltipListRow)) {
                        DataFileInfoTooltip.this.tooltipListRow = dataListRow;
                        if (!dataListRow.isFileEntry()) {
                            DataFileInfoTooltip.this.clear();
                            return;
                        }
                        if (dataListRow.isDRMprotected()) {
                            DataFileInfoTooltip.this.logger.hmi.log(10000000, "tooltipDataRequested(): setDRMProtectedTrackInfo");
                            String drMprotectedTrackInfo = dataListRow.getTitle();
                            if (drMprotectedTrackInfo == null || drMprotectedTrackInfo.length() == 0) {
                                drMprotectedTrackInfo = dataListRow.getFileName();
                            }
                            DataFileInfoTooltip.this.setDRMprotectedTrackInfo(drMprotectedTrackInfo);
                            break;
                        }
                        if (dataListRow.isCorrupted()) {
                            DataFileInfoTooltip.this.logger.hmi.log(10000000, "tooltipDataRequested(): setCorruptedTrackInfo");
                            String corruptedTrackInfo = dataListRow.getTitle();
                            if (corruptedTrackInfo == null || corruptedTrackInfo.length() == 0) {
                                corruptedTrackInfo = dataListRow.getFileName();
                            }
                            DataFileInfoTooltip.this.setCorruptedTrackInfo(corruptedTrackInfo);
                            break;
                        }
                        final long entryID = dataListRow.getEntryID();
                        if (DataFileInfoTooltip.this.content.currentTrackComparator.equals(dataListRow)) {
                            DataFileInfoTooltip.this.content.requestDetailInfo(entryID);
                        }
                    }
                    break;
                }
                default: {
                    DataFileInfoTooltip.this.logger.hmi.log(100000, 131768, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
                    break;
                }
            }
        }
        
        public void tooltipVisible(final int n, final int n2) {
            DataFileInfoTooltip.this.logger.hmi.log(10000000, 131769, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
            switch (n) {
                case 20043: {
                    if (!DataFileInfoTooltip.this.visible && DataFileInfoTooltip.this.list.focusedCurrentTrack()) {
                        final MainDataListRow mainDataListRow = (MainDataListRow)DataFileInfoTooltip.this.list.getRow(DataFileInfoTooltip.this.content.currentTrackComparator);
                        if (mainDataListRow != null && mainDataListRow.setPlayTime("")) {
                            DataFileInfoTooltip.this.list.updateRow(mainDataListRow);
                            DataFileInfoTooltip.this.content.listModelGroup.flush();
                        }
                    }
                    DataFileInfoTooltip.this.visible = true;
                    break;
                }
                default: {
                    DataFileInfoTooltip.this.logger.hmi.log(100000, 131770, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
                    break;
                }
            }
        }
        
        public void tooltipHidden(final int n, final int n2) {
            DataFileInfoTooltip.this.logger.hmi.log(10000000, 131771, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
            switch (n) {
                case 20043: {
                    if (DataFileInfoTooltip.this.visible && DataFileInfoTooltip.this.content.isBrowsingPlaybackFolder()) {
                        final MainDataListRow mainDataListRow = (MainDataListRow)DataFileInfoTooltip.this.list.getRow(DataFileInfoTooltip.this.content.currentTrackComparator);
                        if (mainDataListRow != null && mainDataListRow.setPlayTime(DataFileInfoTooltip.this.modelBank.mp3TimeLabel.getText())) {
                            DataFileInfoTooltip.this.list.updateRow(mainDataListRow);
                            DataFileInfoTooltip.this.content.listModelGroup.flush();
                        }
                    }
                    DataFileInfoTooltip.this.visible = false;
                    DataFileInfoTooltip.this.tooltipListRow = null;
                    break;
                }
                default: {
                    DataFileInfoTooltip.this.logger.hmi.log(100000, 131772, DataFileInfoTooltip.this.content.CONTENT_NAME, n);
                    break;
                }
            }
        }
    }
    
    private static class TooltipRow extends ListRow
    {
        public static final int COLUMNS = 3;
        public static final int COL_RECORD_SET = 0;
        public static final int COL_INFO = 1;
        public static final int COL_PLAY_TIME = 2;
        private static final int REC_SET_CORRUPTED = 0;
        private static final int REC_SET_DRM_PROTECTED = 1;
        private static final int REC_SET_TITLE = 2;
        private static final int REC_SET_ARTIST = 3;
        private static final int REC_SET_ALBUM = 4;
        
        public TooltipRow() {
            ListCell[] listCellArray = new ListCell[3];
            listCellArray[0] = new IntegerListCell(2);
            listCellArray[1] = new TextListCell("");
            listCellArray[2] = new TextListCell("");
            this.setCells(listCellArray);
        }
        
        public void setCorrupted() {
            this.setInfo(0, "corrupted", "");
        }
        
        public void setDRMprotected() {
            this.setInfo(1, "DRM protected", "");
        }
        
        public void setTitleInfo(final String s, final String s2) {
            this.setInfo(2, s, s2);
        }
        
        public void setTitleInfo(final String s) {
            this.setTitleInfo(s, "");
        }
        
        public void setArtistInfo(final String s) {
            this.setInfo(3, s, "");
        }
        
        public void setAlbumInfo(final String s) {
            this.setInfo(4, s, "");
        }
        
        private void setInfo(final int value, final String text, final String text2) {
            ((IntegerListCell)super.cells[0]).setValue(value);
            ((TextListCell)super.cells[1]).setText(text);
            ((TextListCell)super.cells[2]).setText(text2);
        }
        
        public boolean equals(final Object o) {
            return false;
        }
    }
}
