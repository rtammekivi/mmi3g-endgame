/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.SpellerListenerAsia;
import de.audi.atip.hmi.model.SpellerModel;
import de.audi.atip.hmi.modelaccess.SpellerModelAsiaApp;
import de.audi.atip.hmi.modelaccess.SpellerModelAsiaGUI;

public class SpellerModelAsia
extends SpellerModel
implements SpellerModelAsiaApp,
SpellerModelAsiaGUI {
    private String phonetic = "";

    public SpellerModelAsia(int n) {
        super(n);
    }

    public SpellerModelAsia(int n, int n2) {
        super(n, n2);
    }

    public int getModelType() {
        return 15;
    }

    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(200);
        stringBuffer.append(super.dumpContent());
        stringBuffer.append("\nphonetic: \"");
        stringBuffer.append(this.phonetic);
        stringBuffer.append('\"');
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                SpellerModelAsia spellerModelAsia = (SpellerModelAsia)abstractModel;
                this.phonetic = spellerModelAsia.phonetic;
                super.copy(abstractModel);
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966125, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    public String getPhonetic() {
        return this.phonetic;
    }

    public void setText(String string, String string2) {
        this.phonetic = string2;
        super.setText(string);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void textChanged(String string, String string2) {
        AbstractModel.LC.log(10000000, 1966126, (Object)string, (Object)string2, (long)this.id);
        synchronized (this.mutex) {
            this.text = string;
            this.phonetic = string2;
            this.stateChanged();
        }
        try {
            ((SpellerListenerAsia)this.spellerListener).textChanged(this.id, string, string2);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void textChanged(String string, String string2, char c) {
        AbstractModel.LC.log(10000000, "(" + this.id + ") SpellerModelAsia.textChanged(%1, %2, %3)", (Object)string, (Object)string2, c);
        synchronized (this.mutex) {
            this.text = string;
            this.phonetic = string2;
            this.stateChanged();
        }
        try {
            ((SpellerListenerAsia)this.spellerListener).textChanged(this.id, string, string2, c);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }
}

