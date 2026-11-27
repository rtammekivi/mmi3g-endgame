/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.lang;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.lang.LanguageManager;

public class LanguageManagerDiag
implements SwDiagnosisGateway {
    private static final String LANGUAGE_MANAGER_DIAG_NAME = "LanguageManager";
    private static final String GET_HMI_LANGUAGE = "HmiLanguage";
    private static final String GET_TTS_LANGUAGE = "TTSLanguage";
    private static final String GET_SDS_LANGUAGE = "SDSLanguage";
    private static final String GET_AVAILABLE_LANGUAGES = "available Languages";
    private static final String GET_POPUP_FLAG = "PopupFlag";
    private static final String GET_ERROR_CODE = "ErrorCode";
    private static final String GET_SWDL_ACTIVE = "SwdlActive";
    private static final String GET_SWDL_STAGE = "SwdlStage";
    private static final String GET_SWDL_PROGRESS = "SwdlProgress";
    private static final String START_LANG_CHANGE = "Start Language Change";
    private static final String SET_HMI_LANGUAGE = "SetHmiLanguage";
    private static final String SET_TTS_LANGUAGE = "SetTTSLanguage";
    private static final String SET_SDS_LANGUAGE = "SetSDSLanguage";
    private static final String SET_POPUP_FLAG = "SetPopupFlag";
    private static final String[] KEYS = new String[]{"HmiLanguage", "TTSLanguage", "SDSLanguage", "available Languages", "PopupFlag", "ErrorCode", "SwdlActive", "SwdlStage", "SwdlProgress"};
    private static final String[] COMMANDS = new String[]{"Start Language Change", "SetHmiLanguage", "SetTTSLanguage", "SetSDSLanguage", "SetPopupFlag"};

    public String[] getCommands() {
        return COMMANDS;
    }

    public int getId() {
        return 818;
    }

    public String[] getKeys() {
        return KEYS;
    }

    public String getName() {
        return LANGUAGE_MANAGER_DIAG_NAME;
    }

    public Object getValue(String string) {
        if (GET_HMI_LANGUAGE.equals(string)) {
            return LanguageManager.getInstance().getHMILanguage();
        }
        if (GET_TTS_LANGUAGE.equals(string)) {
            return LanguageManager.getInstance().getTTSLanguage();
        }
        if (GET_SDS_LANGUAGE.equals(string)) {
            return LanguageManager.getInstance().getSDSLanguage();
        }
        if (GET_POPUP_FLAG.equals(string)) {
            return "" + LanguageManager.getInstance().getPopupFlag();
        }
        if (GET_ERROR_CODE.equals(string)) {
            return "" + LanguageManager.getInstance().getErrorCode();
        }
        if (GET_SWDL_ACTIVE.equals(string)) {
            return "" + LanguageManager.getInstance().isSwdlActive();
        }
        if (GET_SWDL_STAGE.equals(string)) {
            return "" + LanguageManager.getInstance().getProgressStage();
        }
        if (GET_SWDL_PROGRESS.equals(string)) {
            return "" + LanguageManager.getInstance().getProgress();
        }
        if (GET_AVAILABLE_LANGUAGES.equals(string)) {
            StringBuffer stringBuffer = new StringBuffer();
            String[] stringArray = LanguageManager.getInstance().getAvailableLanguages();
            for (int i = 0; i < stringArray.length; ++i) {
                stringBuffer.append(stringArray[i]).append(", ");
            }
            return stringBuffer.toString();
        }
        return null;
    }

    public int processCommand(String string, Object object) {
        if (START_LANG_CHANGE.equals(string)) {
            if (object != null && object instanceof String && ((String)object).length() >= 5) {
                LanguageManager.getInstance().startDownload((String)object, null, null);
            } else {
                LanguageManager.getInstance().startDownload("en_GB", null, null);
            }
        } else if (SET_HMI_LANGUAGE.equals(string)) {
            if (object != null && object instanceof String && ((String)object).length() >= 5) {
                LanguageManager.getInstance().startDownload((String)object, null, null);
            } else {
                LanguageManager.getInstance().setHMILanguage("de_DE");
            }
        } else if (SET_TTS_LANGUAGE.equals(string)) {
            if (object != null && object instanceof String && ((String)object).length() >= 5) {
                LanguageManager.getInstance().startDownload((String)object, null, null);
            } else {
                LanguageManager.getInstance().setTTSLanguage("de_DE");
            }
        } else if (SET_SDS_LANGUAGE.equals(string)) {
            if (object != null && object instanceof String && ((String)object).length() >= 5) {
                LanguageManager.getInstance().startDownload((String)object, null, null);
            } else {
                LanguageManager.getInstance().setSDSLanguage("de_DE");
            }
        } else if (SET_POPUP_FLAG.equals(string)) {
            if (object != null && object instanceof String) {
                LanguageManager.getInstance().setPopupFlag(Integer.parseInt((String)object));
            } else {
                LanguageManager.getInstance().setPopupFlag(3);
            }
        }
        return 0;
    }
}

