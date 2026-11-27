/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.combi.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.combi.CombiElementBank;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.tghu.combi.app.CombiDisplayStatus;
import de.audi.tghu.combi.app.CombiDriver;
import de.audi.tghu.combi.app.CombiWidgetConnector;
import de.audi.tghu.combi.app.Logger;
import de.audi.tghu.combi.app.commandqueue.CombiCommandQueue;
import de.audi.tghu.combi.app.pool.CombiCommandPool;
import de.audi.tghu.combi.app.pool.CombiFramePool;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import org.dsi.ifc.datadisplay.CVersion;
import org.dsi.ifc.datadisplay.DSIDataDisplay;

public class CombiDiag
implements SwDiagnosisGateway {
    public static final String KEY_COMBI_DISPLAY_STATUS = "DISPLAY Status";
    public static final String KEY_COMBI_COMMANDS_SIZE = "Groesse der CommandQueue";
    public static final String KEY_COMBI_COMMANDS_LAST_FRAME = "Letztes Frame";
    public static final String KEY_COMBI_COMMANDS_LAST_BC_FRAME = "Letztes BC Frame";
    public static final String KEY_COMBI_NAVI_STREETNAME = "DATEN: Strassenname";
    public static final String KEY_COMBI_ELEMENTBANK = "CombiElementBank";
    public static final String KEY_COMBI_POOL_COMMANDS = "Pool Commands Anzahl";
    public static final String KEY_COMBI_POOL_FRAMES = "Pool Frames Anzahl";
    public static final String KEY_COMBI_VERSION = "Version";
    private static String[] keys = new String[]{"DISPLAY Status", "Letztes Frame", "Groesse der CommandQueue", "DATEN: Strassenname", "CombiElementBank", "Pool Commands Anzahl", "Pool Frames Anzahl", "Letztes BC Frame", "Version"};
    public static final String COMMAND_RESET_DRIVER = "Reset Driver";
    public static final String COMMAND_MFL_UP = "MFL Up";
    public static final String COMMAND_MFL_DOWN = "MFL Down";
    public static final String COMMAND_MFL_ENTER = "MFL Enter";
    public static final String COMMAND_MFL_MODE = "MFL Mode";
    public static final String COMMAND_TF_LIST_1 = "TF Liste orange";
    public static final String COMMAND_TF_LIST_2 = "TF Liste gr\u00fcn";
    public static final String COMMAND_TF_STATUS_1 = "TF Status 1";
    public static final String COMMAND_TF_STATUS_2 = "TF Status 2";
    public static final String COMMAND_TF_NAVI_1 = "TF Navi";
    public static final String COMMAND_TF_HIDE_NAVI = "TF Hide Naviframe";
    public static final String COMMAND_TF_HIDE_LIST = "TF Hide Listframe";
    public static final String COMMAND_DEBUGMODE = "DEBUG-MODE";
    public static final String COMMAND_MODEL_SET_TA = "TA-Model setzen";
    public static final String COMMAND_MODEL_SET_SDS = "SDS-Model setzen";
    public static final String COMMAND_SET_SIGNSET_VERSION = "Set sign set version";
    public static final String COMMAND_SHOW_SONDERZEICHEN = "Sonderzeichen anzeigen";
    public static final String COMMAND_SHOW_SONDERZEICHEN_SDS = "Sonderzeichen SDS anzeigen";
    public static final String COMMAND_SHOW_SONDERZEICHEN_IN_LIST = "Sonderzeichen in Liste";
    public static final String COMMAND_SET_TESTMODEL = "Testmodel setzen";
    public static final String COMMAND_SET_TESTSCREEN = "Testscreen setzen";
    private String[] commandsStrings = new String[]{"Reset Driver", "MFL Up", "MFL Down", "MFL Enter", "MFL Mode", "TF Liste orange", "TF Liste gr\u00fcn", "TF Status 1", "TF Status 2", "TF Navi", "TF Hide Naviframe", "TF Hide Listframe", "SDS-Model setzen", "TA-Model setzen", "DEBUG-MODE", "Set sign set version", "Sonderzeichen anzeigen", "Sonderzeichen SDS anzeigen", "Sonderzeichen in Liste", "Testmodel setzen", "Testscreen setzen"};

    public int getId() {
        return 19;
    }

    public String[] getKeys() {
        return keys;
    }

    public String getName() {
        return "CombiDriver";
    }

    public Object getValue(final String s) {
        try {
            if (s.equals("DISPLAY Status")) {
                return new Integer(CombiDisplayStatus.getInstance().status);
            }
            if (s.equals("Letztes Frame")) {
                return new Integer(CombiCommandQueue.getInstance().lastCommandFrameID);
            }
            if (s.equals("Groesse der CommandQueue")) {
                return new Integer(CombiCommandQueue.getInstance().size());
            }
            if (s.equals("DATEN: Strassenname")) {
                return CombiElementBank.getInstance().getTextElementAt(5);
            }
            if (s.equals("Pool Commands Anzahl")) {
                return CombiCommandPool.getInstance().getSizes();
            }
            if (s.equals("Pool Frames Anzahl")) {
                return CombiFramePool.getInstance().getSizes();
            }
            if (s.equals("Version")) {
                String string;
                final CVersion combiInfoVersion = CombiDisplayStatus.getInstance().combiInfoVersion;
                if (combiInfoVersion == null) {
                    string = "Version not available";
                }
                else {
                    string = "Interface: " + combiInfoVersion.interfaceMajorVersion + "." + combiInfoVersion.interfaceMinorVersion + "\n Country: " + combiInfoVersion.country + "\n Variant: " + combiInfoVersion.variant + "\n Language: " + combiInfoVersion.language + "\n Bitmap: " + combiInfoVersion.bitmapVersionNumber + "\n Frame: " + combiInfoVersion;
                }
                return string;
            }
            if (s.equals("CombiElementBank")) {
                return CombiElementBank.getInstance().toString();
            }
        }
        catch (final Exception ex) {
            Logger.getInstance().COMBI_WIDGETCONNECTOR.log(100000, 1245254, s, ex);
        }
        return null;
    }

    public String[] getCommands() {
        return this.commandsStrings;
    }

    public int processCommand(String string, Object object) {
        if (string.equals((Object)COMMAND_SET_TESTMODEL)) {
            int n = 0;
            n = Integer.parseInt((String)((String)object));
            ChoiceModelApp choiceModelApp20 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel((int)20));
            choiceModelApp20.setValue((int)n);
        }
        if (string.equals((Object)COMMAND_SET_TESTSCREEN)) {
            Framework.getHMIService().showScreen((int)1, (int)Integer.parseInt((String)((String)object)), (boolean)false, (boolean)false, new int[0]);
        }
        if (string.equals((Object)COMMAND_MFL_DOWN)) {
            WheelButtonEvent wheelButtonEvent;
            int n2 = 1;
            if (object != null) {
                try {
                    n2 = Integer.parseInt((String)((String)object));
                }
                catch (NumberFormatException numberFormatException) {
                    System.err.println((Object)numberFormatException);
                }
            }
            wheelButtonEvent = new WheelButtonEvent((ATIPEventListener)IRootWindowImpl.getInstance((int)1), (int)10403, (long)0L, (int)20, (int)1, (int)n2);
            EventQueue.getEventSink().postEvent((ATIPEvent)wheelButtonEvent);
            return 0;
        }
        if (string.equals((Object)COMMAND_MFL_UP)) {
            WheelButtonEvent wheelButtonEvent;
            int n3 = 1;
            if (object != null) {
                try {
                    n3 = Integer.parseInt((String)((String)object));
                }
                catch (NumberFormatException numberFormatException) {
                    System.err.println((Object)numberFormatException);
                }
            }
            wheelButtonEvent = new WheelButtonEvent((ATIPEventListener)IRootWindowImpl.getInstance((int)1), (int)10403, (long)0L, (int)20, (int)0, (int)n3);
            EventQueue.getEventSink().postEvent((ATIPEvent)wheelButtonEvent);
            return 0;
        }
        if (string.equals((Object)COMMAND_MFL_ENTER)) {
            KeyEvent keyEvent = new KeyEvent((ATIPEventListener)IRootWindowImpl.getInstance((int)1), (int)10401, (int)20);
            EventQueue.getEventSink().postEvent((ATIPEvent)keyEvent);
            KeyEvent keyEvent2 = new KeyEvent((ATIPEventListener)IRootWindowImpl.getInstance((int)1), (int)10402, (int)20);
            EventQueue.getEventSink().postEvent((ATIPEvent)keyEvent2);
            return 0;
        }
        if (string.equals((Object)COMMAND_MFL_MODE)) {
            KeyEvent keyEvent = new KeyEvent((ATIPEventListener)IRootWindowImpl.getInstance((int)1), (int)10401, (int)19);
            EventQueue.getEventSink().postEvent((ATIPEvent)keyEvent);
            KeyEvent keyEvent2 = new KeyEvent((ATIPEventListener)IRootWindowImpl.getInstance((int)1), (int)10402, (int)19);
            EventQueue.getEventSink().postEvent((ATIPEvent)keyEvent2);
            return 0;
        }
        if (string.equals((Object)COMMAND_DEBUGMODE)) {
            CombiDriver.getInstance().debugMode = true;
            return 0;
        }
        if (string.equalsIgnoreCase((String)COMMAND_SET_SIGNSET_VERSION)) {
            int n = 1;
            if (object != null) {
                try {
                    n = Integer.parseInt((String)((String)object));
                }
                catch (NumberFormatException numberFormatException) {
                    System.err.println((Object)numberFormatException);
                }
            }
            CombiWidgetConnector.getInstance().setSignSetVersion((int)n);
        }
        try {
            DSIDataDisplay dSIDataDisplay = CombiDriver.getInstance().getDSI();
            if (string.equals((Object)COMMAND_TF_HIDE_LIST)) {
                dSIDataDisplay.hideFrame((int)2);
                return 0;
            }
            if (string.equals((Object)COMMAND_TF_HIDE_NAVI)) {
                dSIDataDisplay.hideFrame((int)3);
                return 0;
            }
            if (string.equals((Object)COMMAND_TF_LIST_1)) {
                dSIDataDisplay.setStyle((int)2);
                dSIDataDisplay.setStateLine((String)"[ TITEL 1 ]", (int)2);
                dSIDataDisplay.setTitleLine((String)"[ Subtitel 1 ]");
                dSIDataDisplay.setCursor((int)1, (boolean)true, (boolean)true, (boolean)true);
                dSIDataDisplay.setTextInList((String)"1 - Zeile 1", (int)1, (boolean)true);
                dSIDataDisplay.setTextInList((String)"1 - Zeile 2", (int)2, (boolean)false);
                dSIDataDisplay.setTextInList((String)"1 - Zeile 3", (int)3, (boolean)false);
                dSIDataDisplay.setTextInList((String)"1 - Zeile 4", (int)4, (boolean)false);
                dSIDataDisplay.showFrame((int)2);
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_TF_LIST_2)) {
                dSIDataDisplay.setStyle((int)1);
                dSIDataDisplay.setStateLine((String)"[ TITEL 2 ]", (int)2);
                dSIDataDisplay.setTitleLine((String)"[ Subtitel 2 ]");
                dSIDataDisplay.setCursor((int)1, (boolean)true, (boolean)true, (boolean)false);
                dSIDataDisplay.setTextInList((String)"2 - Zeile 1", (int)1, (boolean)true);
                dSIDataDisplay.setTextInList((String)"2 - Zeile 2", (int)2, (boolean)false);
                dSIDataDisplay.setTextInList((String)"2 - Zeile 3", (int)3, (boolean)false);
                dSIDataDisplay.setTextInList((String)"2 - Zeile 4", (int)4, (boolean)false);
                dSIDataDisplay.showFrame((int)2);
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_TF_NAVI_1)) {
                dSIDataDisplay.setStyle((int)5);
                dSIDataDisplay.setStateLine((String)"[ Navi ]", (int)2);
                dSIDataDisplay.setTitleLine((String)"[ Navisubtitel ]");
                dSIDataDisplay.setDistanceBar((byte)Byte.parseByte((String)"0"));
                dSIDataDisplay.setDistanceToDestination((String)"sehr weit");
                dSIDataDisplay.setDistanceToManeuver((String)"weit");
                dSIDataDisplay.setEstimatedTimeOfArrive((String)"nie");
                dSIDataDisplay.setStreetName((String)"Nirvanna");
                dSIDataDisplay.showFrame((int)3);
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_TF_STATUS_1)) {
                dSIDataDisplay.setStyle((int)2);
                dSIDataDisplay.setStateLine((String)"[ only TITEL 1 ]", (int)2);
                dSIDataDisplay.setTitleLine((String)"[ only Subtitel 1 ]");
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_TF_STATUS_2)) {
                dSIDataDisplay.setStyle((int)1);
                dSIDataDisplay.setStateLine((String)"[ only TITEL 2 ]", (int)2);
                dSIDataDisplay.setTitleLine((String)"[ only Subtitel 2 ]");
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_SHOW_SONDERZEICHEN)) {
                String string2 = "\ue001";
                if (object != null) {
                    char c = (char)Integer.valueOf((String)((String)object), (int)16).intValue();
                    string2 = "" + c;
                }
                dSIDataDisplay.setStateLine(string2, (int)2);
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_SHOW_SONDERZEICHEN_IN_LIST)) {
                String string2 = "\ue001";
                if (object != null) {
                    char c = (char)Integer.valueOf((String)((String)object), (int)16).intValue();
                    string2 = "" + c;
                }
                dSIDataDisplay.setStyle((int)1);
                dSIDataDisplay.setStateLine((String)("Testzeichen: " + string2), (int)2);
                dSIDataDisplay.setTitleLine((String)("Testzeichen: " + string2));
                dSIDataDisplay.setCursor((int)1, (boolean)true, (boolean)true, (boolean)false);
                dSIDataDisplay.setTextInList((String)("Testzeichen: " + string2), (int)1, (boolean)true);
                dSIDataDisplay.setTextInList((String)"nix", (int)2, (boolean)false);
                dSIDataDisplay.setTextInList((String)"nix", (int)3, (boolean)false);
                dSIDataDisplay.setTextInList((String)"nix", (int)4, (boolean)false);
                dSIDataDisplay.showFrame((int)2);
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
            if (string.equals((Object)COMMAND_SHOW_SONDERZEICHEN_SDS)) {
                dSIDataDisplay.setCursor((int)1, (boolean)true, (boolean)true, (boolean)false);
                dSIDataDisplay.setStateLine((String)"da: \ue006 und \ue007", (int)2);
                dSIDataDisplay.setTextInList((String)"Testzeichen: \ue006 und \ue007", (int)1, (boolean)true);
                dSIDataDisplay.setTextInList((String)"Testzeichen: \ue006 und \ue007", (int)2, (boolean)false);
                dSIDataDisplay.showFrame((int)2);
                dSIDataDisplay.showFrame((int)1);
                return 0;
            }
        }
        catch (Exception exception) {
            CombiDriver.getInstance().handleDSIException((Exception)exception, (String)("DIAG MESSAGE: " + exception.getMessage()));
            System.out.println((String)exception.getMessage());
            return 0;
        }
        if (string.equals((Object)COMMAND_MODEL_SET_TA)) {
            int n4 = Integer.parseInt((String)((String)object));
            ChoiceModelApp choiceModelApp22 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel((int)22));
            choiceModelApp22.setValue((int)n4);
            return 0;
        }
        if (string.equals((Object)COMMAND_MODEL_SET_SDS)) {
            int n5 = Integer.parseInt((String)((String)object));
            ChoiceModelApp choiceModelApp48 = (ChoiceModelApp)((Object)Framework.getHMIService().getModel((int)48));
            choiceModelApp48.setValue((int)n5);
            return 0;
        }
        return 0;
    }
}

