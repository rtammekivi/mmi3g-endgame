/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  de.audi.tghu.charset.NLSTranscoder
 */
package de.audi.tghu.hmi.view.asia;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.TimerSyncer;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.model.BufferedListModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.MatchspellerModelGUI;
import de.audi.atip.hmi.modelaccess.SpellerModelAsiaGUI;
import de.audi.atip.hmi.view.AbstractScreenFactory;
import de.audi.atip.i18n.I18NTarget;
import de.audi.atip.i18n.Language;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.charset.NLSTranscoder;
import de.audi.tghu.hmi.view.AbstractSpellerCharacterSet2;
import de.audi.tghu.hmi.view.AbstractWidget;
import de.audi.tghu.hmi.view.HMITerminalImpl;
import de.audi.tghu.hmi.view.ISpellerController;
import de.audi.tghu.hmi.view.ListWidget;
import de.audi.tghu.hmi.view.MenuWidget;
import de.audi.tghu.hmi.view.RedrawContext;
import de.audi.tghu.hmi.view.RomajiFreeTextConverter;
import de.audi.tghu.hmi.view.WidgetPersistenceManager;
import de.audi.tghu.hmi.view.WidgetStorageObject;
import de.audi.tghu.hmi.view.asia.ISpellerCharacterSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerControlSetJapan;
import de.audi.tghu.hmi.view.asia.ISpellerControllerJapan;
import de.audi.tghu.hmi.view.asia.ISpellerRendererJapan;
import de.audi.tghu.hmi.view.asia.WidgetStorageObjectSpellerJapan;
import de.audi.atip.statemachine.SMEvent;

