// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import java.util.Comparator;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.hmi.modelaccess.ListModelGUI;

public class BufferedListModel extends BufferedAbstractModel implements ListModelGUI, ListModelApp
{
    private final ListModel mainModel;
    private ListModel activeModel;
    private int statusFlags;
    
    public BufferedListModel(final int n) {
        super(new ListModel(n), new ListModel(n));
        this.statusFlags = 0;
        this.mainModel = (ListModel)super.getMainModel();
        this.activeModel = this.mainModel;
    }
    
    public BufferedListModel(final int n, final int n2) {
        super(new ListModel(n, n2), new ListModel(n, n2));
        this.statusFlags = 0;
        this.mainModel = (ListModel)super.getMainModel();
        this.activeModel = this.mainModel;
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer(super.toString());
        sb.append("\n\nHMI/Main-");
        sb.append(super.mainAbstractModel);
        sb.append("\n\nTMP-");
        sb.append(super.tmpAbstractModel);
        return sb.toString();
    }
    
    public void abortTransaction() {
        super.abortTransaction();
        this.activeModel = this.mainModel;
    }
    
    public void beginTransaction() throws IllegalStateException {
        super.beginTransaction();
        this.activeModel = (ListModel)super.tmpAbstractModel;
    }
    
    public void endTransaction() {
        super.endTransaction();
        this.activeModel = this.mainModel;
        ((ListModel)super.tmpAbstractModel).clear();
        this.mainModel.fireModelUpdateEvent(16, this.getStatusFlags());
        this.clearStatusFlags();
    }
    
    public void setCell(final int n, final int n2, final ListCell listCell) {
        this.activeModel.setCell(n, n2, listCell);
        this.setStatusFlag(1);
    }
    
    public ListCell getCell(final int n, final int n2) {
        return this.mainModel.getCell(n, n2);
    }
    
    public Class getColumnType(final int n) {
        return this.mainModel.getColumnType(n);
    }
    
    public int getLength() {
        return this.mainModel.getLength();
    }
    
    public void setListListener(final ListListener listListener) {
        this.activeModel.setListListener(listListener);
    }
    
    public void setMaxColumns(final int maxColumns) {
        this.activeModel.setMaxColumns(maxColumns);
        this.setStatusFlag(8);
    }
    
    public int getMaxColumns() {
        return this.mainModel.getMaxColumns();
    }
    
    public void setMaxRows(final int maxRows) {
        this.activeModel.setMaxRows(maxRows);
        this.setStatusFlag(4);
    }
    
    public int getMaxRows() {
        return this.mainModel.getMaxRows();
    }
    
    public void setRow(final int n, final ListCell listCell) {
        this.activeModel.setRow(n, listCell);
        this.setStatusFlag(1);
    }
    
    public void setRow(final int n, final ListCell[] array) {
        this.activeModel.setRow(n, array);
        this.setStatusFlag(1);
    }
    
    public boolean getRow(final int n, final ListCell[] array) {
        return this.mainModel.getRow(n, array);
    }
    
    public void setSelected(final int selected) {
        this.activeModel.setSelected(selected);
        this.setStatusFlag(2);
    }
    
    public int getSelected() {
        return this.mainModel.getSelected();
    }
    
    public void addRow(final ListCell listCell) {
        this.activeModel.addRow(listCell);
        this.setStatusFlag(1);
    }
    
    public void addRow(final ListCell[] array) {
        this.activeModel.addRow(array);
        this.setStatusFlag(1);
    }
    
    public void clear() {
        this.activeModel.clear();
        this.setStatusFlag(1);
    }
    
    public void insertRow(final int n, final ListCell listCell) {
        this.activeModel.insertRow(n, listCell);
        this.setStatusFlag(1);
    }
    
    public void insertRow(final int n, final ListCell[] array) {
        this.activeModel.insertRow(n, array);
        this.setStatusFlag(1);
    }
    
    public void insertRow(final ListCell[] array, final Comparator comparator) {
        this.activeModel.insertRow(array, comparator);
        this.setStatusFlag(1);
    }
    
    public void itemFocused(final int n, final int n2) {
        this.mainModel.itemFocused(n, n2);
    }
    
    public void itemSelected(final int n, final int n2) {
        this.mainModel.itemSelected(n, n2);
    }
    
    public void itemReleased(final int n, final int n2) {
        this.mainModel.itemReleased(n, n2);
    }
    
    public void removeRow(final int n) {
        this.activeModel.removeRow(n);
        this.setStatusFlag(1);
    }
    
    public void swapRows(final int n, final int n2) {
        this.activeModel.swapRows(n, n2);
        this.setStatusFlag(1);
    }
    
    private int getStatusFlags() {
        return this.statusFlags;
    }
    
    private void clearStatusFlags() {
        this.statusFlags = 0;
    }
    
    private void setStatusFlag(final int n) {
        this.statusFlags |= n;
    }
}
