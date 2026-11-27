// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.model.ListRow;
import de.audi.atip.hmi.model.ListRowComparator;
import de.audi.atip.hmi.modelaccess.TooltipModelApp;
import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.content.FastScrollingHandler;

public class MainDataList extends AbstractDataList
{
    protected final FastScrollingHandler fsHandler;
    
    public MainDataList(final DataContent dataContent) {
        super(0, "main", 1, dataContent, dataContent.getModelBank().dataDynamicList);
        this.fsHandler = new FastScrollingHandler(0, new FastScrollingListener(), dataContent, dataContent.logger, 20121, 20122, super.modelBank.dataFastScrolling, super.modelBank.dataFastscrollLabel, super.modelBank.dataFastScrollingTriggerButton, super.modelBank.dataFastScrollingReturnButton);
        super.tooltip = new DataFileInfoTooltip(dataContent, this);
        super.modelBank.dataDynamicList.setListListener(super.modelListener);
        super.modelBank.dataDynamicList.setMaxColumns(6);
        super.modelBank.dataDynamicList.setThreshold(-1, -1);
        super.modelBank.dataDynamicList.jumpToStartOfListSupported(false);
        super.modelBank.dataDynamicList.jumpToEndOfListSupported(false);
    }
    
    protected int getVisibleLines() {
        return 5;
    }
    
    public TooltipModelApp getTooltipModel() {
        return super.modelBank.dataTrackInfoTooltip;
    }
    
    public void updatePlaytime(final String s) {
        if (super.content.isBrowsingPlaybackFolder() || s.length() == 0) {
            final MainDataListRow mainDataListRow = (MainDataListRow)super.listModel.getRow(super.content.currentTrackComparator);
            if (mainDataListRow != null) {
                String playTime = "";
                if (!super.tooltip.isVisible() || !super.focusedRowComparator.equals(super.content.currentTrackComparator) || s.length() == 0) {
                    playTime = s;
                }
                if (mainDataListRow.setPlayTime(playTime)) {
                    super.listModel.updateRow(mainDataListRow);
                }
            }
        }
        if (super.content.isBrowsingPlaybackFolder() && super.focusedRowComparator.equals(super.content.currentTrackComparator)) {
            super.tooltip.updatePlaytime(s);
        }
    }
    
    protected DataListRow getDummyRow() {
        return MainDataListRow.dummyRow;
    }
    
    protected DataListRow getGoUpRow() {
        return MainDataListRow.goUpRow;
    }
    
    protected DataListRow createRow(final int n, final int n2, final long n3, final int n4, final String s, final String s2, final String s3) throws DataListRow.InvalidDataException {
        return new MainDataListRow(n, n2, n3, n4, s, s2, s3);
    }
    
    public FastScrollingHandler getFastScrollingHandler() {
        return this.fsHandler;
    }
}
