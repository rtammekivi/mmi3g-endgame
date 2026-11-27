/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.MatchspellerModelGUI;
import de.audi.atip.hmi.modelaccess.SpellerModelAsiaGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.MatrixWidget;
import de.audi.tghu.hmi.view.PinYinFreeTextConverter;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetChina;
import de.audi.tghu.hmi.view.asia.ISpellerControlSetChina;
import de.audi.tghu.hmi.view.asia.ISpellerControllerChina;
import de.audi.tghu.hmi.view.asia.ISpellerRendererChina;
import de.audi.tghu.hmi.view.asia.WidgetStorageObjectSpellerChina;
import de.audi.tghu.hmi.view.WidgetStorageObject;
import de.audi.atip.statemachine.SMEvent;

public class SpellerControllerChina
extends AbstractWidget
implements ISpellerControllerChina,
TimerListener {
    public static final char DONT_CARE = '\u0000';
    public static final char BACKSPACE = '\b';
    public static final char MAIL_BOX = '\ue200';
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
    private ISpellerRendererChina spellerRenderer = null;
    private ISpellerCharacterSetChina characterSet = null;
    private ISpellerControlSetChina controlSet = null;
    private MatrixWidget matrixList = null;
    private boolean focusOnMatrix = false;
    private ListWidget previewList = null;
    private int focusedPreviewListRow = -1;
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
    private boolean charSetShifted = true;
    private boolean pinYinConversionActive = false;
    private int currentCharacterSet = -1;
    private int currentCharacterMainSet = this.currentCharacterSet;
    private int deleteButtonState = -1;
    private int exitButtonState = -1;
    private static final int[] MATCH_SPELLER_MATCH_SETS = new int[]{1, 8};
    private static final int[] PIN_SPELLER_MATCH_SETS = new int[]{16};
    private static final int[] HOUSE_NUMBER_SPELLER_MATCH_SETS = new int[]{64};
    private static final int[] PHONE_SPELLER_MATCH_SETS = new int[]{16, 2};
    private static final int[] ZIP_PHONE_SPELLER_MATCH_SETS = new int[]{32};
    private int editMode = -1;
    private int configuredExitType = 0;
    private boolean connected = false;
    private int matchCount = 0;
    private StringBuffer spelledInPinYin = new StringBuffer(6);
    private static final int MATRIX_SUB_CONTENT_SIZE = 30;
    private String validPinYinChars = null;
    private int spellerMode = 0;

    public SpellerControllerChina() {
    }

    public SpellerControllerChina(int n) {
        this();
        this.spellerType = n;
    }

    public void setSpellerRenderer(ISpellerRendererChina iSpellerRendererChina) {
        if (this.spellerRenderer != null) {
            this.remove((AbstractWidget)((Object)this.spellerRenderer));
            this.controlSet = null;
            this.characterSet = null;
        }
        this.spellerRenderer = iSpellerRendererChina;
        this.add((AbstractWidget)((Object)this.spellerRenderer));
    }

    public void connected(HMITerminalImpl hMITerminalImpl, AbstractScreenFactory abstractScreenFactory, boolean bl) {
        if (this.previewList != null) {
            this.spellerRenderer.setPreviewList(this.previewList);
        }
        super.connected(hMITerminalImpl, abstractScreenFactory, bl);
        this.initializeStructure();
        this.initializeEditMode();
        if (this.model != null) {
            int n = abstractScreenFactory.getLanguage();
            switch (this.model.getModelType()) {
                case 15:
                    SpellerModelAsiaGUI spellerModelAsiaGUI = (SpellerModelAsiaGUI)this.model;
                    this.textFieldMinLength = spellerModelAsiaGUI.getMinLength();
                    this.textFieldMaxLength = spellerModelAsiaGUI.getMaxLength();
                    if (bl) {
                        this.spellerMode = 0;
                        this.spelledInPinYin.delete(0, this.spelledInPinYin.length());
                        this.focusOnMatrix = false;
                        if (!spellerModelAsiaGUI.isEmpty()) {
                            this.circlePosition = this.controlSet.getPositionOfControl(6);
                            this.enteredChars.append(spellerModelAsiaGUI.getText());
                            this.setTextFieldCursorPosition(this.enteredChars.length());
                            break;
                        }
                        this.circlePosition = this.controlSet.getLength();
                        break;
                    }
                    this.restoreState();
                    break;
                case 7:
                    MatchspellerModelGUI matchspellerModelGUI = (MatchspellerModelGUI)this.model;
                    this.textFieldMinLength = matchspellerModelGUI.getMinLength();
                    this.textFieldMaxLength = matchspellerModelGUI.getMaxLength();
                    if (matchspellerModelGUI.getLanguage() != -1) {
                        n = matchspellerModelGUI.getLanguage();
                    }
                    this.updateValidChars();
                    this.checkExitButtonState();
                    this.checkDeleteButtonState();
                    this.updateMatchCount();
                    this.textUpdate = true;
                    if (!matchspellerModelGUI.isEmpty()) {
                        this.circlePosition = this.controlSet.getPositionOfControl(6);
                        this.enteredChars.append(matchspellerModelGUI.getText());
                        this.setTextFieldCursorPosition(this.enteredChars.length());
                        break;
                    }
                    this.circlePosition = this.controlSet.getLength();
                    break;
                default:
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#connected unsupported model added - modelType is: %1", (long)this.model.getModelType());
            }
            this.characterSet.setLanguage(n);
            this.controlSet.setLanguage(n);
            this.setStatus(this.model.getStatus());
            this.initializeSpellerType();
            this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
            this.connected = true;
        }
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
            case 0: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 2;
                }
                this.controlSet.setEnabled(2, true);
                this.controlSet.setEnabled(5, true);
                this.pinYinConversionActive = true;
                if (this.spelledInPinYin.length() > 0) {
                    this.validPinYinChars = PinYinFreeTextConverter.getValidPinYinChars(this.spelledInPinYin);
                    this.updateMatrix();
                } else {
                    this.characterSet.enableAll();
                }
                this.refreshView();
                break;
            }
            case 3: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 2;
                }
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.controlSet.setEnabled(2, false);
                this.pinYinConversionActive = false;
                this.processMatching();
                this.refreshView();
                break;
            }
            case 2: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.initializePhoneCharacterSet();
                break;
            }
            case 1: {
                this.spellerRenderer.setCamouflage(1);
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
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
                this.currentCharacterSet = 32;
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.processMatchingZipPhone();
                this.refreshView();
                break;
            }
            case 10: {
                this.currentCharacterSet = 64;
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.processMatchingHouseNumber();
                this.refreshView();
                break;
            }
            case 8: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(6, true);
                this.controlSet.setEnabled(5, true);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.characterSet.processMatching("0123456789+*#ABCDEFGHIJKLMNOPQRSTUVWXYZ", PHONE_SPELLER_MATCH_SETS);
                this.refreshView();
                break;
            }
            case 9: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.controlSet.setEnabled(0, false);
                this.controlSet.setEnabled(1, false);
                this.characterSet.processMatching("0123456789", PIN_SPELLER_MATCH_SETS);
                this.spellerRenderer.setAutoGrouping(4, ' ');
                this.refreshView();
                break;
            }
            case 5: {
                break;
            }
            case 6: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
                }
                this.controlSet.setEnabled(2, false);
                this.controlSet.setEnabled(3, false);
                this.controlSet.setEnabled(4, false);
                this.refreshView();
                break;
            }
            case 4: {
                if (this.currentCharacterSet == -1) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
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
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#initialize: Unknown speller type: Type %1", (long)this.spellerType);
            }
        }
    }

    private void initializePhoneCharacterSet() {
        String string = "0123456789*#";
        this.characterSet.processMatching(string, PHONE_SPELLER_MATCH_SETS);
        this.refreshView();
    }

    public void disconnecting() {
        this.connected = false;
        this.pressedPosition = -1;
        if (this.longPressTimer != null && !this.longPressTimer.isCanceled()) {
            this.longPressTimer.cancel();
        }
        if (this.repetitionTimer != null && !this.repetitionTimer.isCanceled()) {
            this.repetitionTimer.cancel();
        }
        this.characterSet.storeCharSet();
        this.editMode = -1;
        super.disconnecting();
        this.storeState();
        this.spelledInPinYin.delete(0, this.spelledInPinYin.length());
        this.currentCharacterSet = this.currentCharacterMainSet = -1;
    }

    private void storeState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObjectSpellerChina widgetStorageObjectSpellerChina = (WidgetStorageObjectSpellerChina)widgetPersistenceManager.getStorageObject();
        if (widgetStorageObjectSpellerChina == null) {
            widgetStorageObjectSpellerChina = new WidgetStorageObjectSpellerChina(this.enteredChars.toString(), this.spelledInPinYin.toString(), this.circlePosition, this.currentCharacterSet, this.currentCharacterMainSet, this.currentCharacterSet, this.textFieldCursorPosition, this.spellerMode, this.focusOnMatrix);
        } else {
            widgetStorageObjectSpellerChina.setValues(this.enteredChars.toString(), this.spelledInPinYin.toString(), this.circlePosition, this.currentCharacterSet, this.currentCharacterMainSet, this.currentCharacterSet, this.textFieldCursorPosition, this.spellerMode, this.focusOnMatrix);
        }
        this.terminal.getWidgetPersistenceManager().store(widgetStorageObjectSpellerChina);
    }

    private void restoreState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObjectSpellerChina widgetStorageObjectSpellerChina = (WidgetStorageObjectSpellerChina)widgetPersistenceManager.read();
        if (widgetStorageObjectSpellerChina != null) {
            String string = widgetStorageObjectSpellerChina.getString();
            if (string != null) {
                this.enteredChars.append(string);
                this.setTextFieldCursorPosition(this.enteredChars.length());
            }
            this.circlePosition = widgetStorageObjectSpellerChina.getPosition();
            this.currentCharacterSet = widgetStorageObjectSpellerChina.getCharacterSet();
            this.currentCharacterMainSet = widgetStorageObjectSpellerChina.getCharacterSetMain();
            this.characterSet.setCharSet(this.currentCharacterSet);
            this.controlSet.setCharSet(this.currentCharacterMainSet);
            this.spellerMode = widgetStorageObjectSpellerChina.getSpellerMode();
            if (this.spelledInPinYin.length() > 0) {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#restoreState spelledInPinYin buffer contains data - should have been deleted on disconnect - errors may occur - data: %1", (Object)this.spelledInPinYin.toString());
                this.spelledInPinYin.delete(0, this.spelledInPinYin.length());
            }
            this.spelledInPinYin.append(widgetStorageObjectSpellerChina.getSpelledInPinYin());
            this.textFieldCursorPosition = widgetStorageObjectSpellerChina.getTextfieldCursorPosition();
            this.focusOnMatrix = widgetStorageObjectSpellerChina.isFocusOnMatrix();
        } else {
            ISpellerController.spellerLogCh.log(1000000, "SpellerControllerChina#restoreState trying to read persistence, but storage object is null");
        }
    }

    public void render(RedrawContext redrawContext) {
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        block0 : switch (this.editMode) {
            case -1: 
            case 0: 
            default: {
                if (this.matrixList != null) {
                    this.handleKeyMovedMatrixList(joystickEvent);
                    break;
                }
                if (this.previewList != null) {
                    this.handleKeyMovedPreviewList(joystickEvent);
                    break;
                }
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#keyMoved no matrixList or previewList available - calling super.keyMoved()");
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
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerChina#keyMoved event is ignored, just north, east, south and west are valid directions for character position adjustment");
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
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerChina#keyMoved event is ignored, just east and west are valid directions for arrow angle adjustment");
            }
        }
    }

    private void handleKeyMovedMatrixList(JoystickEvent joystickEvent) {
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#handleKeyMovedMatrixList focusOnMatrix: %1 eventDirection: %2", this.focusOnMatrix, (long)joystickEvent.getDirection());
        if (this.focusOnMatrix) {
            this.matrixList.keyMoved(joystickEvent);
            if (!joystickEvent.isConsumed() && this.spellerMode == 0) {
                switch (joystickEvent.getDirection()) {
                    case 4: 
                    case 6: {
                        this.switchToMode(1);
                        joystickEvent.consume();
                        break;
                    }
                    case 2: {
                        this.resetMatrixFocus();
                        joystickEvent.consume();
                        break;
                    }
                    default: {
                        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#keyMoved focusOnMatrix is true event ignored");
                        break;
                    }
                }
            }
        } else if (joystickEvent.getDirection() == 6) {
            joystickEvent.consume();
            this.matrixList.resetFocus();
            this.focusOnMatrix = true;
            this.matrixList.setFocused(true);
        }
    }

    private void handleKeyMovedPreviewList(JoystickEvent joystickEvent) {
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#handleKeyMovedPreviewList focusOnPreview: %1 eventDirection: %2", this.focusOnMatrix, (long)joystickEvent.getDirection());
        switch (joystickEvent.getDirection()) {
            case 2: {
                if (this.focusedPreviewListRow != -1) {
                    this.previewList.setHighlighted(--this.focusedPreviewListRow);
                }
                joystickEvent.consume();
                break;
            }
            case 6: {
                if (this.previewList.isOnScreen() && this.focusedPreviewListRow < this.matchCount - 1) {
                    if (this.focusedPreviewListRow + 1 < this.previewList.getVisibleRowsPerPage()) {
                        this.previewList.setHighlighted(++this.focusedPreviewListRow);
                    } else {
                        this.resetPreviewListFocus();
                        this.exitPressed();
                    }
                }
                joystickEvent.consume();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#handleKeyMovedPreviewList focusOnMatrix is true event ignored");
            }
        }
    }

    public void keyPressed(KeyEvent keyEvent) {
        if (!keyEvent.isConsumed() && this.locked == 0) {
            int n = keyEvent.getKeyCode();
            switch (this.spellerMode) {
                case 0: {
                    if (n == 17) {
                        keyEvent.consume();
                        if (this.focusedPreviewListRow == -1) {
                            if (this.editMode != -1) {
                                this.handleEditModeIncMenuEnter();
                            }
                            else {
                                this.pressedPosition = this.circlePosition;
                                if (this.circlePosition < this.controlSet.getLength()) {
                                    if (!this.focusOnMatrix) {
                                        this.pressedControl(this.controlSet.getControlType(this.circlePosition), true);
                                    }
                                }
                                else if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength()) {
                                    this.getLongPressTimer().restart();
                                }
                                else {
                                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#keyPressed invalid circle position: %1", (long)this.circlePosition);
                                }
                            }
                        }
                        else if (this.previewList != null) {
                            this.previewList.keyPressed(keyEvent, this.focusedPreviewListRow);
                        }
                    }
                    else if (n == 15) {
                        if (this.focusedPreviewListRow != -1 && this.previewList != null) {
                            keyEvent.consume();
                            this.resetPreviewListFocus();
                        }
                        else if (this.focusOnMatrix && this.matrixList != null) {
                            keyEvent.consume();
                            this.resetMatrixFocus();
                        }
                        else if (this.enteredChars.length() > 0) {
                            this.clearTextfield();
                            this.refreshView();
                        }
                    }
                    break;
                }
                case 1: {
                    if (n == 17) {
                        keyEvent.consume();
                        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#keyPressed enter pressed spellerMode: %1 switch to spellerMode: %2", (long)this.spellerMode, 0L);
                        if (this.matrixList != null) {
                            this.handleMatrixListKanjiConv();
                        }
                        this.switchToMode(0);
                    }
                    else if (n == 15) {
                        keyEvent.consume();
                        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#keyPressed HK_RETURN pressed spellerMode: %1 switch to spellerMode: %2", (long)this.spellerMode, 0L);
                        this.switchToMode(0);
                    }
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerController#keyPressed unknown speller mode: %1", (long)this.spellerMode);
                }
            }
        }
    }

    private void initializeEditMode() {
        if (System.getProperty("SpellerEditMode") != null) {
            this.editMode = 0;
            AbstractSpellerCharacterSet2.charSetCacheActive = false;
        }
    }

    private void handleEditModeIncMenuEnter() {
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
                    if (this.focusOnMatrix && this.matrixList != null) {
                        this.handleMatrixListKanjiConv();
                    } else if (this.circlePosition < this.controlSet.getLength()) {
                        this.releasedControl(this.controlSet.getControlType(this.circlePosition));
                    } else if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength()) {
                        int n = this.characterSet.keyReleased(this.circlePosition - this.controlSet.getLength());
                        if (n < 8) {
                            this.updateModelCommand(n);
                        } else {
                            this.releasedChar((char)n, false);
                        }
                    } else {
                        ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#keyReleased invalid circle position: %1", (long)this.circlePosition);
                    }
                }
                this.pressedPosition = -1;
            }
        }
    }

    private void handleMatrixListKanjiConv() {
        char c = this.matrixList.getCurrentCharacter();
        if (c == '\u0000') {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#releasedChar currentCharacter is: '\u0000'");
        }
        this.removeSpelledInPinYin();
        this.resetMatrixFocus();
        this.matrixList.setVisible(false);
        this.releasedChar(c, true);
    }

    private void removeSpelledInPinYin() {
        int n = this.spelledInPinYin.length();
        if (n > 0) {
            int n2 = this.textFieldCursorPosition - n;
            this.enteredChars.delete(n2, this.textFieldCursorPosition);
            this.spelledInPinYin.delete(0, n);
            this.textFieldCursorPosition = n2;
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        wheelButtonEvent.consume();
        if (this.locked == 0) {
            if (this.spellerMode == 1) {
                if (this.matrixList != null) {
                    this.focusOnMatrix = true;
                    this.matrixList.keyTurned(wheelButtonEvent);
                } else {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#keyTurned spellerMode is MODE_KANJI_CONV but matrixList is null: %1", (Object)this.matrixList);
                }
            } else {
                if (this.matrixList != null) {
                    this.resetMatrixFocus();
                }
                if (this.previewList != null) {
                    this.resetPreviewListFocus();
                }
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
    }

    private void incPosition(int n) {
        if (this.controlSet != null && this.characterSet != null) {
            this.oldCirclePosition = this.circlePosition;
            int circlePosition = this.circlePosition;
            final int length = this.controlSet.getLength();
            final int n2 = length + this.characterSet.getLength();
            int n3 = 0;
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
                        }
                    }
                    else {
                        if (this.characterSet.isPositionEnabled(circlePosition - length)) {
                            --n;
                            n3 = 0;
                        }
                    }
                }
                this.circlePosition = circlePosition;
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
            while (n > 0 && n6 < n5) {
                if (n2 <= 0) {
                    n2 = n4;
                }
                if (0 <= n2 && n2 < n3) {
                    if (this.controlSet.isPositionEnabled(n2 - 1)) {
                        --n;
                        n6 = 0;
                    }
                } else if (n2 - 1 - n3 < 0) {
                    if (this.controlSet.isPositionEnabled(n3 - 1)) {
                        --n;
                        n6 = 0;
                    }
                } else if (this.characterSet.isPositionEnabled(n2 - 1 - n3)) {
                    --n;
                    n6 = 0;
                }
                ++n6;
                --n2;
            }
            this.circlePosition = n2;
        }
    }

    public void setExitType(int n) {
        this.configuredExitType = n;
        if (this.connected) {
            this.refreshView();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#processModelUpdateEvent modelType: %1 ", (long)modelUpdateEvent.getModelType());
        if (this.model == null) {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#processModelUpdateEvent event received but model is null - ignoring event");
            return;
        }
        block0 : switch (modelUpdateEvent.getUpdateType()) {
            case 1: {
                this.updateText();
                if (!this.isMatchSpeller()) {
                    this.refreshView();
                }
                break;
            }
            case 11: {
                this.updateValidChars();
                this.checkDeleteButtonState();
                this.checkExitButtonState();
                this.checkUniqueMatch();
                this.checkCompletion();
                break;
            }
            case 6: {
                this.updateMatchCount();
                break;
            }
            case 2: {
                this.setStatus(modelUpdateEvent.getClientData1());
                if (this.locked == 0) {
                    switch (this.spellerType) {
                        case 3: {
                            this.processMatching();
                            this.refreshView();
                            break block0;
                        }
                        case 7: {
                            this.processMatchingZipPhone();
                            this.refreshView();
                            break block0;
                        }
                        case 10: {
                            this.processMatchingHouseNumber();
                            this.refreshView();
                            break block0;
                        }
                    }
                }
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#processModelUpdateEvent: unknown updateType: %1 ", (long)modelUpdateEvent.getModelType());
            }
        }
    }

    private void updateText() {
        String string;
        if (this.model.getModelType() == 15) {
            string = ((SpellerModelAsiaGUI)this.model).getText();
        } else if (this.model.getModelType() == 7) {
            string = ((MatchspellerModelGUI)this.model).getText();
        } else {
            string = "";
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#updateText wrong model type connected: %1", (Object)this.model);
        }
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
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#updateValidChars $%1$", (Object)this.validChars);
                break;
            }
            case 15: {
                switch (this.spellerType) {
                    case 2: {
                        this.initializePhoneCharacterSet();
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#updateValidChars received, speller model connected, spellerType: %1 ignoring event", (long)this.spellerType);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#updateValidCharacters called by wrong model. Model has type: %1", (long)this.model.getModelType());
            }
        }
    }

    private void checkUniqueMatch() {
        if (this.model.getModelType() == 7 && ((MatchspellerModelGUI)this.model).isUniqueMatch()) {
            this.oldCirclePosition = this.circlePosition;
            this.circlePosition = this.controlSet.getPositionOfControl(6);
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
        }
    }

    private void checkDeleteButtonState() {
        if (this.model.getModelType() == 7 && this.controlSet != null) {
            this.deleteButtonState = ((MatchspellerModelGUI)this.model).getDeleteButtonState();
            switch (this.deleteButtonState) {
                case -1: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#checkDeleteButtonState deleteButtonState is default, delete button is controlled by Speller internally.");
                    break;
                }
                case 1: {
                    this.controlSet.setEnabled(7, true);
                    break;
                }
                case 0: {
                    this.controlSet.setEnabled(7, false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#checkDeleteButtonState unknown deleteButtonState: %1", (long)this.deleteButtonState);
                }
            }
        }
    }

    private void checkExitButtonState() {
        if (this.model.getModelType() == 7 && this.controlSet != null) {
            this.exitButtonState = ((MatchspellerModelGUI)this.model).getExitButtonState();
            switch (this.exitButtonState) {
                case -1: {
                    ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#checkExitButtonState exitButtonState is default, exit button is controlled by Speller internally.");
                    break;
                }
                case 1: {
                    this.controlSet.setEnabled(6, true);
                    break;
                }
                case 0: {
                    this.controlSet.setEnabled(6, false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#checkExitButtonState unknown exitButtonState: %1", (long)this.exitButtonState);
                }
            }
        }
    }

    private boolean isMatchSpeller() {
        return this.spellerType == 3 || this.spellerType == 7 || this.spellerType == 10;
    }

    private void processMatching() {
        this.characterSet.processMatching(this.validChars, MATCH_SPELLER_MATCH_SETS);
        if (this.characterSet.isMatchOnSet(1)) {
            this.currentCharacterSet = 1;
            this.currentCharacterMainSet = 2;
        } else if (this.characterSet.isMatchOnSet(8)) {
            this.currentCharacterSet = this.currentCharacterMainSet = 8;
        } else {
            ISpellerController.spellerLogCh.log(1000000, "SpellerControllerChina#processMatching no match found - don't change set");
        }
    }

    private void updateMatchCount() {
        if (this.model.getModelType() == 7) {
            MatchspellerModelGUI matchspellerModelGUI = (MatchspellerModelGUI)this.model;
            this.matchCount = matchspellerModelGUI.getMatchCount();
            if (this.matchCount == 1) {
                this.controlSet.setExitType(0);
            } else {
                this.controlSet.setExitType(1);
            }
            this.spellerRenderer.setMatchCount(this.matchCount);
            this.checkMatchCountVisibility(this.matchCount);
            this.spellerRenderer.updatePreviewList(true);
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#updateMatchCount called by wrong model. Model has type: %1", (long)this.model.getModelType());
        }
    }

    private void processMatchingZipPhone() {
        this.characterSet.processMatching(this.validChars, ZIP_PHONE_SPELLER_MATCH_SETS);
        this.currentCharacterSet = 32;
    }

    private void processMatchingHouseNumber() {
        this.characterSet.processMatching(this.validChars, HOUSE_NUMBER_SPELLER_MATCH_SETS);
        this.currentCharacterSet = 64;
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
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#checkMatchCountVisibility unknown exitButtonState: %1", (long)this.exitButtonState);
                }
            }
        }
    }

    public void setTextUpdate(boolean bl) {
        this.textUpdate = bl;
    }

    private void releasedChar(char c, boolean bl) {
        if (this.pinYinConversionActive && !bl && (this.currentCharacterSet & 1) != 0 && c != ' ') {
            this.spelledInPinYin.append(c);
            this.validPinYinChars = PinYinFreeTextConverter.getValidPinYinChars(this.spelledInPinYin);
            this.updateMatrix();
            this.insertChar(c, false);
            if (this.validPinYinChars.length() == 1 && !PinYinFreeTextConverter.isValidFullPinYin(this.spelledInPinYin)) {
                this.releasedChar(this.validPinYinChars.charAt(0), false);
            }
        } else {
            this.insertChar(c, this.textUpdate);
        }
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
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#longPressedControl control: %1 unknown", (long)n);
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
                this.shiftToggle();
                this.refreshView();
                break;
            }
            case 3: {
                this.pinYinCharSet();
                this.refreshView();
                break;
            }
            case 6: {
                this.exitPressed();
                break;
            }
            case 5: {
                this.charsetToggle();
                this.refreshView();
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
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#pressedControl control: %1 unknown", (long)n);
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
                this.releasedChar(' ', false);
                break;
            }
            case 2: {
                break;
            }
            case 6: {
                break;
            }
            case 5: {
                break;
            }
            case 1: {
                break;
            }
            case 0: {
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#releasedControl control: %1 unknown", (long)n);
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
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#fireTimer doesn't make sense to get repetition timer on character set - ignoring it");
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
                        if (this.model.getModelType() == 15) {
                            if (this.spelledInPinYin.length() > 0) {
                                this.switchToMode(1);
                                this.locked = 0;
                                break;
                            }
                            ((SpellerModelAsiaGUI)this.model).textChanged(this.enteredChars.toString(), "", '\u0000');
                            ((SpellerModelAsiaGUI)this.model).keyTyped();
                            break;
                        }
                        if (this.model.getModelType() == 7) {
                            ((MatchspellerModelGUI)this.model).keyTyped();
                        }
                    }
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#exitPressed unknown exit type: %1", (long)this.controlSet.getExitType());
                }
            }
        }
    }

    private void clearTextfield() {
        this.spelledInPinYin.delete(0, this.spelledInPinYin.length());
        this.enteredChars.delete(0, this.enteredChars.length());
        this.setTextFieldCursorPosition(0);
        this.resetCursorPosition(false);
        if (this.textUpdate) {
            this.updateModelText("", '\u0000');
        }
    }

    private void insertChar(char c, boolean bl) {
        this.enteredChars.insert(this.textFieldCursorPosition, c);
        this.setTextFieldCursorPosition(this.textFieldCursorPosition + 1);
        if (bl) {
            this.updateModelText(this.enteredChars.toString(), c);
        }
    }

    private void removeChar() {
        if (this.textFieldCursorPosition > 0) {
            if (this.spelledInPinYin.length() > 0) {
                this.spelledInPinYin.deleteCharAt(this.spelledInPinYin.length() - 1);
                this.validPinYinChars = PinYinFreeTextConverter.getValidPinYinChars(this.spelledInPinYin);
                updateMatrix();
            }
            this.enteredChars.deleteCharAt(this.textFieldCursorPosition - 1);
            setTextFieldCursorPosition(this.textFieldCursorPosition - 1);
            if (this.textFieldCursorPosition == 0) {
                resetCursorPosition(false);
            }
            if (this.textUpdate) {
                updateModelText(this.enteredChars.toString(), '\b');
            }
            if (this.spelledInPinYin.length() > 0 && this.validPinYinChars.length() == 1 && !PinYinFreeTextConverter.isValidFullPinYin(this.spelledInPinYin)) {
                removeChar();
            }
        }
    }

    private void updateModelText(String string, char c) {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 15: {
                    ((SpellerModelAsiaGUI)this.model).textChanged(string, "", c);
                    break;
                }
                case 7: {
                    ((MatchspellerModelGUI)this.model).textChanged(string, c);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#updateModelText unsupported model connected - modelType is: %1", (long)this.model.getModelType());
                }
            }
        }
    }

    private void resetCursorPosition(boolean bl) {
        this.oldCirclePosition = this.circlePosition;
        this.circlePosition = this.controlSet.getLength();
        this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, bl);
    }

    private void updateModelCommand(int n) {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 15: {
                    ((SpellerModelAsiaGUI)this.model).commandPressed(n);
                    break;
                }
                case 7: {
                    ((MatchspellerModelGUI)this.model).commandPressed(n);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#updateModelCommand unsupported model added - modelType is: %1", (long)this.model.getModelType());
                }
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
            case 0: {
                this.removeSpelledInPinYin();
                if ((this.currentCharacterMainSet & 6) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 8;
                    break;
                }
                if ((this.currentCharacterMainSet & 0xF8) != 0) {
                    if (this.charSetShifted) {
                        this.currentCharacterMainSet = this.currentCharacterSet = 2;
                        break;
                    }
                    this.currentCharacterMainSet = this.currentCharacterSet = 4;
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToogle (text speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 2;
                break;
            }
            case 4: 
            case 8: {
                if ((this.currentCharacterMainSet & 6) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 16;
                    break;
                }
                if ((this.currentCharacterMainSet & 0xF8) != 0) {
                    this.currentCharacterMainSet = this.currentCharacterSet = 2;
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToogle (phone speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 2;
                break;
            }
            case 3: {
                if ((this.currentCharacterMainSet & 2) != 0) {
                    if (this.characterSet.isMatchOnSet(8)) {
                        this.currentCharacterMainSet = this.currentCharacterSet = 8;
                        break;
                    }
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", 8L);
                    break;
                }
                if ((this.currentCharacterMainSet & 8) != 0) {
                    if (this.characterSet.isMatchOnSet(2)) {
                        this.currentCharacterMainSet = this.currentCharacterSet = 2;
                        break;
                    }
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", 2L);
                    break;
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToogle (match speller) invalid main set: %1", (long)this.currentCharacterMainSet);
                this.currentCharacterMainSet = this.currentCharacterSet = 2;
                break;
            }
            case 1: 
            case 2: 
            case 5: 
            case 6: 
            case 7: 
            case 9: 
            case 10: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToggle should be disabled for speller type: %1", (long)this.spellerType);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#charsetToggle unknown speller type: %1", (long)this.spellerType);
            }
        }
    }

    private void pinYinCharSet() {
        switch (this.spellerType) {
            case 0: {
                this.currentCharacterSet = 1;
                this.currentCharacterMainSet = 2;
                break;
            }
            case 3: {
                this.currentCharacterSet = 1;
                this.currentCharacterMainSet = 2;
                break;
            }
            case 1: 
            case 2: 
            case 4: 
            case 5: 
            case 6: 
            case 7: 
            case 8: 
            case 9: 
            case 10: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#pinYinCharSet switch should be disabled for speller type: %1", (long)this.spellerType);
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#pinYinCharSet unknown speller type: %1", (long)this.spellerType);
            }
        }
    }

    private void shiftToggle() {
        block0 : switch (this.spellerType) {
            case 0: {
                switch (this.currentCharacterSet) {
                    case 2: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 4;
                        this.charSetShifted = false;
                        break block0;
                    }
                    case 4: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 2;
                        this.charSetShifted = true;
                        break block0;
                    }
                    case 8: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 128;
                        break block0;
                    }
                    case 128: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 8;
                        break block0;
                    }
                    case 1: {
                        ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#shiftToggle shift toggle should be disabled in pinyin mode current charset: %1", (long)this.currentCharacterSet);
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#shiftToggle unknown current charset: %1 don't know what to shift.", (long)this.currentCharacterSet);
                break;
            }
            default: {
                switch (this.currentCharacterSet) {
                    case 2: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 4;
                        this.charSetShifted = false;
                        break block0;
                    }
                    case 4: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 2;
                        this.charSetShifted = true;
                        break block0;
                    }
                    case 8: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 16;
                        break block0;
                    }
                    case 16: {
                        this.currentCharacterMainSet = this.currentCharacterSet = 8;
                        break block0;
                    }
                    case 1: {
                        ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#shiftToggle shift toggle should be disabled in pinyin mode current charset: %1", (long)this.currentCharacterSet);
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#shiftToggle unknown current charset: %1 don't know what to shift.", (long)this.currentCharacterSet);
            }
        }
    }

    private void refreshView() {
        switch (this.spellerType) {
            case 0: {
                this.refreshViewTextSpeller();
                break;
            }
            case 1: {
                this.refreshViewPinSpeller();
                break;
            }
            case 2: {
                this.refreshViewPhoneSpeller();
                break;
            }
            case 3: 
            case 7: 
            case 10: {
                this.refreshViewMatchSpeller();
                break;
            }
            case 9: {
                this.refreshViewBluetoothSpeller();
                break;
            }
            case 8: {
                this.refreshViewImportSpeller();
                break;
            }
            case 5: {
                this.refreshViewIPSpeller();
                break;
            }
            case 6: {
                this.refreshViewPasswordSpeller();
                break;
            }
            case 4: {
                this.refreshViewDTMFSpeller();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#initialize: Unknown speller type: Type %1", (long)this.spellerType);
            }
        }
        this.spellerRenderer.refreshView(this.enteredChars.toString(), this.textFieldCursorPosition);
        this.ensureValidCirclePosition();
    }

    private void ensureValidCirclePosition() {
        int n = this.controlSet.getLength();
        if (this.circlePosition < n) {
            if (!this.controlSet.isPositionEnabled(this.circlePosition)) {
                this.incPosition(1);
                if (this.oldCirclePosition != this.circlePosition) {
                    this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
                }
            }
        } else if (this.circlePosition < n + this.characterSet.getLength()) {
            if (!this.characterSet.isPositionEnabled(this.circlePosition - n)) {
                int n2 = this.characterSet.getNearestCharacterPosition(this.circlePosition - n);
                if (n2 != -1) {
                    this.oldCirclePosition = this.circlePosition;
                    this.circlePosition = n2 + n;
                    this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
                } else {
                    if (this.controlSet.isEnabled(6)) {
                        n2 = this.controlSet.getPositionOfControl(6);
                    } else {
                        for (int i = 0; i < n; ++i) {
                            if (this.controlSet.isPositionEnabled(i)) {
                                n2 = i;
                                break;
                            }
                        }
                    }
                    if (n2 != -1) {
                        this.oldCirclePosition = this.circlePosition;
                        this.circlePosition = n2;
                        this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
                    }
                }
            }
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#ensureValidCirclePosition circle position: %1 out of range: %2", (long)this.circlePosition, (long)(n + this.characterSet.getLength()));
        }
    }

    private void refreshViewTextSpeller() {
        int n = this.spelledInPinYin.length();
        if ((this.currentCharacterSet & 1) != 0) {
            if (n == 0) {
                this.validPinYinChars = PinYinFreeTextConverter.getValidPinYinChars(this.spelledInPinYin);
                this.updateMatrix();
                this.controlSet.setExitType(0);
            } else {
                this.controlSet.setExitType(1);
            }
            this.characterSet.processPinYinMatching(this.validPinYinChars);
        }
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterMainSet);
        this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        if ((this.currentCharacterSet & 1) != 0) {
            this.controlSet.setEnabled(3, false);
            this.controlSet.setEnabled(2, false);
        } else {
            this.controlSet.setEnabled(3, true);
            this.controlSet.setEnabled(2, true);
        }
        int n2 = this.enteredChars.length();
        this.controlSet.setEnabled(6, n2 >= this.textFieldMinLength);
        this.controlSet.setEnabled(4, n2 < this.textFieldMaxLength && n == 0);
        if (n2 > 0 && n == 0) {
            this.controlSet.setEnabled(0, true);
            this.controlSet.setEnabled(1, true);
        } else {
            this.controlSet.setEnabled(0, false);
            this.controlSet.setEnabled(1, false);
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
            if ((this.currentCharacterSet & 1) != 0) {
                if ((this.currentCharacterMainSet & 6) != 0) {
                    this.controlSet.setEnabled(5, this.characterSet.isMatchOnSet(8));
                } else {
                    this.controlSet.setEnabled(5, this.characterSet.isMatchOnSet(2));
                }
                this.controlSet.setEnabled(3, false);
            } else if ((this.currentCharacterSet & 0xF8) != 0) {
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, this.characterSet.isMatchOnSet(1));
            } else {
                this.controlSet.setEnabled(5, false);
                this.controlSet.setEnabled(3, this.characterSet.isMatchOnSet(3));
            }
        }
        if (this.enteredChars.length() >= this.textFieldMaxLength) {
            this.characterSet.disableAll(true);
        }
    }

    private void refreshViewPhoneSpeller() {
        this.characterSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setCharSet(this.currentCharacterSet);
        this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        int n = this.enteredChars.length();
        this.controlSet.setEnabled(6, n >= this.textFieldMinLength);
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
        this.controlSet.setEnabled(7, this.textFieldCursorPosition > 0);
        this.controlSet.setEnabled(6, this.enteredChars.length() >= this.textFieldMinLength);
        this.checkDisableAll();
    }

    private void refreshViewPasswordSpeller() {
        this.refreshViewPinSpeller();
    }

    private void refreshViewBluetoothSpeller() {
        this.refreshViewPinSpeller();
    }

    private void refreshViewIPSpeller() {
        this.refreshViewPhoneSpeller();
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
            this.controlSet.setExitType(this.configuredExitType);
            if (this.configuredExitType != 0) {
                this.spellerRenderer.updatePreviewList(true);
            }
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
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerChina#setStatus status changed: %1 ", (long)n);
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
                ISpellerController.spellerLogCh.log(1000000, "SpellerControllerChina#setStatus unknown status: ", (long)n);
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
        if (this.matrixList != null) {
            this.matrixList.setOpacity(f);
        }
    }

    private void updateMatrix() {
        if (this.matrixList != null) {
            int n = 30;
            if (this.spellerMode == 1) {
                n = 3072;
            }
            if (this.spelledInPinYin.length() > 0) {
                this.matrixList.setVisible(true);
                char[] cArray = PinYinFreeTextConverter.getPossibleKanjis(this.spelledInPinYin, n);
                this.matrixList.setContent(cArray, PinYinFreeTextConverter.getNumberOfKanjs());
            } else {
                this.matrixList.setVisible(false);
            }
        } else {
            ISpellerController.spellerLogCh.log(10000, "SpellerRendererChinaEvolution#setPossibleKanjis matrixList is null - cannot render possible kanjis");
        }
    }

    public void setPreviewList(ListWidget listWidget) {
        this.previewList = listWidget;
    }

    private void resetPreviewListFocus() {
        this.focusedPreviewListRow = -1;
        this.previewList.setHighlighted(this.focusedPreviewListRow);
    }

    public void setMatrixList(MatrixWidget matrixWidget) {
        if (this.matrixList != null) {
            this.remove(this.matrixList);
        }
        this.matrixList = matrixWidget;
        this.add(this.matrixList);
    }

    private void resetMatrixFocus() {
        this.matrixList.resetFocus();
        this.focusOnMatrix = false;
    }

    private void switchToMode(final int spellerMode) {
        this.spellerMode = spellerMode;
        this.spellerRenderer.setSpellerMode(this.spellerMode);
        switch (this.spellerMode) {
            default: {
                ISpellerController.spellerLogCh.log(10000, "SpellerControllerChina#switchToMode unsupported mode: %1", this.spellerMode);
            }
            case 0: {
                if (this.matrixList != null) {
                    this.matrixList.setFormat(4, 7, 1);
                    this.updateMatrix();
                    this.resetMatrixFocus();
                    break;
                }
                break;
            }
            case 1: {
                if (this.matrixList != null) {
                    this.matrixList.setFormat(5, 8, 0);
                    this.matrixList.setFocused(true);
                    this.updateMatrix();
                    break;
                }
                break;
            }
        }
    }
}

