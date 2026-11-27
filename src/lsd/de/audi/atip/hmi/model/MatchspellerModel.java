/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.MatchSpellerListener;
import de.audi.atip.hmi.modelaccess.MatchspellerModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelGUI;

public class MatchspellerModel
extends AbstractModel
implements MatchspellerModelApp,
MatchspellerModelGUI {
    public static final int MATCH_COUNT_UNDEFINED = -1;
    private static final String DEFAULT_VALID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789";
    private String mText = "";
    private String mValidChars = "abcdefghijklmnopqrstuvwxyz0123456789";
    private boolean mZIPFlag;
    private int mMinLength;
    private int mMaxLength = 10;
    private MatchSpellerListener mSpellerListener = AbstractModel.DUMMY_LISTENER;
    private boolean fullMatch;
    private boolean uniqueMatch;
    private int hits;
    private String possibleCompletion = "";
    private int deleteButtonState = -1;
    private int exitButtonState = -1;
    private int matchCountVisibility = -1;
    private boolean[] commandEnabled;
    private int language = -1;
    private String countryAbbreviation;

    public MatchspellerModel(int n) {
        super(n, 0);
    }

    public MatchspellerModel(int n, int n2) {
        super(n, n2);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer(1000);
        stringBuffer.append(super.dumpContent());
        synchronized (this.mutex) {
            stringBuffer.append("\nmText: ");
            stringBuffer.append(this.mText);
            stringBuffer.append("\nmValidChars: ");
            stringBuffer.append(this.mValidChars);
            stringBuffer.append("\nmZIPFlag: ");
            stringBuffer.append(this.mZIPFlag);
            stringBuffer.append("\nmMinLength: ");
            stringBuffer.append(this.mMinLength);
            stringBuffer.append("\nmMaxLength: ");
            stringBuffer.append(this.mMaxLength);
            stringBuffer.append("\nfullMatch: ");
            stringBuffer.append(this.fullMatch);
            stringBuffer.append("\nuniqueMatch: ");
            stringBuffer.append(this.uniqueMatch);
            stringBuffer.append("\nhits: ");
            stringBuffer.append(this.hits);
            stringBuffer.append("\npossibleCompletion: ");
            stringBuffer.append(this.possibleCompletion);
            stringBuffer.append("\ndeleteButtonState: ");
            stringBuffer.append(this.deleteButtonState);
            stringBuffer.append("\nexitButtonState: ");
            stringBuffer.append(this.exitButtonState);
            stringBuffer.append("\nmatchCountVisibility: ");
            stringBuffer.append(this.matchCountVisibility);
            stringBuffer.append("\nlanguage: ");
            stringBuffer.append(this.language);
            stringBuffer.append("\nMatchSpellerListener: ");
            stringBuffer.append(this.mSpellerListener);
        }
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                MatchspellerModel matchspellerModel = (MatchspellerModel)abstractModel;
                this.mText = matchspellerModel.mText;
                this.mMaxLength = matchspellerModel.mMaxLength;
                this.mValidChars = matchspellerModel.mValidChars;
                this.deleteButtonState = matchspellerModel.deleteButtonState;
                this.mZIPFlag = matchspellerModel.mZIPFlag;
                this.fullMatch = matchspellerModel.fullMatch;
                this.uniqueMatch = matchspellerModel.uniqueMatch;
                this.possibleCompletion = matchspellerModel.possibleCompletion;
                this.hits = matchspellerModel.hits;
                this.language = matchspellerModel.language;
                this.countryAbbreviation = matchspellerModel.countryAbbreviation;
                this.setChangeState(matchspellerModel.getChangeState());
            }
        }
        catch (Exception exception) {
            AbstractModel.LC.log(10000, 1966143, (Object)abstractModel, (long)this.id, (Throwable)exception);
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public boolean isEmpty() {
        synchronized (this.mutex) {
            return this.mText == null || this.mText.length() == 0;
        }
    }

    public int getModelType() {
        return 7;
    }

    public int getMaxLength() {
        return this.mMaxLength;
    }

    public int getMinLength() {
        return this.mMinLength;
    }

    public String getText() {
        return this.mText;
    }

    public String getCountryAbbreviation() {
        return this.countryAbbreviation;
    }

    public String getValidChars() {
        return this.mValidChars;
    }

    public void setMaxLength(int n) {
        this.mMaxLength = n;
    }

    public void setMinLength(int n) {
        this.mMinLength = n;
    }

    public void setSpellerListener(MatchSpellerListener matchSpellerListener) {
        if (matchSpellerListener != null) {
            this.mSpellerListener = matchSpellerListener;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setText(String string) {
        synchronized (this.mutex) {
            this.mText = string;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(1);
    }

    public void setValidChars(String string) {
        this.setValidChars(string, -1, -1);
    }

    public void setValidChars(String string, int n) {
        this.setValidChars(string, n, -1);
    }

    public void setValidChars(String string, int n, int n2) {
        this.mValidChars = string;
        this.deleteButtonState = n;
        this.exitButtonState = n2;
        this.fireModelUpdateEvent(11);
    }

    public void setZIPFlag(boolean bl) {
        this.mZIPFlag = bl;
    }

    public boolean getZIPFlag() {
        return this.mZIPFlag;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void clear() {
        synchronized (this.mutex) {
            this.mText = "";
            this.mValidChars = DEFAULT_VALID_CHARS;
            this.mZIPFlag = false;
            this.stateChanged();
        }
    }

    public void setMatchCount(int n) {
        this.setMatchCount(n, -1);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setMatchCount(int n, int n2) {
        synchronized (this.mutex) {
            this.hits = n;
            this.matchCountVisibility = n2;
            this.stateChanged();
        }
        this.fireModelUpdateEvent(6);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setUniqueMatch(boolean bl) {
        synchronized (this.mutex) {
            this.uniqueMatch = bl;
            this.stateChanged();
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public void setFullMatch(boolean bl) {
        synchronized (this.mutex) {
            this.fullMatch = bl;
            this.stateChanged();
        }
    }

    public void setCountryAbbreviation(String string) {
        this.countryAbbreviation = string;
    }

    public void setCompletionText(String string) {
        this.possibleCompletion = string;
    }

    public int getDeleteButtonState() {
        return this.deleteButtonState;
    }

    public int getExitButtonState() {
        return this.exitButtonState;
    }

    public int getMatchCountVisibility() {
        return this.matchCountVisibility;
    }

    public void keyPressed() {
        try {
            this.mSpellerListener.keyPressed(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void keyReleased() {
        try {
            this.mSpellerListener.keyReleased(this.id);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void keyTyped() {
        try {
            this.mSpellerListener.keyTyped(this.id);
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
            this.mText = string;
            this.stateChanged();
        }
        try {
            this.mSpellerListener.textChanged(this.id, string, c);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public int getMatchCount() {
        return this.hits;
    }

    public boolean isUniqueMatch() {
        return this.uniqueMatch;
    }

    public boolean isFullMatch() {
        return this.fullMatch;
    }

    public String getCompletionText() {
        return this.possibleCompletion;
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
            this.mSpellerListener.commandPressed(this.id, n);
        }
        catch (Exception exception) {
            this.handleListenerException(exception);
        }
    }

    public void setLanguage(int n) {
        this.language = n;
    }

    public int getLanguage() {
        return this.language;
    }
}

