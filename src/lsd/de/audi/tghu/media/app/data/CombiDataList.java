// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.data;

import de.audi.atip.hmi.modelaccess.TooltipModelApp;
import de.audi.atip.hmi.model.DynamicListModelListener;
import de.audi.tghu.media.app.MediaContent;
import de.audi.tghu.media.app.content.FastScrollingHandler;

public class CombiDataList extends AbstractDataList
{
    protected final FastScrollingHandler fsHandler;
    
    public CombiDataList(final DataContent dataContent) {
        super(1, "combi", 2, dataContent, dataContent.getModelBank().combiDataDynamicList);
        this.fsHandler = new FastScrollingHandler(1, new FastScrollingListener(), dataContent, dataContent.logger, 20125, 20126, super.modelBank.combiDataFastScrolling, super.modelBank.combiDataFastScrollingLabel, super.modelBank.combiDataFastScrollingTriggerButton, super.modelBank.combiDataFastScrollingReturnButton);
        super.modelBank.combiDataDynamicList.setListListener(super.modelListener);
        super.modelBank.combiDataDynamicList.setMaxColumns(7);
        super.modelBank.combiDataDynamicList.setThreshold(-1, -1);
        super.modelBank.combiDataDynamicList.jumpToStartOfListSupported(true);
        super.modelBank.combiDataDynamicList.jumpToEndOfListSupported(true);
    }
    
    protected int getVisibleLines() {
        return 4;
    }
    
    public TooltipModelApp getTooltipModel() {
        return null;
    }
    
    public void updatePlaytime(final String s) {
    }
    
    protected DataListRow getDummyRow() {
        return CombiDataListRow.dummyRow;
    }
    
    protected DataListRow getGoUpRow() {
        return CombiDataListRow.goUpRow;
    }
    
    protected DataListRow createRow(final int n, final int n2, final long n3, final int n4, final String s, final String s2, final String s3) throws DataListRow.InvalidDataException {
        return new CombiDataListRow(n, n2, n3, n4, s, s2);
    }
    
    public FastScrollingHandler getFastScrollingHandler() {
        return this.fsHandler;
    }
}
