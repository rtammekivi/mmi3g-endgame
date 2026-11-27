// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

public abstract class AbstractComboBoxCellWidget extends AbstractCellWidget
{
    protected int[] content;
    protected int[] mapping;
    protected boolean contentChanged;
    protected boolean open;
    protected boolean scrollMarkerDown;
    protected boolean scrollMarkerUp;
    protected int focusedIndex;
    protected int selectedIndex;
    protected int openBoxY;
    protected int openBoxHeight;
    protected boolean openBoxCoordinatesSet;
    protected int visibleRowsPerPage;
    protected int linesToClear;
    
    public AbstractComboBoxCellWidget() {
        super(6);
        this.content = null;
        this.mapping = null;
        this.contentChanged = true;
        this.open = false;
        this.scrollMarkerDown = false;
        this.scrollMarkerUp = false;
        this.focusedIndex = 0;
        this.selectedIndex = 0;
        this.openBoxY = 0;
        this.openBoxCoordinatesSet = false;
        this.visibleRowsPerPage = 0;
    }
    
    public void setContent(final int[] content) {
        this.content = content;
        this.contentChanged = true;
    }
    
    public void setFocused(final int focusedIndex) {
        this.focusedIndex = focusedIndex;
    }
    
    public void setSelectedIndex(final int selectedIndex) {
        this.selectedIndex = selectedIndex;
    }
    
    public boolean isAnimating() {
        return false;
    }
    
    public boolean isOpening() {
        return false;
    }
    
    public void setOpen(final boolean open) {
        this.open = open;
    }
    
    public boolean getState() {
        return this.open;
    }
    
    public void setScrollMarkers() {
        if (this.focusedIndex >= this.visibleRowsPerPage) {
            this.scrollMarkerUp = true;
        }
        else {
            this.scrollMarkerUp = false;
        }
        if (this.content.length > (this.focusedIndex / this.visibleRowsPerPage + 1) * this.visibleRowsPerPage) {
            this.scrollMarkerDown = true;
        }
        else {
            this.scrollMarkerDown = false;
        }
    }
    
    protected abstract void initOpenBoxCoordinates();
    
    public void cleanUp(final boolean b) {
        this.content = null;
        this.mapping = null;
        super.cleanUp(b);
    }
}
