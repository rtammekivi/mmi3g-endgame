/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.BufferedAbstractModel;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.SpellerModel;
import de.audi.atip.hmi.modelaccess.SpellerModelApp;
import de.audi.atip.hmi.modelaccess.SpellerModelGUI;

public class BufferedSpellerModel
extends BufferedAbstractModel
implements SpellerModelGUI,
SpellerModelApp {
    private SpellerModel spellerModel = (SpellerModel)super.getMainModel();

    public BufferedSpellerModel(int n) {
        super(new SpellerModel(n), new SpellerModel(n));
    }

    public BufferedSpellerModel(int n, int n2) {
        super(new SpellerModel(n, n2), new SpellerModel(n, n2));
    }

    protected BufferedSpellerModel(SpellerModel spellerModel, SpellerModel spellerModel2) {
        super(spellerModel, spellerModel2);
    }

    public void setMaxLength(int n) {
        this.getCurrent().setMaxLength(n);
    }

    public int getMaxLength() {
        return this.spellerModel.getMaxLength();
    }

    public void setMinLength(int n) {
        this.getCurrent().setMinLength(n);
    }

    public int getMinLength() {
        return this.spellerModel.getMinLength();
    }

    public void setSpellerListener(SpellerListener spellerListener) {
        this.spellerModel.setSpellerListener(spellerListener);
    }

    public void setText(String string) {
        this.getCurrent().setText(string);
    }

    public String getText() {
        return this.spellerModel.getText();
    }

    public void setControlButtonStates(int n, int n2) {
        this.getCurrent().setControlButtonStates(n, n2);
    }

    public int getExitButtonState() {
        return this.spellerModel.getExitButtonState();
    }

    public int getDeleteButtonState() {
        return this.spellerModel.getDeleteButtonState();
    }

    public void clear() {
        this.getCurrent().clear();
    }

    public void endTransaction() throws IllegalStateException {
        super.endTransaction();
        this.spellerModel.fireModelUpdateEvent(1);
    }

    public void keyPressed() {
        this.spellerModel.keyPressed();
    }

    public void keyReleased() {
        this.spellerModel.keyReleased();
    }

    public void keyTyped() {
        this.spellerModel.keyTyped();
    }

    public void textChanged(String string, char c) {
        this.getCurrent().setText(string);
    }

    public void setCommandAvailable(int n, boolean bl) {
        this.getCurrent().setCommandAvailable(n, bl);
    }

    public boolean getCommandAvailable(int n) {
        return this.spellerModel.getCommandAvailable(n);
    }

    public void setExitButtonText(int n) {
        this.getCurrent().setExitButtonText(n);
    }

    public int getExitButtonText() {
        return this.spellerModel.getExitButtonText();
    }

    public void commandPressed(int n) {
        this.spellerModel.commandPressed(n);
    }

    protected SpellerModel getCurrent() {
        return (SpellerModel)super.getActiveModel();
    }
}

