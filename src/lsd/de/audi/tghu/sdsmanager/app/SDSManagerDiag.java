/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.sdsmanager.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.sds.GCFContainer;
import de.audi.atip.sds.SDSCallContainer;
import de.audi.atip.statemachine.ap.SDSManagerActionProxy;
import de.audi.tghu.sdsmanager.app.AppSDSManager;
import de.audi.tghu.sdsmanager.app.SDSAdapter;
import de.audi.tghu.sdsmanager.app.SDSAudioHandler;
import de.audi.tghu.sdsmanager.app.SDSDispatcher;
import de.audi.tghu.sdsmanager.app.TemicSDSAdapter;
import java.util.ArrayList;
import java.util.StringTokenizer;

public class SDSManagerDiag
implements SwDiagnosisGateway {
    private static String[] sampleGCFCommands = new String[]{"CALL GDM:1 " + SDSCallContainer.SYSTEM_VIDEOSET + " " + GCFContainer.SYSTEM_VIDEO_APPLICATION + "=" + GCFContainer.SYSTEM_VIDEO_NAVI_DEST_FORM + " ;", "CALL GDM:2 " + SDSCallContainer.SYSTEM_APPSET + " " + GCFContainer.SYSTEM_APPLICATION_SET + "=" + GCFContainer.SYSTEM_VIDEO_MAP + " ;", "CALL GDM:3 " + SDSCallContainer.SYSTEM_APPSET + " " + GCFContainer.SYSTEM_APPLICATION_SET + "=" + GCFContainer.SYSTEM_VIDEO_TV + " ;", "CALL GDM:4 " + SDSCallContainer.SYSTEM_LISTHIDE + " ;", "CALL GDM:5 " + SDSCallContainer.SYSTEM_LISTLINEGET + " ;", "CALL GDM:6 " + SDSCallContainer.SYSTEM_LISTSHOW + " " + GCFContainer.FILE_NAME + "='testfile' " + GCFContainer.LIST_COLUMN + "='Ortho' " + GCFContainer.LIST_MODE + "=" + GCFContainer.SYSTEM_LIST_MODE_NAVI + " ;", "CALL GDM:7 " + SDSCallContainer.SYSTEM_TEXTHIGHLIGHT + " " + GCFContainer.LINE_NUMBER + "=1 ;", "CALL GDM:8 " + SDSCallContainer.NAVI_TMCREADOUT + " ;", "CALL GDM:9 " + SDSCallContainer.TUNER_TRAFFICPROGRAMREADOUT + " ;", "CALL GDM:10 " + SDSCallContainer.TUNER_TRAFFICPROGRAMSET + " " + GCFContainer.TUNER_TP_SET + "=" + GCFContainer.FALSE + " ;", "CALL GDM:11 " + SDSCallContainer.SYSTEM_VIDEOSET + " " + GCFContainer.SYSTEM_VIDEO_APPLICATION + "=" + GCFContainer.SYSTEM_VIDEO_TUNER_STATIONLIST + " ;", "CALL GDM:12 " + SDSCallContainer.SYSTEM_VIDEOSET + " " + GCFContainer.SYSTEM_VIDEO_APPLICATION + "=" + GCFContainer.SYSTEM_VIDEO_TUNER_MEMORYLIST + " ;", "CALL GDM:13 " + SDSCallContainer.NAVI_FILEINFO + " " + GCFContainer.DESTINATION_TYPE + "=" + GCFContainer.DESTINATION_TYPE_CITY + " " + GCFContainer.INPUT_MODE + "=" + GCFContainer.FULL_WORD + " ;", "CALL GDM:14 " + SDSCallContainer.SYSTEM_LANGUAGEGET + " ;", "CALL GDM:15 " + SDSCallContainer.SYSTEM_LISTLINESET + " " + GCFContainer.SYSTEM_LIST_LINE_NUMBER + "=1 ;", "CALL GDM:16 " + SDSCallContainer.SYSTEM_VIDEOGET + " ;", "CALL GDM:17 " + SDSCallContainer.SYSTEM_SESSIONSTARTEXTENDED + " ;", "CALL GDM:18 " + SDSCallContainer.SYSTEM_SESSIONWAIT + " ;"};
    private static final String[] keys = new String[]{"dialogActiveState", "waitingForActiveState", "audioActive", "videoContext", "activeApplication", "availableDevices", "registeredApplications", "registeredSDSCalls"};
    private static final String PTT = "PTT";
    private static final String PTT_LONG = "PTT_longpress";
    private static final String PTT_DBL = "PTT_doubleclick";
    private static final String VE_READOUT = "veReadout";
    private static final String LANGUAGE = "setLanguage";
    private static final String RESET_VC = "resetVideoContext";
    private static final String ENTER_VC = "enterVideoContext";
    private static final String EXIT_VC = "exitVideoContext";
    private static final String PAUSE_PHONE = "pausedByPhone";
    private static final String PAUSE_TUNER = "pausedByTuner";
    private static final String RESUME_PHONE = "resumedByPhone";
    private static final String RESUME_TUNER = "resumedByTuner";
    private static final String GCF_CMD = "gcfCommand";
    private static final String SAMPLE_GCF_CMD = "sampleGCFCommand";
    private static final String WAIT_AND_PAUSE = "waitAndPause";
    private static final String WAIT_SESSION = "waitSession";
    private static final String PAUSE_CONNECTION = "pauseConnection";
    private static final String STOP_CONNECTION = "stopConnection";
    private static final String ABOVE_SPEED_LIMIT = "aboveUpperThreshold";
    private static final String BELOW_SPEED_LIMIT = "belowLowerThreshold";
    private static String[] commands = new String[]{"PTT", "PTT_longpress", "PTT_doubleclick", "veReadout", "setLanguage", "resetVideoContext", "enterVideoContext", "exitVideoContext", "pausedByPhone", "pausedByTuner", "resumedByPhone", "resumedByTuner", "gcfCommand", "sampleGCFCommand", "waitAndPause", "waitSession", "pauseConnection", "stopConnection", "aboveUpperThreshold", "belowLowerThreshold"};

    public int getId() {
        return AppSDSManager.getInstance().getId();
    }

    public String[] getKeys() {
        return keys;
    }

    public String getName() {
        return "AppSDSManager";
    }

    public Object getValue(String string) {
        AppSDSManager appSDSManager = AppSDSManager.getInstance();
        SDSDispatcher sDSDispatcher = SDSDispatcher.getInstance();
        if (string.equals("dialogActiveState")) {
            return new Boolean(appSDSManager.getDialogActiveState());
        }
        if (string.equals("waitingForActiveState")) {
            return new Boolean(appSDSManager.getWaitForActiveState());
        }
        if (string.equals("audioActive")) {
            return new Boolean(SDSAudioHandler.getInstance().getSDSAudioActive());
        }
        if (string.equals("videoContext")) {
            return sDSDispatcher.retrieveVideoContext();
        }
        if (string.equals("videoContextID")) {
            return new Integer(sDSDispatcher.retrieveVideoContextID());
        }
        if (string.equals("availableDevices")) {
            return SDSAdapter.getInstance().devices;
        }
        if (string.equals("registeredApplications")) {
            return sDSDispatcher.getRegisteredApplications();
        }
        if (string.equals("registeredSDSCalls")) {
            return sDSDispatcher.getSDSCallIDs();
        }
        return null;
    }

    public String[] getCommands() {
        return commands;
    }

    public int processCommand(String string, Object object) {
        AppSDSManager appSDSManager = AppSDSManager.getInstance();
        TemicSDSAdapter temicSDSAdapter = (TemicSDSAdapter)SDSAdapter.getInstance();
        SDSAudioHandler sDSAudioHandler = SDSAudioHandler.getInstance();
        SDSManagerActionProxy sDSManagerActionProxy = Framework.getSDSVCHandler();
        try {
            String[] stringArray = SDSManagerDiag.parseArgs(object.toString());
            if (string.equals(PTT)) {
                appSDSManager.keyPressed(140001);
                appSDSManager.keyReleased(140001);
            } else if (string.equals(PTT_LONG)) {
                appSDSManager.keyPressed(140002);
                SDSManagerDiag.waitForPTT();
                appSDSManager.keyReleased(140002);
            } else if (string.equals(PTT_DBL)) {
                appSDSManager.keyPressed(140003);
                appSDSManager.keyReleased(140003);
            } else if (string.equals(PAUSE_PHONE)) {
                temicSDSAdapter.sendSDSEvent(GCFContainer.PAUSE.id, GCFContainer.SYSTEM_VIDEO_PHONE.id);
            } else if (string.equals(PAUSE_PHONE)) {
                temicSDSAdapter.sendSDSEvent(GCFContainer.PAUSE.id, GCFContainer.SYSTEM_VIDEO_TUNER.id);
            } else if (string.equals(RESUME_PHONE)) {
                temicSDSAdapter.sendSDSResumeEvent(GCFContainer.SYSTEM_VIDEO_PHONE.id, true);
            } else if (string.equals(RESUME_TUNER)) {
                temicSDSAdapter.sendSDSResumeEvent(GCFContainer.SYSTEM_VIDEO_TUNER.id, false);
            } else if (string.equals(LANGUAGE)) {
                int n = Integer.parseInt(stringArray[0]);
                appSDSManager.setLanguage(n);
            } else if (string.equals(RESET_VC)) {
                sDSManagerActionProxy.resetVideoContext();
            } else if (string.equals(ENTER_VC)) {
                int n = Integer.parseInt(stringArray[0]);
                sDSManagerActionProxy.enterVideoContext(n);
            } else if (string.equals(EXIT_VC)) {
                int n = Integer.parseInt(stringArray[0]);
                sDSManagerActionProxy.exitVideoContext(n);
            } else if (string.equals(GCF_CMD)) {
                String string2 = stringArray[0];
                temicSDSAdapter.gcfCommand(string2);
            } else if (string.equals(SAMPLE_GCF_CMD)) {
                String string3 = sampleGCFCommands[Integer.parseInt(stringArray[0]) - 1];
                temicSDSAdapter.gcfCommand(string3);
            } else if (string.equals(WAIT_AND_PAUSE)) {
                int n = Integer.parseInt(stringArray[0]);
                sDSAudioHandler.initTimeAudioRequest();
                String string4 = "CALL GDM:16 " + SDSCallContainer.SYSTEM_SESSIONWAIT + " ;";
                temicSDSAdapter.gcfCommand(string4);
                Thread.sleep(2000L);
                sDSAudioHandler.pauseConnection(n);
            } else if (string.equals(WAIT_SESSION)) {
                String string5 = "CALL GDM:16 " + SDSCallContainer.SYSTEM_SESSIONWAIT + " ;";
                sDSAudioHandler.initTimeAudioRequest();
                temicSDSAdapter.gcfCommand(string5);
            } else if (string.equals(PAUSE_CONNECTION)) {
                int n = Integer.parseInt(stringArray[0]);
                sDSAudioHandler.pauseConnection(n);
            } else if (string.equals(STOP_CONNECTION)) {
                int n = Integer.parseInt(stringArray[0]);
                sDSAudioHandler.stopConnection(n);
            } else if (string.equals(VE_READOUT)) {
                temicSDSAdapter.sendSDSEvent(GCFContainer.VE_READOUT.id);
            } else if (string.equals(ABOVE_SPEED_LIMIT)) {
                temicSDSAdapter.exceedsUpperThreshold();
            } else if (string.equals(BELOW_SPEED_LIMIT)) {
                temicSDSAdapter.belowLowerThreshold();
            } else {
                return -10;
            }
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
        return 0;
    }

    private static String[] parseArgs(String string) {
        StringTokenizer stringTokenizer = new StringTokenizer(string, ", ");
        ArrayList arrayList = new ArrayList();
        while (stringTokenizer.hasMoreTokens()) {
            arrayList.add(stringTokenizer.nextToken());
        }
        return (String[])(Object)arrayList.toArray(new String[arrayList.size()]);
    }

    static void waitForPTT() {
        System.out.println("waitForPTT: Waiting 1000 msecs for PTT longpress... ");
        try {
            Thread.sleep(1100L);
        }
        catch (InterruptedException interruptedException) {
            System.err.println("Ignored exception: " + interruptedException);
        }
        System.out.print("waitForPTT: Finished! ");
    }
}