public class SpellerControllerJapan
extends AbstractWidget
implements ISpellerControllerJapan,
TimerListener,
ListListener {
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
    private static final String allHiraganaChars = "\u3042\u3070\u3079\u3073\u307c\u3076\u3061\u3060\u3067\u3062\u3069\u3065\u3048\u3075\u304c\u3052\u304e\u3054\u3050\u306f\u3078\u3072\u307b\u3075\u3044\u3058\u304b\u3051\u304d\u3053\u304f\u3041\u3047\u3043\u3049\u3063\u3045\u3083\u3087\u3085\u307e\u3081\u307f\u3082\u3080\u306a\u306d\u306b\u3093\u306e\u306c\u304a\u3071\u307a\u3074\u307d\u3077\u3089\u308c\u308a\u308d\u308b\u3055\u305b\u3057\u3057\u305d\u3059\u305f\u3066\u3061\u3064\u3064\u3046\u308f\u3092\u3041\u3047\u3043\u3049\u3063\u3045\u3083\u3087\u3085\u3084\u3088\u3086\u3056\u305c\u3058\u305e\u305a";
    private static final String allKatakanaChars = "\u30a2\u30d0\u30d9\u30d3\u30dc\u30d6\u30c1\u30c0\u30c7\u30c2\u30c9\u30c5\u30a8\u30d5\u30ac\u30b2\u30ae\u30b4\u30b0\u30cf\u30d8\u30d2\u30db\u30d5\u30a4\u30b8\u30ab\u30b1\u30ad\u30b3\u30af\u30a1\u30a7\u30a3\u30a9\u30c3\u30a5\u30e3\u30e7\u30e5\u30de\u30e1\u30df\u30e2\u30e0\u30ca\u30cd\u30cb\u30f3\u30ce\u30cc\u30aa\u30d1\u30da\u30d4\u30dd\u30d7\u30e9\u30ec\u30ea\u30ed\u30eb\u30b5\u30bb\u30b7\u30b7\u30bd\u30b9\u30bf\u30c6\u30c1\u30c4\u30c4\u30a6\u30ef\u30f2\u30a1\u30a7\u30a3\u30a9\u30c3\u30a5\u30e3\u30e7\u30e5\u30e4\u30e8\u30e6\u30b6\u30bc\u30b8\u30be\u30ba";
    private static char[] charConversionArray = null;
    public static final int CONVERSION_MAX_CHAR = 12;
    protected Timer longPressTimer = null;
    private Timer repetitionTimer = null;
    private int locked = 0;
    private ISpellerRendererJapan spellerRenderer = null;
    private ISpellerCharacterSetJapan characterSet = null;
    private ISpellerControlSetJapan controlSet = null;
    private ListWidget previewList = null;
    private int focusedPreviewListRow = -1;
    private int pressedPosition = -1;
    private int spellerType = 0;
    private int textFieldCursorPosition = 0;
    private int textFieldMaxLength = 0;
    private int textFieldMinLength = 0;
    protected String validChars = "";
    protected String validRomajiChars = null;
    private int circlePosition = 8;
    private int oldCirclePosition = this.circlePosition;
    private int focusedSubElement = -1;
    private StringBuffer enteredChars = new StringBuffer();
    private boolean textUpdate = false;
    private boolean romajiSelected = false;
    private int currentCharacterSet = 1;
    private int deleteButtonState = -1;
    private int exitButtonState = -1;
    private static final int[] MATCH_SPELLER_HIRAGANA_SETS = new int[]{1, 4, 128};
    private static final int[] PHONE_SPELLER_MATCH_SETS = new int[]{256};
    private static final int[] MAP_CODE_SPELLER_MATCH_SETS = new int[]{512};
    private static final int[] ZIP_PHONE_CHOME_SPELLER_MATCH_SETS = new int[]{128};
    private int editMode = -1;
    private int configuredExitType = 0;
    private boolean connected = false;
    private int matchCount = 0;
    private StringBuffer spelledInRomajis = new StringBuffer((int)3);
    private char fullMatchedKana = (char)32;
    private String fullMatchedKanaSequence = null;
    private static final String[] freeTextRomajiConversionResult = new String[2];
    private StringBuffer phoneticBuffer = null;
    private static NLSTranscoder transcoder = null;
    private BufferedListModel kanjiConversionListModel = null;
    private static final int KANJI_CONV_RESULT_LIST_MAX_LENGTH = 100;
    private String[] kanjiStrings = null;
    private static boolean conversionModelInitialized = false;
    private StringBuffer spelledInConversionSource = new StringBuffer((int)12);
    private boolean kanjiConversionActive = false;
    private MenuWidget menu = null;
    private ListWidget fullScreenList = null;
    private int spellerMode = 0;
    private int conversionCharIndexStartGlobal = 0;
    private int conversionCharIndexEndGlobal = 0;
    private int conversionCharIndexStartLocal = 0;
    private int conversionCharIndexEndLocal = 0;
    private static final int CONV_TABLE_COL_HIRAGANA = 0;
    private static final int CONV_TABLE_COL_ROMAJI_FIRST_LETTER = 2;
    private static final char[][] ROMAJI_KANA_CONVERSION_TABLE = new char[][]{{'\u3042', '\u30a2', 'A', '\u0000', '\u0000'}, {'\u3070', '\u30d0', 'B', 'A', '\u0000'}, {'\u3079', '\u30d9', 'B', 'E', '\u0000'}, {'\u3073', '\u30d3', 'B', 'I', '\u0000'}, {'\u307c', '\u30dc', 'B', 'O', '\u0000'}, {'\u3076', '\u30d6', 'B', 'U', '\u0000'}, {'\u3061', '\u30c1', 'C', 'H', 'I'}, {'\u3060', '\u30c0', 'D', 'A', '\u0000'}, {'\u3067', '\u30c7', 'D', 'E', '\u0000'}, {'\u3062', '\u30c2', 'D', 'I', '\u0000'}, {'\u3069', '\u30c9', 'D', 'O', '\u0000'}, {'\u3065', '\u30c5', 'D', 'U', '\u0000'}, {'\u3048', '\u30a8', 'E', '\u0000', '\u0000'}, {'\u3075', '\u30d5', 'F', 'U', '\u0000'}, {'\u304c', '\u30ac', 'G', 'A', '\u0000'}, {'\u3052', '\u30b2', 'G', 'E', '\u0000'}, {'\u304e', '\u30ae', 'G', 'I', '\u0000'}, {'\u3054', '\u30b4', 'G', 'O', '\u0000'}, {'\u3050', '\u30b0', 'G', 'U', '\u0000'}, {'\u306f', '\u30cf', 'H', 'A', '\u0000'}, {'\u3078', '\u30d8', 'H', 'E', '\u0000'}, {'\u3072', '\u30d2', 'H', 'I', '\u0000'}, {'\u307b', '\u30db', 'H', 'O', '\u0000'}, {'\u3075', '\u30d5', 'H', 'U', '\u0000'}, {'\u3044', '\u30a4', 'I', '\u0000', '\u0000'}, {'\u3058', '\u30b8', 'J', 'I', '\u0000'}, {'\u304b', '\u30ab', 'K', 'A', '\u0000'}, {'\u3051', '\u30b1', 'K', 'E', '\u0000'}, {'\u304d', '\u30ad', 'K', 'I', '\u0000'}, {'\u3053', '\u30b3', 'K', 'O', '\u0000'}, {'\u304f', '\u30af', 'K', 'U', '\u0000'}, {'\u3041', '\u30a1', 'L', 'A', '\u0000'}, {'\u3047', '\u30a7', 'L', 'E', '\u0000'}, {'\u3043', '\u30a3', 'L', 'I', '\u0000'}, {'\u3049', '\u30a9', 'L', 'O', '\u0000'}, {'\u3063', '\u30c3', 'L', 'T', 'U'}, {'\u3045', '\u30a5', 'L', 'U', '\u0000'}, {'\u3083', '\u30e3', 'L', 'Y', 'A'}, {'\u3087', '\u30e7', 'L', 'Y', 'O'}, {'\u3085', '\u30e5', 'L', 'Y', 'U'}, {'\u307e', '\u30de', 'M', 'A', '\u0000'}, {'\u3081', '\u30e1', 'M', 'E', '\u0000'}, {'\u307f', '\u30df', 'M', 'I', '\u0000'}, {'\u3082', '\u30e2', 'M', 'O', '\u0000'}, {'\u3080', '\u30e0', 'M', 'U', '\u0000'}, {'\u306a', '\u30ca', 'N', 'A', '\u0000'}, {'\u306d', '\u30cd', 'N', 'E', '\u0000'}, {'\u306b', '\u30cb', 'N', 'I', '\u0000'}, {'\u3093', '\u30f3', 'N', 'N', '\u0000'}, {'\u306e', '\u30be', 'N', 'O', '\u0000'}, {'\u306c', '\u30bc', 'N', 'U', '\u0000'}, {'\u304a', '\u30aa', 'O', '\u0000', '\u0000'}, {'\u3071', '\u30d1', 'P', 'A', '\u0000'}, {'\u307a', '\u30da', 'P', 'E', '\u0000'}, {'\u3074', '\u30d4', 'P', 'I', '\u0000'}, {'\u307d', '\u30dd', 'P', 'O', '\u0000'}, {'\u3077', '\u30d7', 'P', 'U', '\u0000'}, {'\u3089', '\u30e9', 'R', 'A', '\u0000'}, {'\u308c', '\u30ec', 'R', 'E', '\u0000'}, {'\u308a', '\u30ea', 'R', 'I', '\u0000'}, {'\u308d', '\u30ed', 'R', 'O', '\u0000'}, {'\u308b', '\u30eb', 'R', 'U', '\u0000'}, {'\u3055', '\u30b5', 'S', 'A', '\u0000'}, {'\u305b', '\u30bb', 'S', 'E', '\u0000'}, {'\u3057', '\u30b7', 'S', 'H', 'I'}, {'\u3057', '\u30b7', 'S', 'I', '\u0000'}, {'\u305d', '\u30bd', 'S', 'O', '\u0000'}, {'\u3059', '\u30b9', 'S', 'U', '\u0000'}, {'\u305f', '\u30bf', 'T', 'A', '\u0000'}, {'\u3066', '\u30c6', 'T', 'E', '\u0000'}, {'\u3061', '\u30c1', 'T', 'I', '\u0000'}, {'\u3068', '\u30c8', 'T', 'O', '\u0000'}, {'\u3064', '\u30c4', 'T', 'S', 'U'}, {'\u3064', '\u30c4', 'T', 'U', '\u0000'}, {'\u3046', '\u30a6', 'U', '\u0000', '\u0000'}, {'\u308f', '\u30ef', 'W', 'A', '\u0000'}, {'\u3092', '\u30f2', 'W', 'O', '\u0000'}, {'\u3041', '\u30a1', 'X', 'A', '\u0000'}, {'\u3047', '\u30a7', 'X', 'E', '\u0000'}, {'\u3043', '\u30a3', 'X', 'I', '\u0000'}, {'\u3049', '\u30a9', 'X', 'O', '\u0000'}, {'\u3063', '\u30c3', 'X', 'T', 'U'}, {'\u3045', '\u30a5', 'X', 'U', '\u0000'}, {'\u3083', '\u30e3', 'X', 'Y', 'A'}, {'\u3087', '\u30e7', 'X', 'Y', 'O'}, {'\u3085', '\u30e5', 'X', 'Y', 'U'}, {'\u3084', '\u30e4', 'Y', 'A', '\u0000'}, {'\u3088', '\u30e8', 'Y', 'O', '\u0000'}, {'\u3086', '\u30e6', 'Y', 'U', '\u0000'}, {'\u3056', '\u30b6', 'Z', 'A', '\u0000'}, {'\u305c', '\u30bc', 'Z', 'E', '\u0000'}, {'\u3058', '\u30b8', 'Z', 'I', '\u0000'}, {'\u305e', '\u30be', 'Z', 'O', '\u0000'}, {'\u305a', '\u30ba', 'Z', 'U', '\u0000'}};

    public SpellerControllerJapan() {
    }

    public SpellerControllerJapan(int n) {
        this();
        this.spellerType = n;
    }

    public void setSpellerRenderer(ISpellerRendererJapan iSpellerRendererJapan) {
        if (this.spellerRenderer != null) {
            this.remove((AbstractWidget)((AbstractWidget)((Object)this.spellerRenderer)));
            this.controlSet = null;
            this.characterSet = null;
        }
        this.spellerRenderer = iSpellerRendererJapan;
        this.add((AbstractWidget)((AbstractWidget)((Object)this.spellerRenderer)));
    }

    public void connected(final HMITerminalImpl hmiTerminalImpl, final AbstractScreenFactory abstractScreenFactory, final boolean b) {
        initializeConversionModel();
        if (this.previewList != null) {
            this.spellerRenderer.setPreviewList(this.previewList);
        }
        super.connected(hmiTerminalImpl, abstractScreenFactory, b);
        this.initializeStructure();
        this.initializeEditMode();
        if (this.spellerType == 8 || this.spellerType == 7) {
            this.spellerRenderer.setShowSubChars(false);
        }
        else {
            this.spellerRenderer.setShowSubChars(true);
        }
        if (super.model != null) {
            int n = abstractScreenFactory.getLanguage();
            this.romajiSelected = this.isLanguageEnglish(n);
            switch (super.model.getModelType()) {
                case 15:
                    final SpellerModelAsiaGUI spellerModelAsiaGUI = (SpellerModelAsiaGUI)super.model;
                    this.textFieldMinLength = spellerModelAsiaGUI.getMinLength();
                    this.textFieldMaxLength = spellerModelAsiaGUI.getMaxLength();
                    this.phoneticBuffer = new StringBuffer(spellerModelAsiaGUI.getPhonetic());
                    this.spelledInConversionSource.delete(0, 0);
                    if (b) {
                        if (!spellerModelAsiaGUI.isEmpty()) {
                            this.circlePosition = this.controlSet.getPositionOfControl(3);
                            this.enteredChars.append(spellerModelAsiaGUI.getText());
                            this.setTextFieldCursorPosition(this.enteredChars.length());
                        }
                        else {
                            this.circlePosition = this.controlSet.getLength();
                        }
                        if (this.fullScreenList != null) {
                            this.fullScreenList.setVisible(false);
                        }
                        this.conversionCharIndexStartGlobal = this.conversionCharIndexEndGlobal = this.conversionCharIndexStartLocal = this.conversionCharIndexEndLocal = 0;
                        this.spellerRenderer.setSpellerMode(0);
                        this.spellerRenderer.updatePreviewList(false);
                        this.focusedSubElement = 0;
                        this.resetPreviewListFocus();
                        break;
                    }
                    this.restoreState();
                    this.spellerRenderer.updatePreviewList(false);
                    break;
                case 7:
                    final MatchspellerModelGUI matchspellerModelGUI = (MatchspellerModelGUI)super.model;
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
                        this.circlePosition = this.controlSet.getPositionOfControl(3);
                        this.enteredChars.append(matchspellerModelGUI.getText());
                        this.setTextFieldCursorPosition(this.enteredChars.length());
                    }
                    else {
                        this.circlePosition = this.controlSet.getLength();
                    }
                    this.focusedSubElement = 0;
                    break;
                default:
                    ISpellerController.spellerLogCh.log(10000, "SpellerControllerJapan#connected unsupported model connected - modelType is: %1", super.model.getModelType());
                    break;
            }
            this.characterSet.setLanguage(n);
            this.controlSet.setLanguage(n);
            this.setStatus(super.model.getStatus());
            this.initializeSpellerType();
            this.spellerRenderer.setPosition(this.oldCirclePosition, this.circlePosition, 0, false);
            this.spellerRenderer.setSubelementPosition(this.focusedSubElement);
            this.connected = true;
            if (this.fullScreenList != null) {
                this.fullScreenList.setVisible(this.spellerMode == 1);
            }
        }
    }

    private boolean isLanguageEnglish(int n) {
        Language language;
        if (0 <= n && n < I18NTarget.LANGUAGES.length && (language = I18NTarget.LANGUAGES[n]) != null) {
            return language.getCode() == "en_JP";
        }
        return false;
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
        this.spellerMode = 0;
        this.kanjiConversionActive = false;
        this.matchCount = 0;
        this.spelledInRomajis.delete(0, this.spelledInRomajis.length());
        this.spelledInConversionSource.delete(0, this.spelledInConversionSource.length());
        this.conversionCharIndexStartGlobal = this.conversionCharIndexEndGlobal = this.conversionCharIndexEndLocal = this.conversionCharIndexStartLocal = 0;
    }

    private static void initializeConversionModel() {
        if (!conversionModelInitialized) {
            HMIModel hMIModel = AbstractWidget.hmiService.getModel((int)302);
            if (hMIModel instanceof BufferedListModel) {
                BufferedListModel bufferedListModel = (BufferedListModel)hMIModel;
                bufferedListModel.setMaxColumns((int)1);
                bufferedListModel.setMaxRows((int)100);
                conversionModelInitialized = true;
            } else {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#initializeConversionModel kanjiConvModel has wrong class - BufferedListModel expected, but model has type %1", (Object)hMIModel.getClass());
            }
        }
    }

    private void initializeSpellerType() {
        switch (this.spellerType) {
            case 0: {
                this.currentCharacterSet = 1;
                this.controlSet.setEnabled((int)7, (boolean)true);
                this.controlSet.setEnabled((int)0, (boolean)true);
                this.characterSet.enableAll();
                this.validChars = allHiraganaChars;
                if ((this.currentCharacterSet & 0x30) != 0) {
                    this.validChars = allHiraganaChars;
                    this.getValidRomajiChars((String)allHiraganaChars, (String)"");
                }
                this.refreshView();
                break;
            }
            case 3: {
                this.controlSet.setEnabled((int)1, (boolean)false);
                this.controlSet.setEnabled((int)2, (boolean)false);
                this.controlSet.setEnabled((int)4, (boolean)false);
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setEnabled((int)8, (boolean)false);
                this.processMatchingNAV();
                this.refreshView();
                break;
            }
            case 4: {
                this.controlSet.setEnabled((int)1, (boolean)false);
                this.controlSet.setEnabled((int)2, (boolean)false);
                this.controlSet.setEnabled((int)4, (boolean)false);
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setEnabled((int)8, (boolean)false);
                this.processMatchingADB();
                this.refreshView();
                break;
            }
            case 5: {
                this.currentCharacterSet = 2;
                this.controlSet.setEnabled((int)7, (boolean)true);
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setEnabled((int)8, (boolean)false);
                this.characterSet.enableAll();
                this.validChars = allKatakanaChars;
                this.refreshView();
                break;
            }
            case 8: {
                this.currentCharacterSet = 128;
                this.controlSet.setEnabled((int)1, (boolean)false);
                this.controlSet.setEnabled((int)2, (boolean)false);
                this.controlSet.setEnabled((int)4, (boolean)false);
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setEnabled((int)8, (boolean)false);
                this.processMatchingMapCode();
                this.refreshView();
                break;
            }
            case 2: {
                this.currentCharacterSet = 256;
                this.controlSet.setEnabled((int)4, (boolean)false);
                this.controlSet.setEnabled((int)7, (boolean)false);
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setEnabled((int)8, (boolean)false);
                this.initializePhoneCharacterSet();
                break;
            }
            case 7: {
                this.currentCharacterSet = 128;
                this.controlSet.setEnabled((int)1, (boolean)false);
                this.controlSet.setEnabled((int)2, (boolean)false);
                this.controlSet.setEnabled((int)4, (boolean)false);
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setEnabled((int)8, (boolean)false);
                this.processMatchingZipPhoneChome();
                this.refreshView();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#initialize: Unknown speller type: Type %1", (long)((long)this.spellerType));
            }
        }
    }

    private void initializePhoneCharacterSet() {
        String string = "0123456789*#";
        if (((SpellerModelAsiaGUI)this.model).getCommandAvailable((int)0)) {
            string = string + '\ue200';
        }
        this.characterSet.processMatching((String)string, PHONE_SPELLER_MATCH_SETS);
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
        this.spelledInRomajis.delete((int)0, (int)this.spelledInRomajis.length());
        this.spelledInConversionSource.delete((int)0, (int)this.spelledInConversionSource.length());
    }

    private void storeState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObjectSpellerJapan widgetStorageObjectSpellerJapan = (WidgetStorageObjectSpellerJapan)widgetPersistenceManager.getStorageObject();
        if (widgetStorageObjectSpellerJapan == null) {
            widgetStorageObjectSpellerJapan = new WidgetStorageObjectSpellerJapan((String)this.enteredChars.toString(), (String)this.spelledInRomajis.toString(), (int)this.circlePosition, (int)this.focusedSubElement, (int)this.currentCharacterSet, (int)this.currentCharacterSet, (int)this.textFieldCursorPosition, (int)this.spellerMode, (boolean)this.kanjiConversionActive, (String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartGlobal, (int)this.conversionCharIndexStartLocal, (int)this.conversionCharIndexEndGlobal, (int)this.conversionCharIndexEndLocal);
        } else {
            widgetStorageObjectSpellerJapan.setValues((String)this.enteredChars.toString(), (String)this.spelledInRomajis.toString(), (int)this.circlePosition, (int)this.focusedSubElement, (int)this.currentCharacterSet, (int)this.currentCharacterSet, (int)this.textFieldCursorPosition, (int)this.spellerMode, (boolean)this.kanjiConversionActive, (String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartGlobal, (int)this.conversionCharIndexStartLocal, (int)this.conversionCharIndexEndGlobal, (int)this.conversionCharIndexEndLocal);
        }
        this.terminal.getWidgetPersistenceManager().store((WidgetStorageObject)widgetStorageObjectSpellerJapan);
    }

    private void restoreState() {
        WidgetPersistenceManager widgetPersistenceManager = this.terminal.getWidgetPersistenceManager();
        WidgetStorageObjectSpellerJapan widgetStorageObjectSpellerJapan = (WidgetStorageObjectSpellerJapan)widgetPersistenceManager.read();
        if (widgetStorageObjectSpellerJapan != null) {
            String string = widgetStorageObjectSpellerJapan.getString();
            if (string != null) {
                this.enteredChars.append((String)string);
                this.setTextFieldCursorPosition((int)this.enteredChars.length());
            }
            this.circlePosition = widgetStorageObjectSpellerJapan.getPosition();
            this.currentCharacterSet = widgetStorageObjectSpellerJapan.getCharacterSet();
            this.characterSet.setCharSet((int)this.currentCharacterSet);
            this.controlSet.setCharSet((int)widgetStorageObjectSpellerJapan.getControlSet());
            this.spellerMode = widgetStorageObjectSpellerJapan.getSpellerMode();
            this.spelledInRomajis.append((String)widgetStorageObjectSpellerJapan.getSpelledInRomaji());
            this.textFieldCursorPosition = widgetStorageObjectSpellerJapan.getTextfieldCursorPosition();
            this.kanjiConversionActive = widgetStorageObjectSpellerJapan.isKanjiConversionActive();
            this.spelledInConversionSource.append((String)widgetStorageObjectSpellerJapan.getSpelledInTextForConversion());
            this.focusedSubElement = widgetStorageObjectSpellerJapan.getSubPosition();
            this.conversionCharIndexStartGlobal = widgetStorageObjectSpellerJapan.getConversionCharIndexStartGlobal();
            this.conversionCharIndexStartLocal = widgetStorageObjectSpellerJapan.getConversionCharIndexStartLocal();
            this.conversionCharIndexEndGlobal = widgetStorageObjectSpellerJapan.getConversionCharIndexEndGlobal();
            this.conversionCharIndexEndLocal = widgetStorageObjectSpellerJapan.getConversionCharIndexEndLocal();
            this.kanjiConversion();
            this.switchToMode((int)this.spellerMode);
        } else {
            ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#restoreState trying to read persistence, but storage object is null");
        }
    }

    public void render(RedrawContext redrawContext) {
    }

    public void keyMoved(JoystickEvent joystickEvent) {
        block0 : switch (this.editMode) {
            case -1: 
            case 0: 
            default: {
                this.changeFocusedElement((JoystickEvent)joystickEvent);
                break;
            }
            case 1: {
                switch (joystickEvent.getDirection()) {
                    case 2: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionY((int)-1);
                        break block0;
                    }
                    case 4: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionX((int)1);
                        break block0;
                    }
                    case 6: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionY((int)1);
                        break block0;
                    }
                    case 8: {
                        joystickEvent.consume();
                        this.characterSet.setCharPositionX((int)-1);
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#keyMoved event is ignored, just north, east, south and west are valid directions for character position adjustment");
                break;
            }
            case 2: {
                switch (joystickEvent.getDirection()) {
                    case 4: {
                        joystickEvent.consume();
                        this.characterSet.setCharAngle((float)0.1f);
                        this.spellerRenderer.setPosition((int)this.circlePosition, (int)this.circlePosition, (int)0, (boolean)true);
                        break block0;
                    }
                    case 8: {
                        joystickEvent.consume();
                        this.characterSet.setCharAngle((float)-0.1f);
                        this.spellerRenderer.setPosition((int)this.circlePosition, (int)this.circlePosition, (int)1, (boolean)true);
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#keyMoved event is ignored, just east and west are valid directions for arrow angle adjustment");
            }
        }
    }

    private void changeFocusedElement(JoystickEvent joystickEvent) {
        if (this.spellerMode == 1) {
            switch (joystickEvent.getDirection()) {
                case 4: {
                    joystickEvent.consume();
                    this.resetPreviewListFocus();
                    this.incConversionString();
                    break;
                }
                case 8: {
                    joystickEvent.consume();
                    this.resetPreviewListFocus();
                    this.decConversionString();
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#changeFocusedElement event is ignored, direction: %1 is no valid direction in this mode", (long)((long)joystickEvent.getDirection()));
                    break;
                }
            }
        } else {
            switch (joystickEvent.getDirection()) {
                case 2: {
                    if (this.previewList != null) {
                        if (this.focusedPreviewListRow != -1) {
                            this.previewList.setHighlighted((int)(--this.focusedPreviewListRow));
                        }
                        joystickEvent.consume();
                    }
                    break;
                }
                case 6: {
                    if (this.previewList != null) {
                        if (this.previewList.isOnScreen() && this.focusedPreviewListRow < this.matchCount - 1) {
                            if (this.focusedPreviewListRow + 1 < this.previewList.getVisibleRowsPerPage()) {
                                this.previewList.setHighlighted((int)(++this.focusedPreviewListRow));
                            } else {
                                this.resetPreviewListFocus();
                                this.exitPressed();
                            }
                        }
                        joystickEvent.consume();
                    }
                    break;
                }
                case 4: {
                    joystickEvent.consume();
                    this.resetPreviewListFocus();
                    this.incSubelementPosition();
                    break;
                }
                case 8: {
                    joystickEvent.consume();
                    this.resetPreviewListFocus();
                    this.decSubelementPosition();
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#changeFocusedElement event is ignored, direction: %1 is no valid direction in this mode", (long)((long)joystickEvent.getDirection()));
                }
            }
        }
    }

    private void incSubelementPosition() {
        if (this.controlSet != null && this.characterSet != null) {
            final int length = this.controlSet.getLength();
            if (this.circlePosition >= length) {
                final int n = this.circlePosition - length;
                for (int subelementLength = this.characterSet.getSubelementLength(n), i = 0; i < subelementLength; ++i) {
                    final int focusedSubElement = (this.focusedSubElement + i + 1) % subelementLength;
                    if (this.characterSet.isSubelementEnabled(n, focusedSubElement)) {
                        this.focusedSubElement = focusedSubElement;
                        break;
                    }
                }
                this.spellerRenderer.setSubelementPosition(this.focusedSubElement);
            }
        }
    }

    private void decSubelementPosition() {
        if (this.controlSet != null && this.characterSet != null) {
            final int length = this.controlSet.getLength();
            if (this.circlePosition >= length) {
                final int n = this.circlePosition - length;
                for (int subelementLength = this.characterSet.getSubelementLength(n), i = 0; i < subelementLength; ++i) {
                    int focusedSubElement = this.focusedSubElement - i - 1;
                    if (focusedSubElement < 0) {
                        focusedSubElement += subelementLength;
                    }
                    if (this.characterSet.isSubelementEnabled(n, focusedSubElement)) {
                        this.focusedSubElement = focusedSubElement;
                        break;
                    }
                }
                this.spellerRenderer.setSubelementPosition(this.focusedSubElement);
            }
        }
    }

    private void incConversionString() {
        if (this.conversionCharIndexEndLocal < this.spelledInConversionSource.length() && this.conversionCharIndexEndLocal < 12) {
            ++this.conversionCharIndexEndLocal;
            this.kanjiConversion();
        }
    }

    private void decConversionString() {
        if (this.conversionCharIndexEndLocal > this.conversionCharIndexStartLocal + 1) {
            --this.conversionCharIndexEndLocal;
            this.kanjiConversion();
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
                                break;
                            }
                            this.pressedPosition = this.circlePosition;
                            if (this.circlePosition < this.controlSet.getLength()) {
                                this.pressedControl((int)this.controlSet.getControlType((int)this.circlePosition), (boolean)true);
                                break;
                            }
                            if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength()) {
                                this.getLongPressTimer().restart();
                                break;
                            }
                            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#keyPressed invalid circle position: %1", (long)((long)this.circlePosition));
                            break;
                        }
                        this.previewList.keyPressed((KeyEvent)keyEvent, (int)this.focusedPreviewListRow);
                        break;
                    }
                    if (n == 15) {
                        if (this.focusedPreviewListRow != -1) {
                            keyEvent.consume();
                            this.resetPreviewListFocus();
                            break;
                        }
                        if (!(this.enteredChars.length() <= 0)) {
                            this.clearTextfield();
                            this.refreshView();
                        }
                    }
                    break;
                }
                case 1: {
                    if (n == 17) {
                        ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#keyPressed enter pressed spellerMode: %1 switch to spellerMode: %2", (long)((long)this.spellerMode), (long)((long)this.spellerMode));
                        if (this.menu != null) {
                            this.menu.keyPressed((KeyEvent)keyEvent);
                        }
                        keyEvent.consume();
                        if (this.conversionCharIndexEndGlobal - this.conversionCharIndexStartGlobal > 0) {
                            this.kanjiConversion();
                            break;
                        }
                        this.returnToSpellerMode();
                        break;
                    }
                    if (n == 15) {
                        keyEvent.consume();
                        ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#keyPressed HK_RETURN pressed spellerMode: %1 switch to spellerMode: %2", (long)((long)this.spellerMode), (long)0L);
                        this.textFieldCursorPosition = this.conversionCharIndexEndGlobal;
                        this.setTextFieldCursorPosition((int)this.textFieldCursorPosition);
                        this.returnToSpellerMode();
                    }
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#keyPressed unknown speller mode: %1", (long)((long)this.spellerMode));
                }
            }
        }
    }

    private void initializeEditMode() {
        if (System.getProperty((String)"SpellerEditMode") != null) {
            this.editMode = 0;
            AbstractSpellerCharacterSet2.charSetCacheActive = false;
        }
    }

    private void handleEditModeIncMenuEnter() {
        if (this.circlePosition < this.controlSet.getLength()) {
            this.editMode = 0;
            this.spellerRenderer.setPosition((int)this.circlePosition, (int)this.circlePosition, (int)0, (boolean)false);
            this.characterSet.storeCharSet();
            this.pressedControl((int)this.controlSet.getControlType((int)this.circlePosition), (boolean)true);
        } else {
            this.editMode = ++this.editMode % 3;
            this.spellerRenderer.setPosition((int)this.circlePosition, (int)this.circlePosition, (int)0, (boolean)false);
            if (this.editMode == 0) {
                this.characterSet.storeCharSet();
            }
        }
    }

    private void returnToSpellerMode() {
        this.textFieldCursorPosition = this.conversionCharIndexEndGlobal;
        this.setTextFieldCursorPosition((int)this.textFieldCursorPosition);
        String string = this.spelledInConversionSource.toString();
        this.spelledInConversionSource.delete((int)0, (int)string.length());
        this.spelledInConversionSource.append((String)string.substring((int)this.conversionCharIndexStartLocal));
        this.spellerRenderer.setConversionGroup((String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartGlobal, (int)this.conversionCharIndexEndGlobal);
        this.conversionCharIndexStartLocal = 0;
        this.switchToMode((int)0);
        this.refreshView();
        this.kanjiConversion();
    }

    public void keyReleased(KeyEvent keyEvent) {
        if (keyEvent.getKeyCode() == 17) {
            this.getLongPressTimer().cancel();
            if (this.locked == 0) {
                if (this.focusedPreviewListRow == -1) {
                    if (this.pressedPosition == this.circlePosition) {
                        keyEvent.consume();
                        if (this.circlePosition < this.controlSet.getLength()) {
                            this.releasedControl((int)this.controlSet.getControlType((int)this.circlePosition));
                        } else if (this.circlePosition < this.controlSet.getLength() + this.characterSet.getLength()) {
                            int n = this.characterSet.keyReleased((int)(this.circlePosition - this.controlSet.getLength()));
                            if (n < 8) {
                                this.updateModelCommand((int)n);
                            } else {
                                this.releasedChar((char)((char)n));
                            }
                        } else {
                            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerEuropre#keyReleased invalid circle position: %1", (long)((long)this.circlePosition));
                        }
                    }
                    this.pressedPosition = -1;
                } else {
                    this.previewList.keyReleased((KeyEvent)keyEvent, (int)this.focusedPreviewListRow);
                }
            }
        }
    }

    public void keyTurned(WheelButtonEvent wheelButtonEvent) {
        if (this.locked == 0) {
            this.resetPreviewListFocus();
            int n = wheelButtonEvent.getDirection();
            int n2 = wheelButtonEvent.getClickCount();
            if (this.spellerMode == 1) {
                if (this.menu != null) {
                    this.menu.keyTurned((WheelButtonEvent)wheelButtonEvent);
                }
            } else if (this.controlSet.getLength() > 0) {
                if (n == 0) {
                    this.incCirclePosition((int)n2);
                } else if (n == 1) {
                    this.decCirclePosition((int)n2);
                }
                if (this.oldCirclePosition != this.circlePosition) {
                    this.spellerRenderer.setPosition((int)this.oldCirclePosition, (int)this.circlePosition, (int)n, (boolean)true);
                    this.updateFocusedSubelement();
                }
            }
        }
        wheelButtonEvent.consume();
    }

    private void incCirclePosition(int n) {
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

    private void decCirclePosition(int n) {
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
                    if (this.controlSet.isPositionEnabled((int)(n2 - 1))) {
                        --n;
                        n6 = 0;
                    }
                } else if (n2 - 1 - n3 < 0) {
                    if (this.controlSet.isPositionEnabled((int)(n3 - 1))) {
                        --n;
                        n6 = 0;
                    }
                } else if (this.characterSet.isPositionEnabled((int)(n2 - 1 - n3))) {
                    --n;
                    n6 = 0;
                }
                ++n6;
                --n2;
            }
            this.circlePosition = n2;
        }
    }

    private void updateFocusedSubelement() {
        final int length = this.controlSet.getLength();
        this.focusedSubElement = -1;
        if (this.circlePosition >= length) {
            final int n = this.circlePosition - length;
            for (int subelementLength = this.characterSet.getSubelementLength(n), i = 0; i < subelementLength; ++i) {
                if (this.characterSet.isSubelementEnabled(n, i)) {
                    this.focusedSubElement = i;
                    break;
                }
            }
        }
        this.spellerRenderer.setSubelementPosition(this.focusedSubElement);
    }

    public void setExitType(int n) {
        this.configuredExitType = n;
        if (this.connected) {
            this.refreshView();
        }
    }

    public void processModelUpdateEvent(ModelUpdateEvent modelUpdateEvent) {
        AbstractWidget.logChannelEvent.log((int)10000000, (String)"SpellerControllerJapan#processModelUpdateEvent modelType: %1 ", (long)((long)modelUpdateEvent.getModelType()));
        if (this.model == null) {
            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#processModelUpdateEvent event received but model is null - ignoring event");
            return;
        }
        switch (modelUpdateEvent.getUpdateType()) {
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
                this.checkCompletion();
                break;
            }
            case 6: {
                this.updateMatchCount();
                break;
            }
            case 2: {
                this.setStatus((int)modelUpdateEvent.getClientData1());
                if (!(this.locked != 0 || !this.isMatchSpeller())) {
                    this.processMatching();
                    this.refreshView();
                }
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#processModelUpdateEvent: unknown updateType: %1 ", (long)((long)modelUpdateEvent.getModelType()));
            }
        }
    }

    private void processMatching() {
        switch (this.spellerType) {
            case 3: {
                this.processMatchingNAV();
                break;
            }
            case 4: {
                this.processMatchingADB();
                break;
            }
            case 8: {
                this.processMatchingMapCode();
                break;
            }
            case 7: {
                this.processMatchingZipPhoneChome();
                break;
            }
            default:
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
            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#updateText wrong model type connected: %1", (Object)this.model);
        }
        this.enteredChars.delete((int)0, (int)this.enteredChars.length());
        this.enteredChars.append((String)string);
        this.setTextFieldCursorPosition((int)string.length());
    }

    private void updateValidChars() {
        block0 : switch (this.model.getModelType()) {
            case 7: {
                this.validChars = ((MatchspellerModelGUI)this.model).getValidChars();
                if (this.validChars.indexOf((int)223) != -1) {
                    if (this.validChars.indexOf((int)83) != -1 || this.validChars.indexOf((int)115) != -1) {
                        this.validChars = this.validChars.toUpperCase() + '\u00df';
                    } else {
                        StringBuffer stringBuffer = new StringBuffer((String)this.validChars);
                        this.validChars = this.validChars.toUpperCase();
                        stringBuffer = stringBuffer.replace((int)this.validChars.indexOf((int)83), (int)this.validChars.lastIndexOf((int)83), (String)"\u00df");
                        this.validChars = stringBuffer.toString();
                    }
                } else {
                    this.validChars = this.validChars.toUpperCase();
                }
                if (this.spellerType == 4) {
                    this.validChars = RomajiFreeTextConverter.convertString((int)3, (int)1, (String)this.validChars);
                } else if (this.spellerType == 3) {
                    this.validChars = RomajiFreeTextConverter.addPronunciationElementCharacters((String)this.validChars);
                }
                ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#updateValidChars $%1$", (Object)this.validChars);
                break;
            }
            case 15: {
                switch (this.spellerType) {
                    case 2: {
                        this.initializePhoneCharacterSet();
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#updateValidChars received, speller model connected, spellerType: %1 ignoring event", (long)((long)this.spellerType));
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#updateValidCharacters called by wrong model. Model has type: %1", (long)((long)this.model.getModelType()));
            }
        }
    }

    private void checkCompletion() {
        if (this.model.getModelType() == 7) {
            String string = ((MatchspellerModelGUI)this.model).getCompletionText();
            if (((MatchspellerModelGUI)this.model).isFullMatch()) {
                string = "";
            }
            this.spellerRenderer.setPossibleCompletion((String)string);
        }
    }

    private void checkDeleteButtonState() {
        if (this.model.getModelType() == 7 && this.controlSet != null) {
            this.deleteButtonState = ((MatchspellerModelGUI)this.model).getDeleteButtonState();
            switch (this.deleteButtonState) {
                case -1: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkDeleteButtonState deleteButtonState is default, delete button is controlled by Speller internally.");
                    break;
                }
                case 1: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkDeleteButtonState deleteButtonState is BUTTON_ON ");
                    this.controlSet.setEnabled((int)6, (boolean)true);
                    break;
                }
                case 0: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkDeleteButtonState deleteButtonState is BUTTON_OFF");
                    this.controlSet.setEnabled((int)6, (boolean)false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#checkDeleteButtonState unknown deleteButtonState: %1", (long)((long)this.deleteButtonState));
                }
            }
        }
    }

    private void checkExitButtonState() {
        if (this.model.getModelType() == 7 && this.controlSet != null) {
            this.exitButtonState = ((MatchspellerModelGUI)this.model).getExitButtonState();
            switch (this.exitButtonState) {
                case -1: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkExitButtonState exitButtonState is default, exit button is controlled by Speller internally.");
                    break;
                }
                case 1: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkExitButtonState exitButtonState is BUTTON_ON");
                    this.controlSet.setEnabled((int)3, (boolean)true);
                    break;
                }
                case 0: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkExitButtonState exitButtonState is BUTTON_OFF");
                    this.controlSet.setEnabled((int)3, (boolean)false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#checkExitButtonState unknown exitButtonState: %1", (long)((long)this.exitButtonState));
                }
            }
        }
    }

    private boolean isMatchSpeller() {
        return this.spellerType == 3 || this.spellerType == 4 || this.spellerType == 8 || this.spellerType == 7;
    }

    private void processMatchingNAV() {
        this.characterSet.processMatching((String)this.validChars, MATCH_SPELLER_HIRAGANA_SETS);
        this.validRomajiChars = this.getValidRomajiChars((String)this.validChars, (String)"");
        if (this.validRomajiChars != null) {
            this.characterSet.processRomajiMatching((String)this.validRomajiChars);
        }
        if (this.romajiSelected && this.characterSet.isMatchOnSet((int)48)) {
            this.currentCharacterSet = 16;
        } else if (this.characterSet.isMatchOnSet((int)1)) {
            this.currentCharacterSet = 1;
        } else if (this.characterSet.isMatchOnSet((int)4)) {
            this.currentCharacterSet = 4;
        } else if (this.characterSet.isMatchOnSet((int)64)) {
            this.currentCharacterSet = 64;
        } else if (this.characterSet.isMatchOnSet((int)128)) {
            this.currentCharacterSet = 128;
        } else {
            ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#processMatchingNAV no match found - don't change set");
        }
    }

    private void processMatchingADB() {
        this.characterSet.processMatching((String)this.validChars, MATCH_SPELLER_HIRAGANA_SETS);
        if (this.characterSet.isMatchOnSet((int)1)) {
            this.currentCharacterSet = 1;
        } else if (this.characterSet.isMatchOnSet((int)4)) {
            this.currentCharacterSet = 4;
        } else if (this.characterSet.isMatchOnSet((int)64)) {
            this.currentCharacterSet = 64;
        } else if (this.characterSet.isMatchOnSet((int)128)) {
            this.currentCharacterSet = 128;
        } else {
            ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#processMatchingADB no match found - don't change set");
        }
    }

    private void processMatchingMapCode() {
        this.characterSet.processMatching((String)this.validChars, MAP_CODE_SPELLER_MATCH_SETS);
        this.currentCharacterSet = 512;
    }

    private void processMatchingZipPhoneChome() {
        this.characterSet.processMatching((String)this.validChars, ZIP_PHONE_CHOME_SPELLER_MATCH_SETS);
        this.currentCharacterSet = 128;
    }

    private void updateMatchCount() {
        if (this.model.getModelType() == 7) {
            MatchspellerModelGUI matchspellerModelGUI = (MatchspellerModelGUI)this.model;
            this.matchCount = matchspellerModelGUI.getMatchCount();
            if (this.matchCount == 1) {
                this.controlSet.setExitType((int)0);
            } else {
                this.controlSet.setExitType((int)1);
            }
            this.spellerRenderer.setMatchCount((int)this.matchCount);
            this.checkMatchCountVisibility((int)this.matchCount);
            this.spellerRenderer.updatePreviewList((boolean)true);
        } else {
            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#updateMatchCount called by wrong model. Model has type: %1", (long)((long)this.model.getModelType()));
        }
    }

    private void checkMatchCountVisibility(int n) {
        if (this.model.getModelType() == 7 && this.spellerRenderer != null) {
            int n2 = ((MatchspellerModelGUI)this.model).getMatchCountVisibility();
            switch (n2) {
                case -1: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkMatchCountVisibility button behavior BUTTON_DEFAULT matchcount visibile: %1", (n > 0));
                    this.spellerRenderer.setMatchCountVisible((n > 0));
                    break;
                }
                case 1: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkMatchCountVisibility BUTTON_ON matchcount visibile: true");
                    this.spellerRenderer.setMatchCountVisible((boolean)true);
                    break;
                }
                case 0: {
                    ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#checkMatchCountVisibility BUTTON_OFF matchcount visibile: false");
                    this.spellerRenderer.setMatchCountVisible((boolean)false);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#checkMatchCountVisibility unknown exitButtonState: %1", (long)((long)this.exitButtonState));
                }
            }
        }
    }

    public void setTextUpdate(boolean bl) {
        this.textUpdate = bl;
    }

    private void releasedChar(char c) {
        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerJapan#releaseChar currentCharacterSet: %1, character: %2", (long)this.currentCharacterSet, (long)c);
        if ((this.currentCharacterSet & 0x30) != 0 && c != ' ') {
            this.spelledInRomajis.append(c);
            this.validRomajiChars = this.getValidRomajiChars(this.validChars, this.spelledInRomajis.toString());
            if (this.fullMatchedKana != ' ' || this.fullMatchedKanaSequence != null) {
                this.enteredChars.insert(this.textFieldCursorPosition, c);
                this.setTextFieldCursorPosition(this.textFieldCursorPosition + 1);
                this.removeSpelledInRomajis();
                if (this.fullMatchedKana != ' ') {
                    char c2 = RomajiFreeTextConverter.getBaseCharacter(c);
                    this.adjustPhoneticBuffer(c2);
                    if (c2 != c) {
                        c2 = RomajiFreeTextConverter.getPronunciationElement(c);
                        this.adjustPhoneticBuffer(c2);
                    }
                    this.insertChar(this.fullMatchedKana);
                } else if (this.fullMatchedKanaSequence != null) {
                    int n = this.fullMatchedKanaSequence.length();
                    for (int i = 0; i < n; ++i) {
                        char c3 = this.fullMatchedKanaSequence.charAt(i);
                        char c4 = RomajiFreeTextConverter.getBaseCharacter(c3);
                        this.adjustPhoneticBuffer(c4);
                        if (c4 != c3) {
                            c4 = RomajiFreeTextConverter.getPronunciationElement(c3);
                            this.adjustPhoneticBuffer(c4);
                        }
                        this.insertChar(c3);
                    }
                }
            } else {
                this.enteredChars.insert(this.textFieldCursorPosition, c);
                this.setTextFieldCursorPosition(this.textFieldCursorPosition + 1);
            }
        } else if ((this.currentCharacterSet & 3) != 0) {
            if (SpellerControllerJapan.isPronunciationElement(c)) {
                switch (this.spellerType) {
                    case 3: 
                    case 4: 
                    case 5: {
                        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerJapan#releaseChar spellerType: %1 - base character and pronunciation element are NOT combined", (long)this.spellerType);
                        break;
                    }
                    case 0: {
                        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerJapan#releaseChar spellerType: %1 - base character and pronunciation element are combined", (long)this.spellerType);
                        char c5 = RomajiFreeTextConverter.getHWKatakana(c);
                        if (c5 != c) {
                            this.phoneticBuffer.append(c5);
                        }
                        c = this.combinePronunciationElement(c);
                        break;
                    }
                    default: {
                        ISpellerController.spellerLogCh.log(10000000, "SpellerControllerJapan#releaseChar spellerType: %1 - base character and pronunciation element are combined", (long)this.spellerType);
                        c = this.combinePronunciationElement(c);
                        break;
                    }
                }
            } else {
                this.adjustPhoneticBuffer(c);
            }
            this.insertChar(c);
        } else {
            this.adjustPhoneticBuffer(c);
            this.insertChar(c);
        }
        if (this.isMatchSpeller()) {
            if (this.spelledInRomajis.length() > 0) {
                this.characterSet.processRomajiMatching(this.validRomajiChars);
                this.refreshView();
            } else {
                this.locked = 1;
            }
        } else {
            this.refreshView();
        }
    }

    private void adjustPhoneticBuffer(char c) {
        if (this.spellerType == 0) {
            char c2 = RomajiFreeTextConverter.getHWKatakana((char)c);
            if (c2 != c) {
                this.phoneticBuffer.append((char)c2);
            } else if ('A' <= c && c <= 'Z' || 'a' <= c && c <= 'z' || '0' <= c && c <= '9') {
                this.phoneticBuffer.append((char)c);
            } else {
                ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#adjustPhoneticBuffer character: %1 is not added to the phonetic field buffer only hw-katakana and alpha numeric are valid", (char)c);
            }
        }
    }

    private void removeIncompleteSpelledInFragmentsForMatchspeller() {
        int n = this.removeSpelledInRomajis();
        if (n > 0) {
            this.processMatching();
        }
    }

    private void removeIncompleteSpelledInFragments() {
        this.removeSpelledInRomajis();
        this.abortKanjiConversion();
    }

    private int removeSpelledInRomajis() {
        int n = this.spelledInRomajis.length();
        if (n > 0) {
            int n2 = this.textFieldCursorPosition - n;
            this.enteredChars.delete((int)n2, (int)this.textFieldCursorPosition);
            this.spelledInRomajis.delete((int)0, (int)n);
            this.textFieldCursorPosition = n2;
        }
        return n;
    }

    private void longPressedControl(int n) {
        switch (n) {
            case 6: {
                this.clearTextfield();
                this.refreshView();
                break;
            }
            case 5: {
                this.pressedControl((int)3, (boolean)false);
                break;
            }
            case 2: {
                this.incTextFieldCursorPosition();
                this.getRepetitionTimer().restart();
                this.refreshView();
                break;
            }
            case 1: {
                this.decTextFieldCursorPosition();
                this.getRepetitionTimer().restart();
                this.refreshView();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#longPressedControl control: %1 unknown", (long)((long)n));
            }
        }
    }

    private void pressedControl(int n, boolean bl) {
        switch (n) {
            case 6: {
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 5: {
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 4: {
                this.shiftToggle();
                this.refreshView();
                break;
            }
            case 0: {
                this.hiKaRoToggle();
                this.refreshView();
                break;
            }
            case 3: {
                this.exitPressed();
                break;
            }
            case 7: {
                this.charsetToggle();
                this.refreshView();
                break;
            }
            case 2: {
                this.incTextFieldCursorPosition();
                this.refreshView();
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 1: {
                this.decTextFieldCursorPosition();
                this.refreshView();
                if (bl) {
                    this.getLongPressTimer().restart();
                }
                break;
            }
            case 8: {
                this.switchToKanjiConv();
                this.refreshView();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#pressedControl control: %1 unknown", (long)((long)n));
            }
        }
    }

    private void switchToKanjiConv() {
        this.removeIncompleteSpelledInFragments();
        this.currentCharacterSet = 1;
        this.conversionCharIndexStartGlobal = this.conversionCharIndexEndGlobal = this.textFieldCursorPosition;
        this.conversionCharIndexEndLocal = this.conversionCharIndexStartLocal = 0;
        this.kanjiConversionActive = true;
    }

    private void abortKanjiConversion() {
        if (this.kanjiConversionActive) {
            int n = this.spelledInConversionSource.length();
            int n2 = this.textFieldCursorPosition - n;
            this.enteredChars.delete((int)n2, (int)this.textFieldCursorPosition);
            this.spelledInConversionSource.delete((int)0, (int)n);
            this.textFieldCursorPosition = n2;
            this.conversionCharIndexStartGlobal = this.conversionCharIndexEndGlobal = this.textFieldCursorPosition;
            this.conversionCharIndexEndLocal = this.conversionCharIndexStartLocal = 0;
            this.kanjiConversionActive = false;
            this.controlSet.setEnabled((int)8, (boolean)true);
            this.spellerRenderer.updatePreviewList((boolean)false);
        }
    }

    public boolean isKanjiConversionActive() {
        return this.kanjiConversionActive;
    }

    private void releasedControl(int n) {
        switch (n) {
            case 6: {
                this.removeChar();
                this.refreshView();
                break;
            }
            case 5: {
                this.releasedChar((char)' ');
                break;
            }
            case 4: {
                break;
            }
            case 0: {
                break;
            }
            case 3: {
                break;
            }
            case 7: {
                break;
            }
            case 2: {
                break;
            }
            case 1: {
                break;
            }
            case 8: {
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#releasedControl control: %1 unknown", (long)((long)n));
            }
        }
    }

    private Timer getLongPressTimer() {
        if (this.longPressTimer == null) {
            this.longPressTimer = new Timer((long)600L, (boolean)true, (TimerListener)new TimerSyncer((TimerListener)this));
        }
        return this.longPressTimer;
    }

    private Timer getRepetitionTimer() {
        if (this.repetitionTimer == null) {
            this.repetitionTimer = new Timer((long)350L, (boolean)true, (TimerListener)new TimerSyncer((TimerListener)this));
        }
        return this.repetitionTimer;
    }

    public void fireTimer(Timer timer) {
        if (timer == this.longPressTimer) {
            if (this.pressedPosition == this.circlePosition) {
                if (0 <= this.pressedPosition && this.pressedPosition < this.controlSet.getLength()) {
                    this.longPressedControl((int)this.controlSet.getControlType((int)this.pressedPosition));
                } else if (this.pressedPosition >= this.controlSet.getLength()) {
                    this.pressedControl((int)3, (boolean)false);
                }
                this.triggerRepaint();
            }
        } else if (timer == this.repetitionTimer && this.pressedPosition == this.circlePosition) {
            if (0 <= this.pressedPosition && this.pressedPosition < this.controlSet.getLength()) {
                this.pressedControl((int)this.controlSet.getControlType((int)this.pressedPosition), (boolean)false);
                if (this.pressedPosition == this.controlSet.getPositionOfControl((int)1) && this.textFieldCursorPosition > 0 || this.pressedPosition == this.controlSet.getPositionOfControl((int)2) && this.textFieldCursorPosition < this.enteredChars.length()) {
                    this.getRepetitionTimer().restart();
                }
            } else {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#fireTimer doesn't make sense to get repetition timer on character set - ignoring it");
            }
            this.triggerRepaint();
        }
    }

    public void cancelTimer(Timer timer) {
    }

    private void exitPressed() {
        if (this.controlSet.isEnabled((int)3)) {
            switch (this.controlSet.getExitType()) {
                case 0: 
                case 1: 
                case 2: 
                case 4: {
                    this.locked = 1;
                    if (this.model != null) {
                        if (this.model.getModelType() == 15) {
                            if (this.spelledInConversionSource.length() > 0) {
                                this.switchToMode((int)1);
                                this.locked = 0;
                                break;
                            }
                            ((SpellerModelAsiaGUI)this.model).textChanged((String)this.enteredChars.toString(), (String)this.phoneticBuffer.toString(), (char)'\u0000');
                            ((SpellerModelAsiaGUI)this.model).keyTyped();
                            break;
                        }
                        if (this.model.getModelType() == 7) {
                            ((MatchspellerModelGUI)this.model).keyTyped();
                            break;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#exitPressed unsupported model connected - modelType is: %1", (long)((long)this.model.getModelType()));
                    }
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#exitPressed unknown exit type: %1", (long)((long)this.controlSet.getExitType()));
                }
            }
        }
    }

    private void clearTextfield() {
        this.spelledInRomajis.delete((int)0, (int)this.spelledInRomajis.length());
        this.enteredChars.delete((int)0, (int)this.enteredChars.length());
        this.setTextFieldCursorPosition((int)0);
        this.resetCursorPosition((boolean)false);
        if (this.textUpdate) {
            this.updateModelText((String)"", (char)'\u0000');
        }
    }

    private void insertChar(char c) {
        switch (this.spellerType) {
            case 4: 
            case 5: {
                c = RomajiFreeTextConverter.getHWKatakana(c);
                break;
            }
            default:
        }
        if (this.kanjiConversionActive && this.spelledInRomajis.length() == 0) {
            if (this.spelledInConversionSource.length() == 0) {
                this.conversionCharIndexStartGlobal = this.conversionCharIndexEndGlobal = this.textFieldCursorPosition;
            }
            this.spelledInConversionSource.append(c);
            this.conversionCharIndexEndGlobal = this.textFieldCursorPosition + 1;
            this.conversionCharIndexEndLocal = this.conversionCharIndexEndGlobal - this.conversionCharIndexStartGlobal;
            this.kanjiConversion();
        }
        this.enteredChars.insert(this.textFieldCursorPosition, c);
        this.setTextFieldCursorPosition(this.textFieldCursorPosition + 1);
        if (this.textUpdate) {
            this.updateModelText(this.enteredChars.toString(), c);
        }
    }

    private void removeChar() {
        if (this.textFieldCursorPosition > 0) {
            boolean bl = false;
            if (this.spelledInRomajis.length() > 0) {
                this.spelledInRomajis.deleteCharAt((int)(this.spelledInRomajis.length() - 1));
                this.validRomajiChars = this.getValidRomajiChars((String)this.validChars, (String)this.spelledInRomajis.toString());
                bl = true;
                if (this.isMatchSpeller()) {
                    this.processMatching();
                }
            } else if (this.kanjiConversionActive && this.spelledInRomajis.length() == 0) {
                int n = this.textFieldCursorPosition - this.conversionCharIndexStartGlobal - 1;
                if (n >= 0) {
                    this.spelledInConversionSource.deleteCharAt((int)n);
                    if (this.conversionCharIndexEndGlobal > this.conversionCharIndexStartGlobal) {
                        --this.conversionCharIndexEndGlobal;
                        --this.conversionCharIndexEndLocal;
                    }
                    this.kanjiConversion();
                } else {
                    this.conversionCharIndexStartGlobal = this.conversionCharIndexEndGlobal = this.textFieldCursorPosition - 1;
                    this.spellerRenderer.setConversionGroup((String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartGlobal, (int)this.conversionCharIndexEndGlobal);
                }
            }
            this.enteredChars.deleteCharAt((int)(this.textFieldCursorPosition - 1));
            this.setTextFieldCursorPosition((int)(this.textFieldCursorPosition - 1));
            if (this.textFieldCursorPosition == 0) {
                this.resetCursorPosition((boolean)false);
            }
            if (this.textUpdate && !bl) {
                this.updateModelText((String)this.enteredChars.toString(), (char)'\b');
            }
        }
    }

    private void kanjiConversion() {
        if (transcoder == null) {
            transcoder = new NLSTranscoder();
        }
        if (this.spelledInConversionSource.length() == 0) {
            this.kanjiStrings = new String[0];
        } else {
            this.kanjiStrings = transcoder.transcode((String)this.spelledInConversionSource.substring((int)this.conversionCharIndexStartLocal, (int)this.conversionCharIndexEndLocal));
        }
        this.matchCount = this.kanjiStrings.length;
        if (this.spellerMode == 1) {
            this.spellerRenderer.setConversionGroup((String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartLocal, (int)this.conversionCharIndexEndLocal);
            this.updateListModel((int)100);
        } else {
            this.spellerRenderer.setConversionGroup((String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartGlobal, (int)this.conversionCharIndexEndGlobal);
            int n = this.updateListModel((int)3);
            this.spellerRenderer.updatePreviewList((n > 0));
        }
    }

    private int updateListModel(final int n) {
        this.initializeKanjiConversionModel();
        final int n2 = (n < this.kanjiStrings.length) ? n : this.kanjiStrings.length;
        if (n2 > 0) {
            this.kanjiConversionListModel.beginTransaction();
            this.kanjiConversionListModel.clear();
            for (int i = 0; i < n2; ++i) {
                this.kanjiConversionListModel.addRow(new TextListCell(this.kanjiStrings[i]));
            }
            this.kanjiConversionListModel.endTransaction();
        }
        return n2;
    }

    private void initializeKanjiConversionModel() {
        if (this.kanjiConversionListModel == null) {
            this.kanjiConversionListModel = (BufferedListModel)AbstractWidget.hmiService.getModel((int)302);
            this.kanjiConversionListModel.setListListener((ListListener)this);
        }
    }

    private void updateModelText(String string, char c) {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 15: {
                    ((SpellerModelAsiaGUI)this.model).textChanged((String)string, (String)this.phoneticBuffer.toString(), (char)c);
                    break;
                }
                case 7: {
                    if (this.spellerType == 4) {
                        string = RomajiFreeTextConverter.convertString((int)4, (int)3, (String)string);
                        c = RomajiFreeTextConverter.getHWKatakana((char)c);
                    }
                    ((MatchspellerModelGUI)this.model).textChanged((String)string, (char)c);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#updateModelText unsupported model connected - modelType is: %1", (long)((long)this.model.getModelType()));
                }
            }
        }
    }

    private void resetCursorPosition(boolean bl) {
        this.oldCirclePosition = this.circlePosition;
        this.circlePosition = this.controlSet.getLength();
        this.spellerRenderer.setPosition((int)this.oldCirclePosition, (int)this.circlePosition, (int)0, (boolean)bl);
    }

    private void updateModelCommand(int n) {
        if (this.model != null) {
            switch (this.model.getModelType()) {
                case 15: {
                    ((SpellerModelAsiaGUI)this.model).commandPressed((int)n);
                    break;
                }
                case 7: {
                    ((MatchspellerModelGUI)this.model).commandPressed((int)n);
                    break;
                }
                default: {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#updateModelCommand unsupported model connected - modelType is: %1", (long)((long)this.model.getModelType()));
                }
            }
        }
    }

    private void incTextFieldCursorPosition() {
        if (this.textFieldCursorPosition < this.enteredChars.length()) {
            this.setTextFieldCursorPosition((int)(this.textFieldCursorPosition + 1));
        } else {
            this.setTextFieldCursorPosition((int)0);
        }
    }

    private void decTextFieldCursorPosition() {
        if (this.textFieldCursorPosition > 0) {
            this.setTextFieldCursorPosition((int)(this.textFieldCursorPosition - 1));
        } else {
            this.setTextFieldCursorPosition((int)this.enteredChars.length());
        }
    }

    private void setTextFieldCursorPosition(int n) {
        this.textFieldCursorPosition = n;
        if (this.textFieldCursorPosition == 0) {
            this.controlSet.setEnabled((int)6, (boolean)false);
        }
    }

    private void charsetToggle() {
        switch (this.spellerType) {
            case 0: {
                if ((this.currentCharacterSet & 3) != 0 || (this.currentCharacterSet & 0xC) != 0 || (this.currentCharacterSet & 0x30) != 0) {
                    this.currentCharacterSet = 64;
                } else if ((this.currentCharacterSet & 0x3C0) != 0) {
                    this.currentCharacterSet = 4;
                } else {
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToogle (text speller) invalid main set: %1", (long)((long)this.currentCharacterSet));
                    this.currentCharacterSet = 4;
                }
                this.removeIncompleteSpelledInFragments();
                break;
            }
            case 3: 
            case 4: {
                this.removeIncompleteSpelledInFragmentsForMatchspeller();
                if ((this.currentCharacterSet & 3) != 0 || (this.currentCharacterSet & 0x30) != 0) {
                    if (this.characterSet.isMatchOnSet((int)4)) {
                        this.currentCharacterSet = 4;
                        break;
                    }
                    if (this.characterSet.isMatchOnSet((int)128)) {
                        this.currentCharacterSet = 128;
                        break;
                    }
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", (long)64L);
                    break;
                }
                if ((this.currentCharacterSet & 0x3C0) != 0) {
                    if (this.characterSet.isMatchOnSet((int)4)) {
                        this.currentCharacterSet = 4;
                        break;
                    }
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", (long)4L);
                    break;
                }
                if ((this.currentCharacterSet & 0xC) != 0) {
                    if (this.characterSet.isMatchOnSet((int)128)) {
                        this.currentCharacterSet = 128;
                        break;
                    }
                    ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToogle (match speller) control must not be enabled (focusable) if no match on this set: %1", (long)64L);
                    break;
                }
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToogle (match speller) invalid main set: %1", (long)((long)this.currentCharacterSet));
                break;
            }
            case 5: {
                if ((this.currentCharacterSet & 3) != 0 || (this.currentCharacterSet & 0xC) != 0) {
                    this.currentCharacterSet = 128;
                    break;
                }
                if ((this.currentCharacterSet & 0x3C0) != 0) {
                    this.currentCharacterSet = 4;
                    break;
                }
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToogle (phonetic edit speller) invalid main set: %1", (long)((long)this.currentCharacterSet));
                this.currentCharacterSet = 4;
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#charsetToggle should be disabled for speller type: %1", (long)((long)this.spellerType));
            }
        }
    }

    private void hiKaRoToggle() {
        block0 : switch (this.spellerType) {
            case 0: {
                this.removeIncompleteSpelledInFragments();
                switch (this.currentCharacterSet) {
                    case 1: {
                        this.currentCharacterSet = 2;
                        break block0;
                    }
                    case 2: {
                        this.currentCharacterSet = 16;
                        break block0;
                    }
                    case 16: 
                    case 32: {
                        this.currentCharacterSet = 1;
                        break block0;
                    }
                    case 4: 
                    case 8: 
                    case 64: 
                    case 128: {
                        this.currentCharacterSet = 1;
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#hiKaRoToggle unknown current characterSet: %1 setting set to Hiragana", (long)((long)this.currentCharacterSet));
                this.currentCharacterSet = 1;
                break;
            }
            case 3: {
                this.removeIncompleteSpelledInFragmentsForMatchspeller();
                switch (this.currentCharacterSet) {
                    case 1: {
                        if (this.characterSet.isMatchOnSet((int)2)) {
                            this.currentCharacterSet = 2;
                            break block0;
                        }
                        if (this.characterSet.isMatchOnSet((int)48)) {
                            this.currentCharacterSet = 16;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                    case 2: {
                        if (this.characterSet.isMatchOnSet((int)48)) {
                            this.currentCharacterSet = 16;
                            break block0;
                        }
                        if (this.characterSet.isMatchOnSet((int)1)) {
                            this.currentCharacterSet = 1;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                    case 16: 
                    case 32: {
                        if (this.characterSet.isMatchOnSet((int)1)) {
                            this.currentCharacterSet = 1;
                            break block0;
                        }
                        if (this.characterSet.isMatchOnSet((int)2)) {
                            this.currentCharacterSet = 2;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                    case 4: 
                    case 8: 
                    case 64: 
                    case 128: {
                        if (this.characterSet.isMatchOnSet((int)1)) {
                            this.currentCharacterSet = 1;
                            break block0;
                        }
                        if (this.characterSet.isMatchOnSet((int)2)) {
                            this.currentCharacterSet = 2;
                            break block0;
                        }
                        if (this.characterSet.isMatchOnSet((int)48)) {
                            this.currentCharacterSet = 16;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                }
                break;
            }
            case 4: {
                switch (this.currentCharacterSet) {
                    case 1: {
                        if (this.characterSet.isMatchOnSet((int)2)) {
                            this.currentCharacterSet = 2;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                    case 2: {
                        if (this.characterSet.isMatchOnSet((int)1)) {
                            this.currentCharacterSet = 1;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                    case 16: 
                    case 32: {
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle romaji shouldn't be the current character set in MATCH_SPELLER_ADB. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                    case 4: 
                    case 8: 
                    case 64: 
                    case 128: {
                        if (this.characterSet.isMatchOnSet((int)1)) {
                            this.currentCharacterSet = 1;
                            break block0;
                        }
                        if (this.characterSet.isMatchOnSet((int)2)) {
                            this.currentCharacterSet = 2;
                            break block0;
                        }
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#hiKaRoToggle cannot switch character set, button should not be enabled. CurrentCharacterSet: %1", (long)((long)this.currentCharacterSet));
                        break block0;
                    }
                }
                break;
            }
            case 5: {
                switch (this.currentCharacterSet) {
                    case 1: 
                    case 2: 
                    case 16: 
                    case 32: {
                        ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#hiKaRoToggle PHONETIC_EDIT_SPELLER button should have been disabled in this speller type in current state - current characterSet: %1 setting set to Katakana", (long)((long)this.currentCharacterSet));
                        this.currentCharacterSet = 2;
                        break block0;
                    }
                    case 4: 
                    case 8: 
                    case 64: 
                    case 128: {
                        this.currentCharacterSet = 2;
                        break block0;
                    }
                }
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#hiKaRoToggle PHONETIC_EDIT_SPELLER unknown current characterSet: %1 setting set to Katakana", (long)((long)this.currentCharacterSet));
                this.currentCharacterSet = 2;
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#hiKaRoToggle should be disabled for speller type: %1", (long)((long)this.spellerType));
            }
        }
        this.romajiSelected = (this.currentCharacterSet & 0x30) != 0;
    }

    private void shiftToggle() {
        switch (this.currentCharacterSet) {
            case 1: 
            case 2: {
                break;
            }
            case 16: {
                this.currentCharacterSet = 32;
                break;
            }
            case 32: {
                this.currentCharacterSet = 16;
                break;
            }
            case 4: {
                this.currentCharacterSet = 8;
                break;
            }
            case 8: {
                this.currentCharacterSet = 4;
                break;
            }
            case 64: {
                this.currentCharacterSet = 128;
                break;
            }
            case 128: {
                this.currentCharacterSet = 64;
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#shiftToggle unknown current charset: %1 don't know what to shift.", (long)((long)this.currentCharacterSet));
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
            case 4: 
            case 7: 
            case 8: {
                this.refreshViewMatchSpeller();
                break;
            }
            case 5: {
                this.refreshViewPhoneticEditSpeller();
                break;
            }
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#initialize: Unknown speller type: Type %1", (long)((long)this.spellerType));
            }
        }
        this.spellerRenderer.refreshView((String)this.enteredChars.toString(), (int)this.textFieldCursorPosition);
        this.ensureValidCirclePosition();
    }

    private void ensureValidCirclePosition() {
        int n = this.controlSet.getLength();
        if (this.circlePosition < n) {
            if (!this.controlSet.isPositionEnabled((int)this.circlePosition)) {
                this.incCirclePosition((int)1);
                if (this.oldCirclePosition != this.circlePosition) {
                    this.spellerRenderer.setPosition((int)this.oldCirclePosition, (int)this.circlePosition, (int)0, (boolean)false);
                }
            }
        } else if (this.circlePosition < n + this.characterSet.getLength()) {
            if (!this.characterSet.isPositionEnabled((int)(this.circlePosition - n))) {
                int n2 = this.characterSet.getNearestCharacterPosition((int)(this.circlePosition - n));
                if (n2 != -1) {
                    this.oldCirclePosition = this.circlePosition;
                    this.circlePosition = n2 + n;
                    this.spellerRenderer.setPosition((int)this.oldCirclePosition, (int)this.circlePosition, (int)0, (boolean)false);
                    this.updateFocusedSubelement();
                } else {
                    if (this.controlSet.isEnabled((int)3)) {
                        n2 = this.controlSet.getPositionOfControl((int)3);
                    } else {
                        for (int i = 0; i < n; ++i) {
                            if (this.controlSet.isPositionEnabled((int)i)) {
                                n2 = i;
                                break;
                            }
                        }
                    }
                    if (n2 != -1) {
                        this.oldCirclePosition = this.circlePosition;
                        this.circlePosition = n2;
                        this.spellerRenderer.setPosition((int)this.oldCirclePosition, (int)this.circlePosition, (int)0, (boolean)false);
                    }
                }
            }
            if (!this.characterSet.isSubelementEnabled((int)(this.circlePosition - n), (int)this.focusedSubElement)) {
                this.updateFocusedSubelement();
            }
        } else {
            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#ensureValidCirclePosition circle position: %1 out of range: %2", (long)((long)this.circlePosition), (long)((long)(n + this.characterSet.getLength())));
        }
    }

    private void refreshViewTextSpeller() {
        int n;
        if ((this.currentCharacterSet & 0x30) != 0) {
            if (this.spelledInRomajis.length() == 0) {
                this.validChars = allHiraganaChars;
            }
            if (this.validChars != null) {
                this.validRomajiChars = this.getValidRomajiChars((String)this.validChars, (String)this.spelledInRomajis.toString());
                this.characterSet.processRomajiMatching((String)this.validRomajiChars);
            }
        }
        this.characterSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setCharSet((int)this.currentCharacterSet);
        if (this.kanjiConversionActive) {
            n = this.spelledInConversionSource.length();
            if (n > 0) {
                this.controlSet.setExitType((int)1);
            } else {
                this.controlSet.setExitType((int)this.configuredExitType);
                this.characterSet.enableCharacter((char)'\u309b', (boolean)false);
                this.characterSet.enableCharacter((char)'\u309c', (boolean)false);
            }
        }
        if (this.textFieldCursorPosition > 0) {
            n = RomajiFreeTextConverter.getPronunciationElementForKana((char)this.enteredChars.charAt((int)(this.textFieldCursorPosition - 1)));
            this.characterSet.enableCharacter((char)'\u309b', ((n & 1) != 0));
            this.characterSet.enableCharacter((char)'\u309c', ((n & 2) != 0));
        } else {
            this.characterSet.enableCharacter((char)'\u309b', (boolean)false);
            this.characterSet.enableCharacter((char)'\u309c', (boolean)false);
        }
        this.controlSet.setEnabled((int)4, ((this.currentCharacterSet & 0xC) != 0));
        this.controlSet.setEnabled((int)6, (this.textFieldCursorPosition > 0));
        this.controlSet.setControlState((int)0, (int)1);
        n = this.enteredChars.length();
        this.controlSet.setEnabled((int)3, (n >= this.textFieldMinLength));
        if (this.spelledInRomajis.length() == 0 && this.spelledInConversionSource.length() == 0) {
            this.controlSet.setEnabled((int)5, (!this.kanjiConversionActive && n < this.textFieldMaxLength));
            this.controlSet.setEnabled((int)1, (n > 0));
            this.controlSet.setEnabled((int)2, (n > 0));
        } else {
            this.controlSet.setEnabled((int)5, (boolean)false);
            this.controlSet.setEnabled((int)1, (boolean)false);
            this.controlSet.setEnabled((int)2, (boolean)false);
        }
        this.controlSet.setEnabled((int)8, (!this.kanjiConversionActive));
        if ((this.currentCharacterSet & 0x3C0) != 0) {
            this.controlSet.setControlState((int)7, (int)3);
            this.controlSet.setControlState((int)0, (int)0);
        } else {
            this.controlSet.setControlState((int)7, (int)4);
            if ((this.currentCharacterSet & 1) != 0) {
                this.controlSet.setControlState((int)0, (int)1);
            } else if ((this.currentCharacterSet & 2) != 0) {
                this.controlSet.setControlState((int)0, (int)2);
            } else {
                this.controlSet.setControlState((int)0, (int)0);
            }
        }
        this.checkDisableAll();
    }

    private void refreshViewMatchSpeller() {
        this.characterSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setCharSet((int)this.currentCharacterSet);
        if (this.deleteButtonState == -1) {
            this.controlSet.setEnabled((int)6, (this.textFieldCursorPosition > 0));
        }
        if (this.exitButtonState == -1) {
            this.controlSet.setEnabled((int)3, (this.enteredChars.length() >= this.textFieldMinLength));
        }
        if (this.validChars != null) {
            this.controlSet.setEnabled((int)5, (this.validChars.indexOf((int)32) != -1));
            if ((this.currentCharacterSet & 3) != 0 || (this.currentCharacterSet & 0x30) != 0) {
                if (this.characterSet.isMatchOnSet((int)4)) {
                    this.controlSet.setEnabled((int)7, (boolean)true);
                    this.controlSet.setControlState((int)7, (int)3);
                } else if (this.characterSet.isMatchOnSet((int)128)) {
                    this.controlSet.setEnabled((int)7, (boolean)true);
                    this.controlSet.setControlState((int)7, (int)4);
                } else {
                    this.controlSet.setControlState((int)7, (int)3);
                    this.controlSet.setEnabled((int)7, (boolean)false);
                }
            } else if ((this.currentCharacterSet & 0x3C0) != 0) {
                this.controlSet.setEnabled((int)7, (boolean)this.characterSet.isMatchOnSet((int)4));
                this.controlSet.setControlState((int)7, (int)3);
            } else if ((this.currentCharacterSet & 0xC) != 0) {
                this.controlSet.setEnabled((int)7, (boolean)this.characterSet.isMatchOnSet((int)128));
                this.controlSet.setControlState((int)7, (int)4);
            } else {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#refreshViewMatchSpeller ROMAJI mode not implemented correctly yet");
            }
            this.refreshHiKaRoToggle();
        }
        if (this.enteredChars.length() >= this.textFieldMaxLength) {
            this.characterSet.disableAll((boolean)true);
        }
    }

    private void refreshViewPhoneticEditSpeller() {
        int n;
        this.characterSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setCharSet((int)this.currentCharacterSet);
        if (!(this.textFieldCursorPosition <= 0 || this.textFieldCursorPosition < this.enteredChars.length() && SpellerControllerJapan.isPronunciationElement((char)this.enteredChars.charAt((int)this.textFieldCursorPosition)))) {
            n = RomajiFreeTextConverter.getPronunciationElementForHWKatakana((char)this.enteredChars.charAt((int)(this.textFieldCursorPosition - 1)));
            this.characterSet.enableCharacter((char)'\u309b', ((n & 1) != 0));
            this.characterSet.enableCharacter((char)'\u309c', ((n & 2) != 0));
        } else {
            this.characterSet.enableCharacter((char)'\u309b', (boolean)false);
            this.characterSet.enableCharacter((char)'\u309c', (boolean)false);
        }
        this.controlSet.setEnabled((int)6, (this.textFieldCursorPosition > 0));
        n = this.enteredChars.length();
        this.controlSet.setEnabled((int)3, (n >= this.textFieldMinLength));
        if (n > 0 && this.spelledInRomajis.length() == 0) {
            this.controlSet.setEnabled((int)5, (n < this.textFieldMaxLength));
            this.controlSet.setEnabled((int)1, (boolean)true);
            this.controlSet.setEnabled((int)2, (boolean)true);
        } else {
            this.controlSet.setEnabled((int)5, (boolean)false);
            this.controlSet.setEnabled((int)1, (boolean)false);
            this.controlSet.setEnabled((int)2, (boolean)false);
        }
        if ((this.currentCharacterSet & 0x3C0) != 0) {
            this.controlSet.setControlState((int)7, (int)3);
            this.controlSet.setEnabled((int)0, (boolean)true);
            this.controlSet.setControlState((int)0, (int)1);
        } else {
            this.controlSet.setControlState((int)7, (int)4);
            if ((this.currentCharacterSet & 2) != 0) {
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setControlState((int)0, (int)0);
            } else {
                this.controlSet.setEnabled((int)0, (boolean)true);
                this.controlSet.setControlState((int)0, (int)1);
            }
        }
        this.checkDisableAll();
    }

    private void refreshHiKaRoToggle() {
        switch (this.currentCharacterSet) {
            case 1: {
                if (this.characterSet.isMatchOnSet((int)16)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)2);
                    break;
                }
                if (this.characterSet.isMatchOnSet((int)2)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)1);
                    break;
                }
                this.controlSet.setEnabled((int)0, (boolean)false);
                break;
            }
            case 2: {
                if (this.characterSet.isMatchOnSet((int)16)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)2);
                    break;
                }
                if (this.characterSet.isMatchOnSet((int)1)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)0);
                    break;
                }
                this.controlSet.setEnabled((int)0, (boolean)false);
                break;
            }
            case 16: 
            case 32: {
                if (this.characterSet.isMatchOnSet((int)1)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)0);
                    break;
                }
                if (this.characterSet.isMatchOnSet((int)2)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)1);
                    break;
                }
                this.controlSet.setEnabled((int)0, (boolean)false);
                break;
            }
            case 3: 
            case 960: 
            default: {
                if (this.characterSet.isMatchOnSet((int)1)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)0);
                    break;
                }
                if (this.characterSet.isMatchOnSet((int)2)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)1);
                    break;
                }
                if (this.characterSet.isMatchOnSet((int)48)) {
                    this.controlSet.setEnabled((int)0, (boolean)true);
                    this.controlSet.setControlState((int)0, (int)2);
                    break;
                }
                this.controlSet.setEnabled((int)0, (boolean)false);
                this.controlSet.setControlState((int)0, (int)0);
            }
        }
    }

    private void refreshViewPhoneSpeller() {
        this.characterSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setEnabled((int)6, (this.textFieldCursorPosition > 0));
        int n = this.enteredChars.length();
        this.controlSet.setEnabled((int)3, (n >= this.textFieldMinLength));
        if (n > 0) {
            this.controlSet.setEnabled((int)1, (boolean)true);
            this.controlSet.setEnabled((int)2, (boolean)true);
        } else {
            this.controlSet.setEnabled((int)1, (boolean)false);
            this.controlSet.setEnabled((int)2, (boolean)false);
        }
        this.checkDisableAll();
    }

    private void refreshViewPinSpeller() {
        this.characterSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setCharSet((int)this.currentCharacterSet);
        this.controlSet.setEnabled((int)6, (this.textFieldCursorPosition > 0));
        this.controlSet.setEnabled((int)3, (this.enteredChars.length() >= this.textFieldMinLength));
        this.checkDisableAll();
    }

    private void checkDisableAll() {
        if (this.locked != 2 && this.enteredChars.length() < this.textFieldMaxLength) {
            this.characterSet.disableAll((boolean)false);
        } else {
            this.characterSet.disableAll((boolean)true);
        }
    }

    public void setStatus(int n) {
        ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#setStatus status changed: %1 ", (long)((long)n));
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
                ISpellerController.spellerLogCh.log((int)1000000, (String)"SpellerControllerJapan#setStatus unknown status: ", (long)((long)n));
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
        super.setOpacity((float)f);
        ((AbstractWidget)((Object)this.spellerRenderer)).setOpacity((float)f);
        if (this.fullScreenList != null) {
            this.fullScreenList.setOpacity((float)f);
        }
    }

    public void setPreviewList(ListWidget listWidget) {
        this.previewList = listWidget;
    }

    private void resetPreviewListFocus() {
        if (this.previewList != null) {
            this.focusedPreviewListRow = -1;
            this.previewList.setHighlighted((int)this.focusedPreviewListRow);
        }
    }

    private String getValidRomajiChars(String string, String string2) {
        int n;
        if (this.spellerType == 0) {
            RomajiFreeTextConverter.convertRomajis((String)string2, freeTextRomajiConversionResult);
            this.fullMatchedKanaSequence = freeTextRomajiConversionResult[1];
            return freeTextRomajiConversionResult[0];
        }
        if (charConversionArray == null) {
            charConversionArray = new char[128];
        } else {
            for (n = 0; n < charConversionArray.length; ++n) {
                SpellerControllerJapan.charConversionArray[n] = '\u0000';
            }
        }
        n = 0;
        int n2 = string.length();
        int n3 = string2.length();
        if (n3 == 0) {
            for (int i = 0; i < n2; ++i) {
                char c = string.charAt((int)i);
                boolean bl = false;
                for (int j = 0; j < ROMAJI_KANA_CONVERSION_TABLE.length; ++j) {
                    if (c == ROMAJI_KANA_CONVERSION_TABLE[j][0]) {
                        this.addCharacterToConversionArray((char)ROMAJI_KANA_CONVERSION_TABLE[j][2]);
                        bl = true;
                    }
                }
            }
        } else {
            n = this.parseForRomaji((String)string, (String)string2);
            if (n == 1) {
                ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapanEvolution#getValidRomajiChars spelledInRomaji is: %1%2", (Object)string2, (char)charConversionArray[0]);
                return null;
            }
            if (n == 0) {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapanEvolution#getValidRomajiChars character count is: %3 error occured in romaji conversion. spelledInChars: %1, valid hiragana chars: %2", (Object)string2, (Object)string, (long)((long)n));
            }
        }
        return new String(charConversionArray, (int)0, (int)n2);
    }

    private int parseForRomaji(final String s, final String s2) {
        int n = 0;
        int n2 = 0;
        char c = s2.charAt(n2);
        final int length = s2.length();
        char c2 = '\0';
        for (int n3 = 2, n4 = 0; n4 < SpellerControllerJapan.ROMAJI_KANA_CONVERSION_TABLE.length; ++n4) {
            if (n3 > 2 && c2 != SpellerControllerJapan.ROMAJI_KANA_CONVERSION_TABLE[n4][n3 - 1]) {
                break;
            }
            if (c == SpellerControllerJapan.ROMAJI_KANA_CONVERSION_TABLE[n4][n3]) {
                if (length > n2 + 1) {
                    c2 = c;
                    ++n2;
                    c = s2.charAt(n2);
                    ++n3;
                }
                n += this.parseForHiragana(s, n4, c, n3, n3 + 1);
            }
        }
        if (n != 1) {
            this.fullMatchedKana = ' ';
        }
        return n;
    }

    private int parseForHiragana(String string, int n, char c, int n2, int n3) {
        int n4 = 0;
        int n5 = string.length();
        int n6 = n;
        while (n6 < ROMAJI_KANA_CONVERSION_TABLE.length) {
            char c2 = ROMAJI_KANA_CONVERSION_TABLE[n6][0];
            for (int i = 0; i < n5; ++i) {
                if (c != ROMAJI_KANA_CONVERSION_TABLE[n6][n2]) {
                    break;
                }
                if (c2 == string.charAt((int)i)) {
                    if (n3 < ROMAJI_KANA_CONVERSION_TABLE[0].length) {
                        this.addCharacterToConversionArray((char)ROMAJI_KANA_CONVERSION_TABLE[n6][n3]);
                    } else {
                        this.addCharacterToConversionArray((char)'\u0000');
                    }
                    this.fullMatchedKana = ROMAJI_KANA_CONVERSION_TABLE[n6][0];
                    ++n4;
                    break;
                }
            }
            break;
        }
        return n4;
    }

    private void addCharacterToConversionArray(final char c) {
        for (int i = 0; i < SpellerControllerJapan.charConversionArray.length; ++i) {
            if (c == SpellerControllerJapan.charConversionArray[i]) {
                break;
            }
            if (SpellerControllerJapan.charConversionArray[i] == '\0') {
                SpellerControllerJapan.charConversionArray[i] = c;
                break;
            }
        }
    }

    private static boolean isPronunciationElement(char c) {
        return c == '\u309b' || c == '\u309c' || c == '\uff9e' || c == '\uff9f';
    }

    private char combinePronunciationElement(char c) {
        char c2 = c;
        if (this.textFieldCursorPosition > 0) {
            char c3 = this.enteredChars.charAt((int)(this.textFieldCursorPosition - 1));
            char c4 = RomajiFreeTextConverter.getKanaWithPronunciationElement((char)c3, (char)c);
            if (c4 != c3) {
                c2 = c4;
            } else {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#combinePronunciationElement called but textfieldCursorPosition is 0 - pronunciationElement should have been disabled");
            }
        } else {
            ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerJapan#combinePronunciationElement called but textfieldCursorPosition is 0 - pronunciationElement should have been disabled");
        }
        if (c2 != c) {
            if (this.spelledInConversionSource.length() > 0) {
                this.spelledInConversionSource.deleteCharAt((int)(this.spelledInConversionSource.length() - 1));
            }
            this.enteredChars.deleteCharAt((int)(this.textFieldCursorPosition - 1));
            this.setTextFieldCursorPosition((int)(this.textFieldCursorPosition - 1));
        }
        ISpellerController.spellerLogCh.log((int)10000000, (String)"SpellerControllerJapan#combinePronunciationElement character before merge: %1 character after merge: %2 ", (char)c, (char)c2);
        return c2;
    }

    private void switchToMode(int n) {
        this.spellerMode = n;
        switch (this.spellerMode) {
            default: {
                ISpellerController.spellerLogCh.log((int)10000, (String)"SpellerControllerChina#switchToMode unsupported mode: %1", (long)((long)this.spellerMode));
            }
            case 0: {
                this.spellerRenderer.updatePreviewList((boolean)true);
                if (this.fullScreenList != null) {
                    this.fullScreenList.setVisible((boolean)false);
                }
                this.conversionCharIndexEndLocal = this.conversionCharIndexEndGlobal - this.conversionCharIndexStartGlobal;
                this.spellerRenderer.setConversionGroup((String)this.spelledInConversionSource.toString(), (int)this.conversionCharIndexStartGlobal, (int)this.conversionCharIndexEndGlobal);
                break;
            }
            case 1: {
                this.spellerRenderer.updatePreviewList((boolean)false);
                this.kanjiConversion();
                this.updateFullScreenList();
                if (this.fullScreenList != null) {
                    this.fullScreenList.setVisible((boolean)true);
                }
                this.spellerRenderer.setConversionGroup((String)this.spelledInConversionSource.toString(), (int)0, (int)this.conversionCharIndexEndLocal);
            }
        }
        this.spellerRenderer.setSpellerMode((int)this.spellerMode);
    }

    public void setMenu(MenuWidget menuWidget) {
        this.menu = menuWidget;
        this.add((AbstractWidget)menuWidget);
    }

    public void setFullScreenList(ListWidget listWidget) {
        this.fullScreenList = listWidget;
    }

    public void updateFullScreenList() {
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        this.initializeKanjiConversionModel();
        String string = ((TextListCell)this.kanjiConversionListModel.getCell((int)n2, (int)0)).getText();
        int n4 = string.length();
        int n5 = this.conversionCharIndexEndLocal - this.conversionCharIndexStartLocal;
        this.enteredChars.replace((int)this.conversionCharIndexStartGlobal, (int)(this.conversionCharIndexStartGlobal + n5), (String)string);
        this.spelledInConversionSource.replace((int)this.conversionCharIndexStartLocal, (int)this.conversionCharIndexEndLocal, (String)string);
        int n7 = -(this.conversionCharIndexEndLocal - this.conversionCharIndexStartLocal) + n4;
        this.conversionCharIndexEndGlobal = this.conversionCharIndexEndGlobal + n7;
        this.conversionCharIndexStartGlobal += n4;
        this.conversionCharIndexStartLocal += n4;
        this.conversionCharIndexEndLocal = this.spelledInConversionSource.length();
        if (this.spellerMode == 0) {
            this.resetPreviewListFocus();
            this.returnToSpellerMode();
        }
    }
}

