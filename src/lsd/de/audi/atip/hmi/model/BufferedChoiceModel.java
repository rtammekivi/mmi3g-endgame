/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.BufferedAbstractModel;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.hmi.modelaccess.ChoiceModelGUI;

public class BufferedChoiceModel
extends BufferedAbstractModel
implements ChoiceModelGUI,
ChoiceModelApp {
    private ChoiceModel choiceModel = (ChoiceModel)super.getMainModel();

    public BufferedChoiceModel(int n) {
        super(new ChoiceModel(n), new ChoiceModel(n));
    }

    public BufferedChoiceModel(int n, int n2) {
        super(new ChoiceModel(n, n2), new ChoiceModel(n, n2));
    }

    public void setChoiceListener(ChoiceListener choiceListener) {
        this.choiceModel.setChoiceListener(choiceListener);
    }

    public void setButtonListener(ButtonListener buttonListener) {
        throw new IllegalArgumentException("Not allowd to register ButtonListener to BufferedChoiceModel!");
    }

    public void setPressed(boolean bl) {
        throw new UnsupportedOperationException();
    }

    public boolean getPressed() {
        throw new UnsupportedOperationException();
    }

    public void forceUpdate(boolean bl) {
        this.getCurrent().forceUpdate(bl);
    }

    public void setValue(int n) {
        this.getCurrent().setValue(n);
    }

    public int getValue() {
        return this.choiceModel.getValue();
    }

    public void endTransaction() {
        super.endTransaction();
        this.choiceModel.fireModelUpdateEvent(1);
    }

    public void itemSelected(int n, int n2) {
        this.getCurrent().itemSelected(n, 0);
    }

    public void keyPressed() {
        this.choiceModel.keyPressed();
    }

    public void keyReleased() {
        this.choiceModel.keyReleased();
    }

    public void keyTyped() {
        this.choiceModel.keyTyped();
    }

    private ChoiceModel getCurrent() {
        return (ChoiceModel)super.getActiveModel();
    }

    public void joyN() {
    }

    public void joyNW() {
    }

    public void joyW() {
    }

    public void joySW() {
    }

    public void joyS() {
    }

    public void joySE() {
    }

    public void joyE() {
    }

    public void joyNE() {
    }

    public void joyIdle() {
    }
}

