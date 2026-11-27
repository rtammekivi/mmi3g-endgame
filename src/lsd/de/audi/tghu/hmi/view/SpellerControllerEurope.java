/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view;

import de.audi.atip.hmi.ILegalDisclaimer;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.MatchspellerModelGUI;
import de.audi.atip.hmi.modelaccess.SpellerModelGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ISpellerCharacterSetEurope;
import de.audi.tghu.hmi.view.ISpellerControlSetEurope;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ISpellerControllerEurope;
import de.audi.tghu.hmi.view.ISpellerRendererEurope;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.WidgetStorageObjectSpeller;

public class SpellerControllerEurope
extends AbstractWidget
implements ISpellerControllerEurope,
TimerListener {
    public static final int PART_RENDERER = 0;
    public static final int PART_CHARACTER_SET = 1;
    public static final int PART_CONTROL_SET = 2;
    public static final char DONT_CARE = '\u0000';
    public static final char BACKSPACE = '\b';
    public static final char MAIL_BOX = '\ue000';
    private static final long TIME_LONG_PRESS = 600L;
    private static final long TIME_REPETITION = 350L;
    public static final int EDIT_OFF = -1;
    public static final int EDIT_NOTHING = 0;
    public static final int EDIT_CHARACTER_POS = 1;
    public static final int EDIT_ARROW_ANGLE = 2;
    public static final int EDIT_MODE_COUNT = 3;
    protected Timer longPressTimer = null;
    private Timer repetitionTimer = null;
    private int locked = 0;
    private ISpellerRendererEurope spellerRenderer = null;
    private ISpellerCharacterSetEurope characterSet = null;
    private ISpellerControlSetEurope controlSet = null;
    private int pressedPosition = -1;
    private int spellerType = 0;
    private int textFieldCursorPosition = 0;
    private int textFieldMaxLength = 0;
    private int textFieldMinLength = 0;
    protected String validChars = null;
    private int circlePosition = 8;
    private int oldCirclePosition = this.circlePosition;
    private StringBuffer enteredChars = new StringBuffer();
    private boolean textUpdate = false;
    private boolean userPressedShift = false;
    private boolean charSetShifted = true;
    private int currentCharacterSet = -1;
    private int currentCharacterMainSet = this.currentCharacterSet;
    private int deleteButtonState = -1;
    private int exitButtonState = -1;
    private static final int[] MATCH_SPELLER_MATCH_SETS = new int[]{1, 4, 16};
    private static final int[] PIN_SPELLER_MATCH_SETS = new int[]{32};
    private static final int[] PHONE_SPELLER_MATCH_SETS = new int[]{64, 1};
    public int editMode = -1;
    private int exitButtonType = 0;
    private boolean connected = false;

    public SpellerControllerEurope() {
    }

    public SpellerControllerEurope(int n) {
        this();
        this.spellerType = n;
    }

    public void setSpellerRenderer(ISpellerRendererEurope iSpellerRendererEurope) {
        if (this.spellerRenderer != null) {
            this.remove((AbstractWidget)((Object)this.spellerRenderer));
            this.controlSet = null;
            this.characterSet = null;
        }
        this.spellerRenderer = iSpellerRendererEurope;
        this.add((AbstractWidget)((Object)this.spellerRenderer));
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializeStructure();
        this.initializeEditMode();
        if (this.model != null) {
            int n = abstractScreenFactory.getLanguage();
            if (this.model.getModelType() == 6) {
                SpellerModelGUI spellerModelGUI = (SpellerModelGUI)this.model;
                this.textFieldMinLength = spellerModelGUI.getMinLength();
                this.textFieldMaxLength = spellerModelGUI.getMaxLength();
                this.checkExitButtonState();
                this.checkDeleteButtonState();
                this.checkExitButtonText();
                if (bl || spellerModelGUI.getHints() == 8) {
                    if (spellerModelGUI.isEmpty()) {
                        this.circlePosition = this.getInitialCirclePosition();
                        this.enteredChars.delete(0, this.enteredChars.length());
                        this.setTextFieldCursorPosition(0);
                    } else {
                        if (this.spellerType == 7 || this.spellerType == 8) {
                            this.controlSet.setEnabled(6, true);
                        }
                        this.circlePosition = this.getExitPosition();
                        this.enteredChars.append(spellerModelGUI.getText());
                        this.setTextFieldCursorPosition(this.enteredChars.length());
                    }
                } else {
                    this.restoreState();
                }
            } else if (this.model.getModelType() == 7) {
                MatchspellerModelGUI matchspellerModelGUI = (MatchspellerModelGUI)this.model;
                this.textFieldMinLength = matchspellerModelGUI.getMinLength();
                this.textFieldMaxLength = matchspellerModelGUI.getMaxLength();
                String string = matchspellerModelGUI.getCountryAbbreviation();
                this.characterSet.setCountry(string);
                this.controlSet.setCountry(string);
                this.updateValidChars();
                this.checkExitButtonState();
                this.checkDeleteButtonState();
                this.checkExitButtonText();
                this.updateMatchCount();
                this.textUpdate = true;
                if (!matchspellerModelGUI.isEmpty()) {
                    this.circlePosition = this.getExitPosition();
                    this.enteredChars.append(matchspellerModelGUI.getText());
                    this.setTextFieldCursorPosition(this.enteredChars.length());
                } else {
                    this.circlePosition = this.getInitialCirclePosition();
                }
            }
            this.characterSet.setLanguage(n);
            this.controlSet.setLanguage(n);
            this.setStatus(this.model.getStatus());
            this.initializeSpellerType();
            this.ensureValidCirclePosition(true);
            this.userPressedShift = false;
            this.connected = true;
        }
    }

    private int getExitPosition() {
        int n;
        if (this.controlSet.isEnabled(6)) {
            n = this.controlSet.getPositionOfControl(6);
        }
        else {
            n = this.getInitialCirclePosition();
        }
        return n;
    }

    private void initializeStructure() {
        if (this.characterSet == null) {
            this.characterSet = this.spellerRenderer.getCharacterSet();
            this.characterSet.setController(this);
        }
        if (this.controlSet == null) {
            this.controlSet = this.spellerRenderer.getControlSet();
            this.controlSet.setController(this);
        }
        this.characterSet.initialize(this.terminal);
        this.controlSet.initialize(this.terminal);
        this.enteredChars.delete(0, this.enteredChars.length());
        this.textFieldCursorPosition = 0;
    }

    private void initializeSpellerType() {
        this.charSetShifted = true;
        switch (this.spellerType) {
            case 0: 
            case 5: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 1;
                }
                this.controlSet.setEnabled(2, true);
                this.controlSet.setEnabled(5, true);
                this.characterSet.enableAll();
                this.refreshView();
                break;
            }
            case 3: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 1;
                }
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.controlSet.setEnabled(2, false);
                this.processMatching();
                this.refreshView();
                break;
            }
            case 2: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 64;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, true);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.initializePhoneCharacterSet();
                break;
            }
            case 1: {
                this.spellerRenderer.setCamouflage(1);
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 32;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.characterSet.processMatching("0123456789", PIN_SPELLER_MATCH_SETS);
                this.refreshView();
                break;
            }
            case 7: {
                this.exitButtonType = 4;
            }
            case 8: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 32;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(6, true);
                this.controlSet.setEnabled(5, true);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.characterSet.processMatching("0123456789+*#ABCDEFGHIJKLMNOPQRSTUVWXYZ", PHONE_SPELLER_MATCH_SETS);
                if (this.enteredChars.length() == 0) {
                    this.circlePosition = this.getExitPosition();
                }
                this.refreshView();
                break;
            }
            case 9: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 32;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.characterSet.processMatching("0123456789", PIN_SPELLER_MATCH_SETS);
                this.refreshView();
                break;
            }
            case 6: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 32;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.refreshView();
                break;
            }
            case 4: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 64;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.controlSet.setEnabled(7, false);
                this.controlSet.setEnabled(5, true);
                this.characterSet.processMatching("0123456789*#ABCD", PHONE_SPELLER_MATCH_SETS);
                this.refreshView();
                break;
            }
            default: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 1;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#initialize: Unknown speller type: Type %1", (long)this.spellerType);
            }
        }
    }

    private void initializePhoneCharacterSet() {
        String string = "0123456789*#ABCDEFGHIJKLMNOPQRSTUVWXYZ";
        if (((SpellerModelGUI)this.model).getCommandAvailable(0)) {
            string = string + '\ue000';
        }
        if (((SpellerModelGUI)this.model).getCommandAvailable(1)) {
            string = string + '+';
        }
        this.characterSet.processMatching(string, PHONE_SPELLER_MATCH_SETS);
        this.refreshView();
    }

    public void disconnecting() {
        this.connected = false;
        this.pressedPosition = -1;
        this.characterSet.storeCharSet();
        this.editMode = -1;
        super.disconnecting();
        this.storeState();
        this.currentCharacterSet = this.currentCharacterMainSet = -1;
    }

    private void storeState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObjectSpeller widgetStorageObjectSpeller = (WidgetStorageObjectSpeller)widgetPersistenceManager.getStorageObject();
        if (widgetStorageObjectSpeller == null) {
            widgetStorageObjectSpeller = new WidgetStorageObjectSpeller(this.enteredChars.toString(), this.circlePosition, this.currentCharacterSet, this.currentCharacterMainSet, this.currentCharacterSet, this.textFieldCursorPosition);
        } else {
            widgetStorageObjectSpeller.setValues(this.enteredChars.toString(), this.circlePosition, this.currentCharacterSet, this.currentCharacterMainSet, this.currentCharacterSet, this.textFieldCursorPosition);
        }
        this.terminal.getWidgetPersistenceManager().store(widgetStorageObjectSpeller);
    }

    private void restoreState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObjectSpeller widgetStorageObjectSpeller = (WidgetStorageObjectSpeller)widgetPersistenceManager.read();
        if (widgetStorageObjectSpeller != null) {
            String string = widgetStorageObjectSpeller.getString();
            if (string != null) {
                this.enteredChars.append(string);
                int n = widgetStorageObjectSpeller.getTextfieldCursorPosition();
                if (n <= this.enteredChars.length()) {
                    this.setTextFieldCursorPosition(n);
                } else {
                    this.setTextFieldCursorPosition(this.enteredChars.length());
                }
            }
            this.circlePosition = widgetStorageObjectSpeller.getPosition();
            this.currentCharacterMainSet = this.currentCharacterSet = widgetStorageObjectSpeller.getCharacterSet();
            this.characterSet.setCharSet(this.currentCharacterSet);
            this.controlSet.setCharSet(widgetStorageObjectSpeller.getControlSet());
        } else {
            ISpellerController.spellerLogCh.log(1000000, "SpellerControllerEurope#restoreState trying to read persistence, but storage object is null");
        }
    }

    public void render(RedrawContext redrawContext) {
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        block0 : switch (this.editMode) {
            case -1: 
            case 0: 
            default: {
                super.keyMoved(joystickEvent);
                break;
            }
            case 1: {
                switch (joystickEvent.getDirection()) {
                    case 2: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionY(-1);
                        break block0;
                    }
                    case 4: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionX(1);
                        break block0;
                    }
                    case 6: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionY(1);
                        break block0;
                    }
                    case 8: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionX(-1);
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerEurope#keyMoved event is ignored, just north, east, south and west are valid directions for character position adjustment");
                break;
            }
            case 2: {
                switch (joystickEvent.getDirection()) {
                    case 4: {
                        joystickEvent.consume();
                        this.characterSet.setCharAngle(0.1f);
                        this.spellerRenderer.setPosition(this.circlePosition, this.circlePosition, 0, true);
                        break block0;
                    }
                    case 8: {
                        joystickEvent.consume();
                        this.characterSet.setCharAngle(-0.1f);
                        this.spellerRenderer.setPosition(this.circlePosition, this.circlePosition, 1, true);
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerEurope#keyMoved event is ignored, just east and west are valid directions for arrow angle adjustment");
            }
        }
    }

    private void initializeEditMode() {
        if (System.getProperty("SpellerEditMode") != null) {
            this.editMode = 0;
            AbstractSpellerCharacterSet2.charSetCacheActive = false;
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.locked == 0) {
            int n = keyEvent.getKeyCode();
            if (n == 17) {
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#keyPressed INC_MENU_ENTER is pressed");
                keyEvent.consume();
                if (!this.isInputAllowed()) {
                    return;
                }
                if (this.editMode != -1) {
                    this.handleEditModeIncMenuEnter();
                } else {
                    this.pressedPosition = this.circlePosition;
                    if (this.circlePosition < this.controlSet.getLength()) {
                        this.pressedControl(this.controlSet.getControlType(this.circlePosition), true);
                    } else if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength()) {
                        this.getLongPressTimer().restart();
                    } else {
                        ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#keyPressed invalid circle position: %1", (long)this.circlePosition);
                    }
                }
            } else if (n == 15) {
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#keyPressed KEY_BACK is pressed");
                if (this.enteredChars.length() > 0) {
                    this.clearTextfield();
                } else {
                    this.resetCursorPosition(false);
                }
                this.refreshView();
            }
        }
    }

    public void handleEditModeIncMenuEnter() {
        if (this.circlePosition < this.controlSet.getLength()) {
            this.editMode = 0;
            this.spellerRenderer.setPosition(this.circlePosition, this.circlePosition, 0, false);
            this.characterSet.storeCharSet();
            this.pressedControl(this.controlSet.getControlType(this.circlePosition), true);
        } else {
            this.editMode = ++this.editMode % 3;
            this.spellerRenderer.setPosition(this.circlePosition, this.circlePosition, 0, false);
            if (this.editMode == 0) {
                this.characterSet.storeCharSet();
            }
        }
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() == 17) {
            this.getLongPressTimer().cancel();
            if (this.locked == 0) {
                if (this.pressedPosition == this.circlePosition) {
                    keyEvent.consume();
                    if (this.circlePosition < this.controlSet.getLength()) {
                        this.releasedControl(this.controlSet.getControlType(this.circlePosition));
                    } else if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength()) {
                        int n = this.characterSet.keyReleased(this.circlePosition - this.controlSet.getLength());
                        if (n < 8) {
                            this.updateModelCommand(n);
                        } else {
                            this.releasedChar((char)n);
                        }
                    } else {
                        ISpellerController.spellerLogCh.log(10000, "SpellerControllerEuropre#keyReleased invalid circle position: %1", (long)this.circlePosition);
                    }
                }
                this.pressedPosition = -1;
            }
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        wheelButtonEvent.consume();
        if (!this.isInputAllowed()) {
            return;
        }
        if (this.locked == 0) {
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            if (this.controlSet.getLength() > 0) {
                if (n == 0) {
                    this.incPosition(n2);
                } else if (n == 1) {
                    this.decPosition(n2);
                }
                if (this.oldCirclePosition != this.circlePosition) {
                    this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, n, true);
                }
            }
        }
    }

    private boolean isInputAllowed() {
        boolean bl = true;
        ILegalDisclaimer iLegalDisclaimer = AbstractWidget.hmiService.getLegalDisclaimer();
        if (iLegalDisclaimer != null && !iLegalDisclaimer.isSpellerAccessAllowed()) {
            bl = false;
            iLegalDisclaimer.showDisclaimer();
        }
        return bl;
    }

    private void incPosition(int n) {
        if (this.controlSet != null && this.characterSet != null) {
            this.oldCirclePosition = this.circlePosition;
            int circlePosition = this.circlePosition;
            final int length = this.controlSet.getLength();
            final int n2 = length + this.characterSet.getLength();
            int n3 = 0;
            boolean b = false;
            if (n2 > 0) {
                while (n > 0 && n3 < n2) {
                    ++circlePosition;
                    ++n3;
                    if (circlePosition >= n2) {
                        circlePosition %= n2;
                    }
                    if (0 <= circlePosition && circlePosition < length) {
                        if (this.controlSet.isPositionEnabled(circlePosition)) {
                            --n;
                            n3 = 0;
                            b = true;
                        }
                    }
                    else {
                        if (this.characterSet.isPositionEnabled(circlePosition - length)) {
                            --n;
                            n3 = 0;
                            b = true;
                        }
                    }
                }
                this.circlePosition = circlePosition;
            }
            if (!b) {
                this.circlePosition = this.oldCirclePosition;
            }
        }
    }

    private void decPosition(int n) {
        if (this.controlSet != null && this.characterSet != null) {
            this.oldCirclePosition = this.circlePosition;
            int n2 = this.circlePosition;
            int n3 = this.controlSet.getLength();
            int n4 = n3 + this.characterSet.getLength();
            int n5 = n2 + n4 + 1;
            int n6 = 0;
            boolean bl = false;
            while (n > 0 && n6 < n5) {
                if (n2 <= 0) {
                    n2 = n4;
                }
                if (0 <= n2 && n2 < n3) {
                    if (this.controlSet.isPositionEnabled(n2 - 1)) {
                        --n;
                        n6 = 0;
                        bl = true;
                    }
                } else if (n2 - 1 - n3 < 0) {
                    if (this.controlSet.isPositionEnabled(n3 - 1)) {
                        --n;
                        n6 = 0;
                        bl = true;
                    }
                } else if (this.characterSet.isPositionEnabled(n2 - 1 - n3)) {
                    --n;
                    n6 = 0;
                    bl = true;
                }
                ++n6;
                --n2;
            }
            this.circlePosition = n2;
            if (!bl) {
                this.circlePosition = this.oldCirclePosition;
            }
        }
    }

    public void setExitType(int n) {
        this.exitButtonType = n;
        if (this.connected) {
            this.refreshView();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#processModelUpdateEvent modelType: %1 ", (long)modelUpdateEvent.getModelType());
        if (this.model == null) {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#processModelUpdateEvent event received but model is null - ignoring event");
            return;
        }
        switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateText();
                if (this.spellerType != 3) {
                    this.refreshView();
                }
                break;
            }
            case 11: {
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#processModelUpdateEvent VALID_CHARS_CHANGED received ");
                this.updateValidChars();
                this.checkDeleteButtonState();
                this.checkExitButtonText();
                this.checkExitButtonState();
                this.checkUniqueMatch();
                this.checkCompletion();
                break;
            }
            case 6: {
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#processModelUpdateEvent CONTENT_CHANGED received", (long)modelUpdateEvent.getModelType());
                this.updateMatchCount();
                break;
            }
            case 2: {
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#processModelUpdateEvent STATUS_CHANGED received", (long)modelUpdateEvent.getModelType());
                this.setStatus(modelUpdateEvent.getClientData1());
                if (!(this.locked != 0 || this.spellerType != 3)) {
                    int n = this.currentCharacterSet;
                    this.processMatching();
                    this.refreshView();
                    if (this.textFieldCursorPosition == 0) {
                        this.resetCursorPosition(false);
                    }
                    this.ensureValidCirclePosition(this.currentCharacterSet != n);
                }
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#processModelUpdateEvent: unknown updateType: %1 ", (long)modelUpdateEvent.getModelType());
            }
        }
    }

    private void updateText() {
        String string;
        if (this.model.getModelType() == 6) {
            string = ((SpellerModelGUI)this.model).getText();
        } else if (this.model.getModelType() == 7) {
            string = ((MatchspellerModelGUI)this.model).getText();
        } else {
            string = "";
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#updateText wrong model type connected: %1", (Object)this.model);
        }
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#updateText processModelUpdateEvent VALUE_UPDATED received - text: %1 ", (Object)string);
        this.enteredChars.delete(0, this.enteredChars.length());
        this.enteredChars.append(string);
        this.setTextFieldCursorPosition(string.length());
    }

    private void updateValidChars() {
        block0 : switch (this.model.getModelType()) {
            case 7: {
                this.validChars = ((MatchspellerModelGUI)this.model).getValidChars();
                if (this.validChars.indexOf(223) != -1) {
                    if (this.validChars.indexOf(83) != -1 || this.validChars.indexOf(115) != -1) {
                        this.validChars = this.validChars.toUpperCase() + '\u00df';
                    } else {
                        StringBuffer stringBuffer = new StringBuffer(this.validChars);
                        this.validChars = this.validChars.toUpperCase();
                        stringBuffer = stringBuffer.replace(this.validChars.indexOf(83), this.validChars.lastIndexOf(83), "\u00df");
                        this.validChars = stringBuffer.toString();
                    }
                } else {
                    this.validChars = this.validChars.toUpperCase();
                }
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#updateValidChars $%1$", (Object)this.validChars);
                break;
            }
            case 6: {
                switch (this.spellerType) {
                    case 2: {
                        this.initializePhoneCharacterSet();
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#updateValidChars received, speller model connected, spellerType: %1 ignoring event", (long)this.spellerType);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#updateValidCharacters called by wrong model. Model has type: %1", (long)this.model.getModelType());
            }
        }
    }

    private void checkUniqueMatch() {
        if (this.model.getModelType() == 7 && ((MatchspellerModelGUI)this.model).isUniqueMatch()) {
            this.oldCirclePosition = this.circlePosition;
            this.circlePosition = this.getExitPosition();
            this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
        }
    }

    private void checkCompletion() {
        if (this.model.getModelType() == 7) {
            String string = ((MatchspellerModelGUI)this.model).getCompletionText();
            if (((MatchspellerModelGUI)this.model).isFullMatch()) {
                string = "";
            }
            this.spellerRenderer.setPossibleCompletion(string);
            ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkCompletion possible completion: %1", (Object)string);
        }
    }

    private void checkDeleteButtonState() {
        if (this.controlSet != null) {
            int n = this.model.getModelType();
            if (n == 7) {
                this.deleteButtonState = ((MatchspellerModelGUI)this.model).getDeleteButtonState();
            } else if (n == 6) {
                this.deleteButtonState = ((SpellerModelGUI)this.model).getDeleteButtonState();
            } else {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#checkDeleteButtonState unknown model type connected: %1 delete button is controlled by Speller internally.", (long)n);
                this.deleteButtonState = -1;
            }
            switch (this.deleteButtonState) {
                case -1: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkDeleteButtonState deleteButtonState is default, delete button is controlled by Speller internally.");
                    break;
                }
                case 1: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkDeleteButtonState CONTROL_DELETE is set true");
                    this.controlSet.setEnabled(7, true);
                    break;
                }
                case 0: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkDeleteButtonState CONTROL_DELETE is set false");
                    this.controlSet.setEnabled(7, false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#checkDeleteButtonState unknown deleteButtonState: %1", (long)this.deleteButtonState);
                }
            }
        }
    }

    private void checkExitButtonState() {
        if (this.controlSet != null) {
            int n = this.model.getModelType();
            if (n == 7) {
                this.exitButtonState = ((MatchspellerModelGUI)this.model).getExitButtonState();
            } else if (n == 6) {
                this.exitButtonState = ((SpellerModelGUI)this.model).getExitButtonState();
            } else {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#checkExitButtonState unknown model type connected: %1 exit button is controlled by Speller internally.", (long)n);
                this.exitButtonState = -1;
            }
            switch (this.exitButtonState) {
                case -1: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkExitButtonState exitButtonState is default, exit button is controlled by Speller internally.");
                    break;
                }
                case 1: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkExitButtonState CONTROL_EXIT is set true");
                    this.controlSet.setEnabled(6, true);
                    break;
                }
                case 0: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#checkExitButtonState checkExitButtonState is set false");
                    this.controlSet.setEnabled(6, false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#checkExitButtonState unknown exitButtonState: %1", (long)this.exitButtonState);
                }
            }
        }
    }

    private void checkExitButtonText() {
        if (this.controlSet != null) {
            int n = -1;
            int n2 = this.model.getModelType();
            if (n2 == 6) {
                n = ((SpellerModelGUI)this.model).getExitButtonText();
            }
            if (n != -1) {
                this.exitButtonType = n;
            }
        }
    }

    private void processMatching() {
        boolean[] blArray = this.characterSet.processMatching(this.validChars, MATCH_SPELLER_MATCH_SETS);
        if (!(this.currentCharacterSet == 4 && blArray[1] || this.currentCharacterSet == 16 && blArray[2])) {
            if (blArray[0]) {
                this.currentCharacterSet = 1;
                this.currentCharacterMainSet = this.currentCharacterSet;
            } else if (blArray[1]) {
                this.currentCharacterSet = 4;
                if (blArray[2]) {
                    this.currentCharacterMainSet = 1;
                } else {
                    this.currentCharacterMainSet = 16;
                }
            } else if (blArray[2]) {
                this.currentCharacterSet = 16;
                this.currentCharacterMainSet = this.currentCharacterSet;
            } else {
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerEurope#processMatching no match found - don't change set");
            }
        }
    }

    private void updateMatchCount() {
        if (this.model.getModelType() == 7) {
            MatchspellerModelGUI matchspellerModelGUI = (MatchspellerModelGUI)this.model;
            int n = matchspellerModelGUI.getMatchCount();
            if (n == 1) {
                this.controlSet.setExitType(0);
            } else {
                this.controlSet.setExitType(1);
            }
            this.spellerRenderer.setMatchCount(n);
            this.checkMatchCountVisibility(n);
            this.spellerRenderer.updatePreviewList(true);
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#updateMatchCount called by wrong model. Model has type: %1", (long)this.model.getModelType());
        }
    }

    private void checkMatchCountVisibility(int n) {
        if (this.model.getModelType() == 7 && this.spellerRenderer != null) {
            int n2 = ((MatchspellerModelGUI)this.model).getMatchCountVisibility();
            switch (n2) {
                case -1: {
                    this.spellerRenderer.setMatchCountVisible(n > 0);
                    break;
                }
                case 1: {
                    this.spellerRenderer.setMatchCountVisible(true);
                    break;
                }
                case 0: {
                    this.spellerRenderer.setMatchCountVisible(false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#checkMatchCountVisibility unknown exitButtonState: %1", (long)this.exitButtonState);
                }
            }
        }
    }

    public void setTextUpdate(boolean bl) {
        this.textUpdate = bl;
    }

    private void releasedChar(char c) {
        this.insertChar(c);
        if (this.spellerType == 3) {
            this.locked = 1;
        } else {
            this.refreshView();
        }
    }

    private void longPressedControl(int n) {
        switch (n) {
            case 7: {
                this.clearTextfield();
                this.refreshView();
                break;
            }
            case 4: {
                this.pressedControl(6, false);
                break;
            }
            case 1: {
                this.incTextFieldCursorPosition();
                this.getRepetitionTimer().restart();
                this.refreshView();
                break;
            }
            case 0: {
                this.decTextFieldCursorPosition();
                this.getRepetitionTimer().restart();
                this.refreshView();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#longPressedControl control: %1 unknown", (long)n);
            }
        }
    }

    private void pressedControl(int n, boolean bl) {
        switch (n) {
            case 7: {
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 4: {
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 2: {
                this.userPressedShift = true;
                this.shiftToggle();
                this.refreshView();
                break;
            }
            case 3: {
                this.specialCharSet();
                this.refreshView();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 6: {
                this.exitPressed();
                break;
            }
            case 5: {
                this.charsetToggle();
                this.refreshView();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 1: {
                this.incTextFieldCursorPosition();
                this.refreshView();
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 0: {
                this.decTextFieldCursorPosition();
                this.refreshView();
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#pressedControl control: %1 unknown", (long)n);
            }
        }
    }

    private void releasedControl(int n) {
        switch (n) {
            case 7: {
                this.removeChar();
                this.refreshView();
                break;
            }
            case 4: {
                this.userPressedShift = false;
                this.releasedChar(' ');
                break;
            }
            case 2: 
            case 3: {
                break;
            }
            case 6: {
                break;
            }
            case 5: {
                this.userPressedShift = false;
                break;
            }
            case 1: {
                break;
            }
            case 0: {
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#releasedControl control: %1 unknown", (long)n);
            }
        }
    }

    private Timer getLongPressTimer() {
        if (this.longPressTimer == null) {
            this.longPressTimer = new Timer(600L, true, new TimerSyncer(this));
        }
        return this.longPressTimer;
    }

    private Timer getRepetitionTimer() {
        if (this.repetitionTimer == null) {
            this.repetitionTimer = new Timer(350L, true, new TimerSyncer(this));
        }
        return this.repetitionTimer;
    }

    public void fireTimer(Timer timer) {
        if (timer == this.longPressTimer) {
            if (this.pressedPosition == this.circlePosition) {
                if (0 <= this.pressedPosition && this.pressedPosition < this.controlSet.getLength()) {
                    this.longPressedControl(this.controlSet.getControlType(this.pressedPosition));
                } else if (this.pressedPosition >= this.controlSet.getLength()) {
                    this.pressedControl(6, false);
                }
                this.triggerRepaint();
            }
        } else if (timer == this.repetitionTimer && this.pressedPosition == this.circlePosition) {
            if (0 <= this.pressedPosition && this.pressedPosition < this.controlSet.getLength()) {
                this.pressedControl(this.controlSet.getControlType(this.pressedPosition), false);
                if (this.pressedPosition == this.controlSet.getPositionOfControl(0) && this.textFieldCursorPosition > 0 || this.pressedPosition == this.controlSet.getPositionOfControl(1) && this.textFieldCursorPosition < this.enteredChars.length()) {
                    this.getRepetitionTimer().restart();
                }
            } else {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#fireTimer doesn't make sense to get repetition timer on character set - ignoring it");
            }
            this.triggerRepaint();
        }
    }

    public void cancelTimer(Timer timer) {
    }

    private void exitPressed() {
        if (this.controlSet.isEnabled(6)) {
            switch (this.controlSet.getExitType()) {
                case 0: 
                case 1: 
                case 2: 
                case 4: {
                    this.locked = 1;
                    if (this.model != null) {
                        if (this.model.getModelType() == 6) {
                            ((SpellerModelGUI)this.model).textChanged(this.enteredChars.toString(), '\u0000');
                            ((SpellerModelGUI)this.model).keyTyped();
                            break;
                        }
                        if (this.model.getModelType() == 7) {
                            ((MatchspellerModelGUI)this.model).keyTyped();
                        }
                    }
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#exitPressed unknown exit type: %1", (long)this.controlSet.getExitType());
                }
            }
        }
    }

    private void clearTextfield() {
        this.enteredChars.delete(0, this.enteredChars.length());
        this.setTextFieldCursorPosition(0);
        this.resetCursorPosition(false);
        if (this.textUpdate) {
            this.updateModelText("", '\u0000');
        }
    }

    private void insertChar(char c) {
        this.enteredChars.insert(this.textFieldCursorPosition, c);
        this.setTextFieldCursorPosition(this.textFieldCursorPosition + 1);
        if (this.textUpdate) {
            this.updateModelText(this.enteredChars.toString(), c);
        }
    }

    private void removeChar() {
        if (this.textFieldCursorPosition > 0) {
            this.enteredChars.deleteCharAt(this.textFieldCursorPosition - 1);
            this.setTextFieldCursorPosition(this.textFieldCursorPosition - 1);
            if (this.spellerType != 3 && this.textFieldCursorPosition == 0) {
                this.resetCursorPosition(false);
            }
            if (this.textUpdate) {
                this.updateModelText(this.enteredChars.toString(), '\b');
            }
        }
    }

    private void updateModelText(String string, char c) {
        if (this.model != null) {
            if (this.model.getModelType() == 7) {
                ((MatchspellerModelGUI)this.model).textChanged(string, c);
            } else if (this.model.getModelType() == 6) {
                ((SpellerModelGUI)this.model).textChanged(string, c);
            }
        }
    }

    private void resetCursorPosition(boolean bl) {
        this.oldCirclePosition = this.circlePosition;
        this.circlePosition = this.getInitialCirclePosition();
        this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, bl);
    }

    private int getInitialCirclePosition() {
        return this.controlSet.getLength();
    }

    private void updateModelCommand(int n) {
        if (this.model != null) {
            if (this.model.getModelType() == 7) {
                ((MatchspellerModelGUI)this.model).commandPressed(n);
            } else if (this.model.getModelType() == 6) {
                ((SpellerModelGUI)this.model).commandPressed(n);
            }
        }
    }

    private void incTextFieldCursorPosition() {
        if (this.textFieldCursorPosition < this.enteredChars.length()) {
            this.setTextFieldCursorPosition(this.textFieldCursorPosition + 1);
        } else {
            this.setTextFieldCursorPosition(0);
        }
    }

    private void decTextFieldCursorPosition() {
        if (this.textFieldCursorPosition > 0) {
            this.setTextFieldCursorPosition(this.textFieldCursorPosition - 1);
        } else {
            this.setTextFieldCursorPosition(this.enteredChars.length());
        }
    }

    private void setTextFieldCursorPosition(int n) {
        this.textFieldCursorPosition = n;
        if (this.textFieldCursorPosition == 0) {
            this.controlSet.setEnabled(7, false);
        }
    }

    private void charsetToggle() {
        switch (this.spellerType) {
            case 0: 
            case 5: {
                if ((this.currentCharacterMainSet & 3) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
                    break;
                }
                if ((this.currentCharacterMainSet & 0x70) != 0) {
                    if (this.charSetShifted) {
                        this.currentCharacterMainSet = this.currentCharacterSet = 1;
                        break;
                    }
                    this.currentCharacterMainSet = this.currentCharacterSet = 2;
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToogle (text speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 1;
                break;
            }
            case 7: 
            case 8: {
                if ((this.currentCharacterMainSet & 3) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 32;
                    break;
                }
                if ((this.currentCharacterMainSet & 0x70) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 1;
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToogle (search speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 1;
                break;
            }
            case 2: 
            case 4: {
                if ((this.currentCharacterMainSet & 3) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 64;
                    break;
                }
                if ((this.currentCharacterMainSet & 0x70) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 1;
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToogle (phone speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 1;
                break;
            }
            case 3: {
                if ((this.currentCharacterMainSet & 1) != 0) {
                    if (this.characterSet.isMatchOnSet(16)) {
                        this.currentCharacterMainSet = this.currentCharacterSet = 16;
                        break;
                    }
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", 16L);
                    break;
                }
                if ((this.currentCharacterMainSet & 0x10) != 0) {
                    if (this.characterSet.isMatchOnSet(1)) {
                        this.currentCharacterMainSet = this.currentCharacterSet = 1;
                        break;
                    }
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", 1L);
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToogle (match speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 1;
                break;
            }
            case 1: 
            case 6: 
            case 9: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToggle should be disabled for speller type: %1", (long)this.spellerType);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#charsetToggle unknown speller type: %1", (long)this.spellerType);
            }
        }
    }

    private void specialCharSet() {
        switch (this.spellerType) {
            case 0: 
            case 5: {
                if (this.charSetShifted) {
                    this.currentCharacterSet = 4;
                    this.currentCharacterMainSet = 16;
                    break;
                }
                this.currentCharacterSet = 8;
                this.currentCharacterMainSet = 16;
                break;
            }
            case 3: {
                this.currentCharacterSet = 4;
                if (this.characterSet.isMatchOnSet(1)) {
                    this.currentCharacterMainSet = 16;
                    break;
                }
                if (this.characterSet.isMatchOnSet(16)) {
                    this.currentCharacterMainSet = 1;
                    break;
                }
                this.currentCharacterMainSet = 16;
                break;
            }
            case 1: 
            case 2: 
            case 4: 
            case 6: 
            case 7: 
            case 8: 
            case 9: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#specialCharSet switch should be disabled for speller type: %1", (long)this.spellerType);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#specialCharSet unknown speller type: %1", (long)this.spellerType);
            }
        }
    }

    private void checkAutomaticShift() {
        if (!this.userPressedShift && (this.currentCharacterSet & 3) != 0) {
            if (this.textFieldCursorPosition == 0 || this.enteredChars.charAt(this.textFieldCursorPosition - 1) == ' ') {
                this.currentCharacterMainSet = this.currentCharacterSet = 1;
                this.charSetShifted = true;
            } else {
                this.currentCharacterMainSet = this.currentCharacterSet = 2;
                this.charSetShifted = false;
            }
        }
    }

    private void shiftToggle() {
        block0 : switch (this.currentCharacterSet) {
            case 1: {
                this.currentCharacterMainSet = this.currentCharacterSet = 2;
                this.charSetShifted = false;
                break;
            }
            case 2: {
                this.currentCharacterMainSet = this.currentCharacterSet = 1;
                this.charSetShifted = true;
                break;
            }
            case 16: {
                switch (this.spellerType) {
                    case 2: 
                    case 4: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 64;
                        break block0;
                    }
                }
                this.currentCharacterMainSet = this.currentCharacterSet = 32;
                break;
            }
            case 32: 
            case 64: {
                this.currentCharacterMainSet = this.currentCharacterSet = 16;
                break;
            }
            case 4: {
                this.currentCharacterSet = 8;
                this.charSetShifted = false;
                break;
            }
            case 8: {
                this.currentCharacterSet = 4;
                this.charSetShifted = true;
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#shiftToggle unknown current charset: %1 don't know what to shift.", (long)this.currentCharacterSet);
            }
        }
    }

    private void refreshView() {
        switch (this.spellerType) {
            case 5: {
                this.refreshViewTextListSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 0: {
                this.refreshViewTextSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 1: {
                this.refreshViewPinSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 2: {
                this.refreshViewPhoneSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 3: {
                this.refreshViewMatchSpeller();
                break;
            }
            case 9: {
                this.refreshViewBluetoothSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 7: {
                this.refreshViewSearchSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 8: {
                this.refreshViewImportSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 6: {
                this.refreshViewPasswordSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            case 4: {
                this.refreshViewDTMFSpeller();
                this.ensureValidCirclePosition(false);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerEurope#initialize: Unknown speller type: Type %1", (long)this.spellerType);
            }
        }
        this.spellerRenderer.refreshView(this.enteredChars.toString(), this.textFieldCursorPosition);
    }

    private void ensureValidCirclePosition(boolean bl) {
        int n = this.controlSet.getLength();
        int n2 = this.characterSet.getLength() + n - 1;
        if (this.circlePosition > n2) {
            this.circlePosition = n2;
        }
        boolean bl2 = false;
        if (this.circlePosition < n) {
            if (!this.controlSet.isPositionEnabled(this.circlePosition)) {
                this.incPosition(1);
                if (this.oldCirclePosition != this.circlePosition) {
                    this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
                    bl2 = true;
                }
            }
        } else if (!this.characterSet.isPositionEnabled(this.circlePosition - n)) {
            int n3 = this.characterSet.getNearestCharacterPosition(this.circlePosition - n);
            if (n3 != -1) {
                this.oldCirclePosition = this.circlePosition;
                this.circlePosition = n3 + n;
                this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
                bl2 = true;
            } else {
                if (this.controlSet.isEnabled(6)) {
                    n3 = this.controlSet.getPositionOfControl(6);
                } else {
                    for (int i = 0; i < n; ++i) {
                        if (this.controlSet.isPositionEnabled(i)) {
                            n3 = i;
                            break;
                        }
                    }
                }
                if (n3 != -1) {
                    this.oldCirclePosition = this.circlePosition;
                    this.circlePosition = n3;
                    this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
                    bl2 = true;
                }
            }
        }
        if (bl && !bl2) {
            this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
        }
    }

    private void refreshViewTextSpeller() {
        this.checkAutomaticShift();
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        int n = this.enteredChars.length();
        this.controlSet.setEnabled(6, n >= this.textFieldMinLength);
        this.controlSet.setEnabled(4, n < this.textFieldMaxLength);
        if (n > 0) {
            this.controlSet.setEnabled(0, true);
            this.controlSet.setEnabled(1, true);
        } else {
            this.controlSet.setEnabled(0, false);
            this.controlSet.setEnabled(1, false);
        }
        if (n >= this.textFieldMaxLength) {
            this.controlSet.setEnabled(3, false);
            this.controlSet.setEnabled(5, false);
            this.controlSet.setEnabled(2, false);
        } else {
            this.controlSet.setEnabled(3, (this.currentCharacterSet & 0xC) == 0);
            this.controlSet.setEnabled(5, true);
            this.controlSet.setEnabled(2, true);
        }
        this.checkDisableAll();
    }

    private void refreshViewMatchSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterMainSet);
        if (this.deleteButtonState == -1) {
            this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        }
        if (this.exitButtonState == -1) {
            this.controlSet.setEnabled(6, this.enteredChars.length() >= this.textFieldMinLength);
        }
        if (this.validChars != null) {
            this.controlSet.setEnabled(4, this.validChars.indexOf(32) != -1);
            if ((this.currentCharacterSet & 3) != 0) {
                this.controlSet.setEnabled(5, this.characterSet.isMatchOnSet(16));
                this.controlSet.setEnabled(3, this.characterSet.isMatchOnSet(4));
            } else if ((this.currentCharacterSet & 0x70) != 0) {
                this.controlSet.setEnabled(5, this.characterSet.isMatchOnSet(1));
                this.controlSet.setEnabled(3, this.characterSet.isMatchOnSet(4));
            } else {
                if ((this.currentCharacterMainSet & 3) != 0) {
                    this.controlSet.setEnabled(5, this.characterSet.isMatchOnSet(16));
                } else {
                    this.controlSet.setEnabled(5, this.characterSet.isMatchOnSet(1));
                }
                this.controlSet.setEnabled(3, false);
            }
        }
        if (this.enteredChars.length() >= this.textFieldMaxLength) {
            this.characterSet.disableAll(true);
        }
    }

    private void refreshViewPhoneSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        if (this.deleteButtonState == -1) {
            this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        }
        int n = this.enteredChars.length();
        if (this.exitButtonState == -1) {
            this.controlSet.setEnabled(6, n >= this.textFieldMinLength);
        }
        if (n > 0) {
            this.controlSet.setEnabled(0, true);
            this.controlSet.setEnabled(1, true);
        } else {
            this.controlSet.setEnabled(0, false);
            this.controlSet.setEnabled(1, false);
        }
        this.checkDisableAll();
    }

    private void refreshViewPinSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        if (this.deleteButtonState == -1) {
            this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        }
        if (this.exitButtonState == -1) {
            this.controlSet.setEnabled(6, this.enteredChars.length() >= this.textFieldMinLength);
        }
        this.checkDisableAll();
    }

    private void refreshViewPasswordSpeller() {
        this.refreshViewPinSpeller();
    }

    private void refreshViewBluetoothSpeller() {
        this.refreshViewPinSpeller();
    }

    private void refreshViewImportSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        int n = this.enteredChars.length();
        if (n > 0) {
            this.controlSet.setEnabled(0, true);
            this.controlSet.setEnabled(1, true);
            this.controlSet.setExitType(0);
            this.spellerRenderer.updatePreviewList(false);
        } else {
            this.controlSet.setEnabled(0, false);
            this.controlSet.setEnabled(1, false);
            this.controlSet.setExitType(this.exitButtonType);
            if (this.exitButtonType != 0) {
                this.spellerRenderer.updatePreviewList(true);
            }
        }
        this.controlSet.setEnabled(5, n < this.textFieldMaxLength);
        this.checkDisableAll();
    }

    private void refreshViewSearchSpeller() {
        this.refreshViewImportSpeller();
    }

    private void refreshViewTextListSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        if (this.deleteButtonState == -1) {
            this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        }
        int n = this.enteredChars.length();
        if (this.exitButtonState == -1) {
            this.controlSet.setEnabled(6, n >= this.textFieldMinLength);
        }
        this.controlSet.setEnabled(4, n < this.textFieldMaxLength);
        if (n > 0) {
            this.controlSet.setEnabled(0, true);
            this.controlSet.setEnabled(1, true);
            this.controlSet.setExitType(0);
            this.spellerRenderer.updatePreviewList(false);
        } else {
            this.controlSet.setEnabled(0, false);
            this.controlSet.setEnabled(1, false);
            this.controlSet.setExitType(1);
            this.spellerRenderer.updatePreviewList(true);
        }
        if (n >= this.textFieldMaxLength) {
            this.controlSet.setEnabled(3, false);
            this.controlSet.setEnabled(5, false);
            this.controlSet.setEnabled(2, false);
        } else {
            this.controlSet.setEnabled(3, (this.currentCharacterSet & 0xC) == 0);
            this.controlSet.setEnabled(5, true);
            this.controlSet.setEnabled(2, true);
        }
        this.checkDisableAll();
    }

    private void refreshViewDTMFSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setEnabled(6, this.enteredChars.length() >= this.textFieldMinLength);
        this.checkDisableAll();
    }

    private void checkDisableAll() {
        if (this.locked != 2 && this.enteredChars.length() < this.textFieldMaxLength) {
            this.characterSet.disableAll(false);
        } else {
            this.characterSet.disableAll(true);
        }
    }

    public void setStatus(int n) {
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerEurope#setStatus status changed: %1 ", (long)n);
        switch (n) {
            case 1: {
                this.locked = 0;
                break;
            }
            case 0: {
                this.locked = 1;
                break;
            }
            case 2: {
                this.locked = 2;
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerEurope#setStatus unknown status: ", (long)n);
            }
        }
    }

    public int getLocked() {
        return this.locked;
    }

    public void setSpellerType(int n) {
        this.spellerType = n;
    }

    public int getSpellerType() {
        return this.spellerType;
    }

    public void setOpacity(float f) {
        super.setOpacity(f);
        ((AbstractWidget)((Object)this.spellerRenderer)).setOpacity(f);
    }
}

