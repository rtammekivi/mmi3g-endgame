/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.model;

import de.audi.atip.hmi.model.AbstractModel;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.modelaccess.IPSpellerModelApp;
import de.audi.atip.hmi.modelaccess.MatchspellerModelGUI;

public class IPSpellerModel
extends AbstractModel
implements IPSpellerModelApp,
MatchspellerModelGUI {
    public static final int MATCH_COUNT_UNDEFINED = -1;
    private static final char DONT_CARE = '\u0000';
    private static final char BACKSPACE = '\b';
    private static final String DOT = ".";
    private static final String VALID_CHARS_FIRST_NUMBER = "012";
    private static final String VALID_CHARS_FOLLOWING_NUMBER = "0123456789";
    private static final String VALID_CHARS_SECOND_NUMBER_2 = "012345";
    private String mText = "";
    private String mValidChars = "012";
    private boolean mZIPFlag = false;
    private int mMinLength = 15;
    private int mMaxLength = 15;
    private SpellerListener mSpellerListener = AbstractModel.DUMMY_LISTENER;
    private boolean fullMatch;
    private boolean uniqueMatch;
    private int hits;
    private String possibleCompletion = "";
    private int deleteButtonState = -1;
    private int exitButtonState = -1;
    private int matchCountVisibility = -1;
    private boolean[] commandEnabled = null;
    private int language = -1;

    public IPSpellerModel(int n) {
        super(n, 0);
    }

    public IPSpellerModel(int n, int n2) {
        super(n, n2);
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    public String dumpContent() {
        StringBuffer stringBuffer = new StringBuffer();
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
            stringBuffer.append("\ndeleteButtonState: ");
            stringBuffer.append(this.deleteButtonState);
            stringBuffer.append("\nexitButtonState: ");
            stringBuffer.append(this.exitButtonState);
            stringBuffer.append("\nmatchCountVisibility: ");
            stringBuffer.append(this.matchCountVisibility);
            stringBuffer.append("\nlanguage: ");
            stringBuffer.append(this.language);
            if (this.commandEnabled == null) {
                stringBuffer.append("\ncommandEnabled: null");
            } else {
                stringBuffer.append("\ncommandEnabled.length: ");
                stringBuffer.append(this.commandEnabled.length);
                for (int i = 0; i < this.commandEnabled.length; ++i) {
                    stringBuffer.append("\ncommandEnabled[");
                    stringBuffer.append(i);
                    stringBuffer.append("]: ");
                    stringBuffer.append(this.commandEnabled[i]);
                }
            }
        }
        return stringBuffer.toString();
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    protected void copy(AbstractModel abstractModel) {
        try {
            synchronized (this.mutex) {
                IPSpellerModel iPSpellerModel = (IPSpellerModel)abstractModel;
                this.mText = iPSpellerModel.mText;
                this.mMaxLength = iPSpellerModel.mMaxLength;
                this.mValidChars = iPSpellerModel.mValidChars;
                this.deleteButtonState = iPSpellerModel.deleteButtonState;
                this.mZIPFlag = iPSpellerModel.mZIPFlag;
                this.fullMatch = iPSpellerModel.fullMatch;
                this.uniqueMatch = iPSpellerModel.uniqueMatch;
                this.possibleCompletion = iPSpellerModel.possibleCompletion;
                this.hits = iPSpellerModel.hits;
                this.setChangeState(iPSpellerModel.getChangeState());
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

    public String getValidChars() {
        return this.mValidChars;
    }

    public void setMaxLength(int n) {
        this.mMaxLength = n;
    }

    public void setMinLength(int n) {
        this.mMinLength = n;
    }

    public void setSpellerListener(SpellerListener spellerListener) {
        if (spellerListener != null) {
            this.mSpellerListener = spellerListener;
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

    private void setValidChars(String string) {
        this.setValidChars(string, -1, -1);
    }

    private void setValidChars(String string, int n, int n2) {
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

    public void textChanged(String string, char c) {
        this.setStatus(0);
        String string2 = this.determineCurrentInputText(string, c);
        String string3 = this.determineValidChars(string2);
        this.setText(string2);
        this.setValidChars(string3);
        this.setStatus(1);
    }

    private String determineCurrentInputText(String string, char c) {
        switch (c) {
            case '\b': {
                string = this.charRemoved(string);
                break;
            }
            case '\u0000': {
                break;
            }
            case '0': 
            case '1': 
            case '2': 
            case '3': 
            case '4': 
            case '5': 
            case '6': 
            case '7': 
            case '8': 
            case '9': {
                string = this.addChar(string, c);
                break;
            }
            default: {
                AbstractModel.LC.log(10000, 1966157, c);
            }
        }
        return string;
    }

    private String charRemoved(String string) {
        int n = string.length();
        if (n > 0 && n - string.lastIndexOf(DOT) >= 4) {
            string = string.substring(0, n - 1);
        }
        return string;
    }

    private String addChar(String string, char c) {
        int n = string.length();
        if (n == 3) {
            string = string + DOT;
        } else if (n < 15 && n % 4 == 3) {
            string = string + DOT;
        }
        return string;
    }

    private String determineValidChars(String string) {
        String string2 = null;
        int n = string.length();
        int n2 = n % 4;
        block0 : switch (n2) {
            case 0: 
            case 3: {
                string2 = VALID_CHARS_FIRST_NUMBER;
                break;
            }
            case 1: {
                switch (string.charAt(n - 1)) {
                    case '0': 
                    case '1': {
                        string2 = VALID_CHARS_FOLLOWING_NUMBER;
                        break block0;
                    }
                    case '2': {
                        string2 = VALID_CHARS_SECOND_NUMBER_2;
                        break block0;
                    }
                }
                AbstractModel.LC.log(10000, 1966158, string.charAt(n - 1));
                string2 = "";
                break;
            }
            case 2: {
                switch (string.charAt(n - 2)) {
                    case '0': 
                    case '1': {
                        string2 = VALID_CHARS_FOLLOWING_NUMBER;
                        break block0;
                    }
                    case '2': {
                        if (string.charAt(n - 1) >= '5') {
                            string2 = VALID_CHARS_SECOND_NUMBER_2;
                            break block0;
                        }
                        string2 = VALID_CHARS_FOLLOWING_NUMBER;
                        break block0;
                    }
                }
                AbstractModel.LC.log(10000, 1966158, string.charAt(n - 1));
                string2 = "";
                break;
            }
            default: {
                AbstractModel.LC.log(10000, 1966159, (long)n2);
                string2 = "";
            }
        }
        if (n == 2 || n == 14) {
            if (string.charAt(n - 2) == '2' && string.charAt(n - 1) == '5') {
                string2 = "01234";
            } else if (string.charAt(n - 2) == '0' && string.charAt(n - 1) == '0') {
                string2 = "123456789";
            }
        } else if (n >= 15) {
            string2 = "";
        }
        return string2;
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

    public void setControlButtonStates(int n, int n2) {
    }

    public void setExitButtonText(int n) {
    }

    public String getCountryAbbreviation() {
        return null;
    }
}

