/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelGUI;

public class SpellerModel
extends AbstractModel
implements SpellerModelApp,
SpellerModelGUI {
    static final int COMMAND_CHAR_LENGTH = 8;
    protected String text = "";
    private int maxLength = 10;
    private int minLength = 1;
    protected SpellerListener spellerListener = AbstractModel.DUMMY_LISTENER;
    private boolean[] commandEnabled;
    private int deleteButtonState = -1;
    private int exitButtonState = -1;
    private int exitButtonText = -1;

    public SpellerModel(int n) {
        super(n, 0);
    }

    public SpellerModel(int n, int n2) {
        super(n, n2);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(200);
        stringBuffer.append(super.dumpContent());
        synchronized (this.mutex) {
            stringBuffer.append("\ntext: ");
            stringBuffer.append(this.text);
            stringBuffer.append("\nmaxLength: ");
            stringBuffer.append(this.maxLength);
            stringBuffer.append("\nminLength: ");
            stringBuffer.append(this.minLength);
            if (this.commandEnabled == null) {
                stringBuffer.append("\ncommandEnabled: null");
            } else {
                for (int i = 0; i < this.commandEnabled.length; ++i) {
                    stringBuffer.append("\ncommandEnabled[");
                    stringBuffer.append(i);
                    stringBuffer.append("]: ");
                    stringBuffer.append(this.commandEnabled[i]);
                }
            }
            stringBuffer.append("\ndeleteButtonState: ");
            stringBuffer.append(this.getDeleteButtonState());
            stringBuffer.append("\nexitButtonState: ");
            stringBuffer.append(this.getExitButtonState());
        }
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                SpellerModel spellerModel = (SpellerModel)abstractModel;
                this.text = spellerModel.text;
                this.minLength = spellerModel.minLength;
                this.maxLength = spellerModel.maxLength;
                this.deleteButtonState = spellerModel.deleteButtonState;
                this.exitButtonState = spellerModel.exitButtonState;
                this.commandEnabled = (boolean[])(Object)spellerModel.commandEnabled.clone();
                this.setChangeState(spellerModel.getChangeState());
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966117, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    public String toString() {
        return "SpellerModel (id: " + this.id + ")\nmin length: " + this.minLength + "\nmax length: " + this.maxLength + "\ntext: \"" + this.text + "\"\nempty: " + this.isEmpty() + "\nstatus: " + this.getStatus() + "\ndeleteButtonState: " + this.getDeleteButtonState() + "\nexitButtonState: " + this.getExitButtonState();
    }

    public int getModelType() {
        return 6;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isEmpty() {
        synchronized (this.mutex) {
            return this.text == null || this.text.length() == 0;
        }
    }

    public int getMinLength() {
        return this.minLength;
    }

    public int getMaxLength() {
        return this.maxLength;
    }

    public String getText() {
        return this.text;
    }

    public int getDeleteButtonState() {
        return this.deleteButtonState;
    }

    public int getExitButtonState() {
        return this.exitButtonState;
    }

    public void setMaxLength(int n) {
        this.maxLength = n;
    }

    public void setMinLength(int n) {
        this.minLength = n;
    }

    public void setSpellerListener(SpellerListener spellerListener) {
        if (spellerListener != null) {
            this.spellerListener = spellerListener;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setText(String string) {
        synchronized (this.mutex) {
            this.text = string;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1);
    }

    public void clear() {
        this.setText("");
    }

    public void keyPressed() {
        try {
            this.spellerListener.keyPressed(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void keyReleased() {
        try {
            this.spellerListener.keyReleased(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void keyTyped() {
        try {
            this.spellerListener.keyTyped(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void textChanged(String string, char c) {
        synchronized (this.mutex) {
            this.text = string;
            this.stateChanged();
        }
        try {
            this.spellerListener.textChanged(this.id, string);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void setMailBoxState(boolean bl) {
        if (this.commandEnabled == null) {
            this.commandEnabled = new boolean[8];
        }
        this.commandEnabled[0] = bl;
        this.fireModelUpdateEvent(11);
    }

    public void setControlButtonStates(int n, int n2) {
        this.deleteButtonState = n;
        this.exitButtonState = n2;
        this.fireModelUpdateEvent(11);
    }

    public void setExitButtonText(int n) {
        this.exitButtonText = n;
        this.fireModelUpdateEvent(11);
    }

    public int getExitButtonText() {
        return this.exitButtonText;
    }

    public void setCommandAvailable(int n, boolean bl) {
        if (this.commandEnabled == null) {
            this.commandEnabled = new boolean[8];
        }
        this.commandEnabled[n] = bl;
        this.fireModelUpdateEvent(11);
    }

    public boolean getCommandAvailable(int n) {
        if (this.commandEnabled == null) {
            return true;
        }
        return this.commandEnabled[n];
    }

    public void commandPressed(int n) {
        try {
            this.spellerListener.commandPressed(this.id, n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }
}

