/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.BufferedAbstractModel;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.model.MatchspellerModel;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelGUI;

public class BufferedMatchspellerModel
extends BufferedAbstractModel
implements MatchspellerModelApp,
MatchspellerModelGUI {
    private MatchspellerModel matchspellerModel = (MatchspellerModel)super.getMainModel();

    public BufferedMatchspellerModel(int n) {
        super(new MatchspellerModel(n), new MatchspellerModel(n));
    }

    public BufferedMatchspellerModel(int n, int n2) {
        super(new MatchspellerModel(n, n2), new MatchspellerModel(n, n2));
    }

    public void setMaxLength(int n) {
        this.getCurrent().setMaxLength(n);
    }

    public int getMaxLength() {
        return this.matchspellerModel.getMaxLength();
    }

    public void setMinLength(int n) {
        this.getCurrent().setMinLength(n);
    }

    public int getMinLength() {
        return this.matchspellerModel.getMinLength();
    }

    public void setSpellerListener(MatchSpellerListener matchSpellerListener) {
        this.matchspellerModel.setSpellerListener(matchSpellerListener);
    }

    public void setText(String string) {
        this.getCurrent().setText(string);
    }

    public String getText() {
        return this.matchspellerModel.getText();
    }

    public void setValidChars(String string) {
        this.getCurrent().setValidChars(string);
    }

    public void setValidChars(String string, int n) {
        this.getCurrent().setValidChars(string, n);
    }

    public void setValidChars(String string, int n, int n2) {
        this.getCurrent().setValidChars(string, n, n2);
    }

    public int getDeleteButtonState() {
        return this.matchspellerModel.getDeleteButtonState();
    }

    public int getExitButtonState() {
        return this.matchspellerModel.getExitButtonState();
    }

    public int getMatchCountVisibility() {
        return this.matchspellerModel.getMatchCountVisibility();
    }

    public String getValidChars() {
        return this.matchspellerModel.getValidChars();
    }

    public void setZIPFlag(boolean bl) {
        this.getCurrent().setZIPFlag(bl);
    }

    public boolean getZIPFlag() {
        return this.matchspellerModel.getZIPFlag();
    }

    public void clear() {
        this.getCurrent().clear();
    }

    public void keyPressed() {
        this.matchspellerModel.keyPressed();
    }

    public void keyReleased() {
        this.matchspellerModel.keyReleased();
    }

    public void keyTyped() {
        this.matchspellerModel.keyTyped();
    }

    public void textChanged(String string, char c) {
        this.getCurrent().textChanged(string, c);
    }

    private MatchspellerModel getCurrent() {
        return (MatchspellerModel)super.getActiveModel();
    }

    public void setMatchCount(int n) {
        this.getCurrent().setMatchCount(n);
    }

    public void setMatchCount(int n, int n2) {
        this.getCurrent().setMatchCount(n, n2);
    }

    public int getMatchCount() {
        return this.matchspellerModel.getMatchCount();
    }

    public void setUniqueMatch(boolean bl) {
        this.getCurrent().setUniqueMatch(bl);
    }

    public boolean isUniqueMatch() {
        return this.matchspellerModel.isUniqueMatch();
    }

    public boolean isFullMatch() {
        return this.matchspellerModel.isFullMatch();
    }

    public void setFullMatch(boolean bl) {
        this.getCurrent().setFullMatch(bl);
    }

    public void setCompletionText(String string) {
        this.getCurrent().setCompletionText(string);
    }

    public String getCompletionText() {
        return this.matchspellerModel.getCompletionText();
    }

    public void setCommandAvailable(int n, boolean bl) {
        this.getCurrent().setCommandAvailable(n, bl);
    }

    public boolean getCommandAvailable(int n) {
        return this.matchspellerModel.getCommandAvailable(n);
    }

    public void commandPressed(int n) {
        this.matchspellerModel.commandPressed(n);
    }

    public void setLanguage(int n) {
        this.getCurrent().setLanguage(n);
    }

    public int getLanguage() {
        return this.matchspellerModel.getLanguage();
    }

    public String getCountryAbbreviation() {
        return this.matchspellerModel.getCountryAbbreviation();
    }

    public void setCountryAbbreviation(String string) {
        this.getCurrent().setCountryAbbreviation(string);
    }
}

