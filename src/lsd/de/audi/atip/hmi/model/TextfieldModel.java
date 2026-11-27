// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.atip.hmi.model;

import de.audi.atip.hmi.modelaccess.TextfieldModelApp;
import de.audi.atip.hmi.modelaccess.TextfieldModelGUI;

public class TextfieldModel extends ButtonModel implements TextfieldModelGUI, TextfieldModelApp
{
    public static final int TEXT1_CHANGED = 1;
    public static final int TEXT2_CHANGED = 2;
    public static final int BOTH_TEXTS_CHANGED = 3;
    public static final int BITMAP_CHANGED = 4;
    private String mText1;
    private String mText2;
    private int iconRessourceID;
    
    public TextfieldModel(final int n) {
        super(n);
        this.mText1 = "";
        this.mText2 = "";
        this.iconRessourceID = -1;
    }
    
    public TextfieldModel(final int n, final int n2) {
        super(n, n2);
        this.mText1 = "";
        this.mText2 = "";
        this.iconRessourceID = -1;
    }
    
    public String dumpContent() {
        final StringBuffer sb = new StringBuffer(100);
        sb.append(super.dumpContent());
        synchronized (super.mutex) {
            sb.append("\nmText1: ");
            sb.append(this.mText1);
            sb.append("\nmText2: ");
            sb.append(this.mText2);
            sb.append("\niconRessourceID: ");
            sb.append(this.iconRessourceID);
        }
        return sb.toString();
    }
    
    public void copy(final AbstractModel abstractModel) {
        try {
            synchronized (super.mutex) {
                final TextfieldModel textfieldModel = (TextfieldModel)abstractModel;
                this.mText1 = textfieldModel.mText1;
                this.mText2 = textfieldModel.mText2;
                this.iconRessourceID = textfieldModel.iconRessourceID;
                this.setChangeState(textfieldModel.getChangeState());
            }
        }
        catch (final Exception ex) {
            AbstractModel.LC.log(10000, 1966144, abstractModel, super.id, ex);
        }
    }
    
    public int getModelType() {
        return 8;
    }
    
    public String getText1() {
        return this.mText1;
    }
    
    public String getText2() {
        return this.mText2;
    }
    
    public void setText1(final String mText1) {
        synchronized (super.mutex) {
            this.mText1 = mText1;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1, 1);
    }
    
    public void setText2(final String mText2) {
        synchronized (super.mutex) {
            this.mText2 = mText2;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1, 2);
    }
    
    public void setTexts(final String mText1, final String mText2) {
        synchronized (super.mutex) {
            this.mText1 = mText1;
            this.mText2 = mText2;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1, 3);
    }
    
    public void setBitmapRessourceID(final int iconRessourceID) {
        synchronized (super.mutex) {
            this.iconRessourceID = iconRessourceID;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1, 4);
    }
    
    public int getBitmapRessourceID() {
        return this.iconRessourceID;
    }
}
