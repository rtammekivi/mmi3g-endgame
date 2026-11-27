// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.hmi.view;

public class ListLineDescription extends LineDescription
{
    public static final int ALIGN_TYPE = 0;
    public static final int ALIGN_LEFT_BOUNDARY = 1;
    public static final int ALIGN_RIGHT_BOUNDARY = 2;
    public static final int ALIGN_CENTER_POS = 3;
    protected int[][] alignment;
    protected int[] bitmapIndicesLLD;
    protected int[] columnMapping;
    protected int[] labelIndices;
    
    public ListLineDescription() {
        this.alignment = null;
        this.bitmapIndicesLLD = null;
        this.columnMapping = null;
        this.labelIndices = null;
    }
    
    public void setAlignment(final int[][] alignment) {
        this.alignment = alignment;
    }
    
    public int[] getAlignment(final int n) {
        return this.alignment[n];
    }
    
    public void setBitmapIndex(final int[] bitmapIndicesLLD) {
        this.bitmapIndicesLLD = bitmapIndicesLLD;
    }
    
    public int getBitmapIndex(final int n) {
        return this.bitmapIndicesLLD[n];
    }
    
    public int[] getBitmapIndicesLLD() {
        return this.bitmapIndicesLLD;
    }
    
    public void setColumnMapping(final int[] columnMapping) {
        this.columnMapping = columnMapping;
    }
    
    public int getColumnMapping(final int n) {
        return this.columnMapping[n];
    }
    
    public void setLabelIndex(final int[] labelIndices) {
        this.labelIndices = labelIndices;
    }
    
    public int getLabelIndex(final int n) {
        return this.labelIndices[n];
    }
    
    public int[] getLabelIndicesLLD() {
        return this.labelIndices;
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer();
        sb.append("\nCellTypes: ");
        if (super.cellTypes != null) {
            for (int i = 0; i < super.cellTypes.length; ++i) {
                sb.append(" ");
                sb.append(super.cellTypes[i]);
            }
        }
        else {
            sb.append(" null");
        }
        sb.append("\nCellAttributes: ");
        if (super.cellAttributes != null) {
            for (int j = 0; j < super.cellAttributes.length; ++j) {
                if (super.cellAttributes[j] != null) {
                    sb.append("\n");
                    sb.append(super.cellAttributes[j][0]);
                    sb.append(" ");
                    sb.append(super.cellAttributes[j][1]);
                    sb.append(" ");
                    sb.append(super.cellAttributes[j][2]);
                    sb.append(" ");
                    sb.append(super.cellAttributes[j][3]);
                }
            }
        }
        else {
            sb.append(" null");
        }
        sb.append("\nCellSpaces: ");
        if (super.cellSpaces != null) {
            for (int k = 0; k < super.cellSpaces.length; ++k) {
                sb.append(" ");
                sb.append(super.cellSpaces[k]);
            }
        }
        else {
            sb.append(" null");
        }
        sb.append("\nBitmapIndices: ");
        if (this.bitmapIndicesLLD != null) {
            for (int l = 0; l < this.bitmapIndicesLLD.length; ++l) {
                sb.append(" ");
                sb.append(this.bitmapIndicesLLD[l]);
            }
        }
        else {
            sb.append(" null");
        }
        sb.append("\nLabelIndices: ");
        if (this.labelIndices != null) {
            for (int n = 0; n < this.labelIndices.length; ++n) {
                sb.append(" ");
                sb.append(this.labelIndices[n]);
            }
        }
        else {
            sb.append(" null");
        }
        sb.append("\nColumnMapping: ");
        if (this.columnMapping != null) {
            for (int n2 = 0; n2 < this.columnMapping.length; ++n2) {
                sb.append(" ");
                sb.append(this.columnMapping[n2]);
            }
        }
        else {
            sb.append(" null");
        }
        sb.append("\n");
        return sb.toString();
    }
}
