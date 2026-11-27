/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.HMIApplication;
import de.audi.atip.hmi.model.ChoiceListener;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ButtonModelGUI;
import de.audi.atip.hmi.modelaccess.ChoiceModelApp;
import de.audi.atip.log.LogChannel;
import de.audi.atip.msg.MessageDistributor;
import de.audi.atip.msg.MessageListener;
import de.audi.atip.power.PowerEventListener;
import de.audi.atip.statemachine.ap.EngineeringActionProxy;
import de.audi.atip.timer.Timer;
import de.audi.atip.timer.TimerListener;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.redengineering.app.BundlesInfo;
import de.audi.tghu.redengineering.app.InfotainmentRecorderHandler;
import de.audi.tghu.redengineering.app.Most;
import de.audi.tghu.redengineering.app.OnOffMenu;
import de.audi.tghu.redengineering.app.SystemInfo;
import de.audi.tghu.swdl.app.SWDLModelBank;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.tools.version.DSIVersionChecker;
import de.audi.tghu.tools.version.DSIVersionInfo;
import java.io.BufferedReader;
import java.io.File;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import org.osgi.framework.BundleContext;

public class EngineeringApp
implements HMIApplication,
EngineeringActionProxy,
MessageListener,
PowerEventListener,
ListListener,
ChoiceListener,
TimerListener {
    public static final long upTimeStart = System.currentTimeMillis();
    public static final int MODULE_ID = 13;
    static final int OFF_VALUE = 0;
    static final int ON_VALUE = 1;
    static final int ERROR_VALUE = 2;
    static LogChannel logDSI;
    static LogChannel logHMI;
    static LogChannel logMain;
    static SWDLModelBank modelPool;
    static boolean progressPopUpVisible;
    static boolean hmiActive;
    private static final float[] factors;
    private static final float[] minDurationsPageflip;
    private static final float[] maxDurationsPageflip;
    private static final float[] minDurationsMenuCursor;
    private static final float[] maxDurationsMenuCursor;
    private static final float[] minDurationsComboMorph;
    private static final float[] maxDurationsComboMorph;
    private static final float[] minDurationsComboCursor;
    private static final float[] maxDurationsComboCursor;
    private static final float[] minDurationsAppChange;
    private static final float[] maxDurationsAppChange;
    private static final float[] minDurationsRotaryCursor;
    private static final float[] maxDurationsRotaryCursor;
    private static final float[] minStepsPageflip;
    private static final float[] maxStepsPageflip;
    private static final float[] minStepsMenuCursor;
    private static final float[] maxStepsMenuCursor;
    private static final float[] minStepsComboMorph;
    private static final float[] maxStepsComboMorph;
    private static final float[] minStepsComboCursor;
    private static final float[] maxStepsComboCursor;
    private static final float[] minStepsRotaryCursor;
    private static final float[] maxStepsRotaryCursor;
    private static final float[] initialDelays;
    private static int[][] animationSelections;
    private static int[] animationMapping;
    BundlesInfo bundlesInfo;
    Most mostHandler;
    OnOffMenu onOff;
    SystemInfo systemInfo;
    static InfotainmentRecorderHandler irc;
    private Timer upTimeTimer;
    private Timer memPollTimer;
    private Timer messageTimer;

    public EngineeringApp(BundleContext bundleContext) {
        logDSI = Framework.getLogChannel("App.Engineering.DSI");
        logHMI = Framework.getLogChannel("App.Engineering.HMI");
        logMain = Framework.getLogChannel("App.Engineering.Main");
        modelPool = SwdlApp.modelPool;
        this.mostHandler = new Most();
        this.bundlesInfo = new BundlesInfo(bundleContext);
        this.systemInfo = new SystemInfo();
        this.onOff = new OnOffMenu();
        irc = InfotainmentRecorderHandler.getInstance();
        this.setListenerForAnimationModels();
        this.setInitialAnimationValues(0);
        EngineeringApp.modelPool.swdlApplConfigList.setMaxRows(100);
        EngineeringApp.modelPool.swdlApplConfigList.setMaxColumns(2);
        EngineeringApp.modelPool.engShowDeveloperMenuChoice.setValue(0);
        EngineeringApp.modelPool.engActivateGreenEngMenuButton.setButtonListener(this);
        EngineeringApp.modelPool.engDeleteJxeButton.setButtonListener(this);
        EngineeringApp.modelPool.engInstallJxeButton.setButtonListener(this);
    }

    public void addMessageDistributor(MessageDistributor messageDistributor) {
    }

    public void cancelTimer(Timer timer) {
    }

    public void fireTimer(Timer timer) {
        if (timer.equals(this.upTimeTimer)) {
            long l = System.currentTimeMillis();
            long l2 = l - upTimeStart;
            long l3 = l2 / 1000L;
            long l4 = l3 / 60L;
            int n = (int)l4 / 60;
            l3 -= l4 * 60L;
            l4 -= (long)(n * 60);
            StringBuffer stringBuffer = new StringBuffer();
            if (n == 0) {
                stringBuffer.append("00");
            } else if (n < 10) {
                stringBuffer.append("0");
                stringBuffer.append(n);
            } else {
                stringBuffer.append(n);
            }
            stringBuffer.append(":");
            if (l4 == 0L) {
                stringBuffer.append("00");
            } else if (l4 < 10L) {
                stringBuffer.append("0");
                stringBuffer.append(l4);
            } else {
                stringBuffer.append(l4);
            }
            stringBuffer.append(":");
            if (l3 < 10L) {
                stringBuffer.append("0");
                stringBuffer.append(l3);
            } else {
                stringBuffer.append(l3);
            }
            String string = stringBuffer.toString();
            EngineeringApp.modelPool.swdlSwRunningTimeLabel.setText(string);
            EngineeringApp.modelPool.engModeParamOpTimeLabel.setText(string);
        } else if (timer.equals(this.memPollTimer)) {
            if (SystemInfo.useOfStatusLabelAllowed) {
                String string = this.systemInfo.updateSystemMemory();
                Framework.getSysApp().getModelBank().tunDabDebugInfoLabel.setText(string);
            }
        } else if (timer.equals(this.messageTimer)) {
            Framework.getHMIService().removePopup(14);
        }
    }

    public int getId() {
        return 13;
    }

    public HMIModel getModel(int n) {
        return modelPool.getModel(n);
    }

    public HMIModel[] getModels() {
        return new HMIModel[0];
    }

    public ButtonModelGUI getVirtualButton(int n) {
        return null;
    }

    public ButtonModelGUI[] getVirtualButtons() {
        return null;
    }

    public void hmiActivated() {
        logHMI.log(1000000, 0x110016);
        hmiActive = true;
        this.mostHandler.hmiActivated();
        this.onOff.hmiActivated();
        if (this.upTimeTimer == null) {
            this.upTimeTimer = new Timer("Uptime", 1000L, false, this);
        }
        this.upTimeTimer.restart();
        this.bundlesInfo.updateDetectedBundles();
        this.systemInfo.fillSwAuthorizationList();
        this.systemInfo.fillParameter();
    }

    public void hmiDeactivated() {
        logHMI.log(1000000, 0x110017);
        hmiActive = false;
    }

    public void itemFocused(int n, int n2, int n3) {
    }

    private void changeAnimationValues(int n, int n2) {
        ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)this.getModel(n));
        choiceModelApp.setValue(n2);
        this.adjustSelections(n, n2);
        this.setNewAnimationParameters();
    }

    private void setNewAnimationParameters() {
        int n = EngineeringApp.modelPool.animationTypeChoice.getValue();
        int n2 = animationMapping[n];
        int[] nArray = animationSelections[n2];
        float[] fArray = new float[6];
        fArray[0] = factors[nArray[0]] + 2.0f;
        int n3 = nArray[3];
        int n4 = nArray[4];
        int n5 = nArray[1];
        int n6 = nArray[2];
        switch (n2) {
            case 0: {
                fArray[3] = minDurationsPageflip[n3];
                fArray[4] = maxDurationsPageflip[n4];
                fArray[1] = minStepsPageflip[n5];
                fArray[2] = maxStepsPageflip[n6];
                break;
            }
            case 1: {
                fArray[3] = minDurationsMenuCursor[n3];
                fArray[4] = maxDurationsMenuCursor[n4];
                fArray[1] = minStepsMenuCursor[n5];
                fArray[2] = maxStepsMenuCursor[n6];
                break;
            }
            case 2: {
                fArray[3] = minDurationsComboMorph[n3];
                fArray[4] = maxDurationsComboMorph[n4];
                fArray[1] = minStepsComboMorph[n5];
                fArray[2] = maxStepsComboMorph[n6];
                break;
            }
            case 3: {
                fArray[3] = minDurationsComboCursor[n3];
                fArray[4] = maxDurationsComboCursor[n4];
                fArray[1] = minStepsComboCursor[n5];
                fArray[2] = maxStepsComboCursor[n6];
                break;
            }
            case 4: {
                fArray[3] = minDurationsAppChange[n3];
                fArray[4] = maxDurationsAppChange[n4];
                break;
            }
            case 6: {
                fArray[3] = minDurationsRotaryCursor[n3];
                fArray[4] = maxDurationsRotaryCursor[n4];
                fArray[1] = minStepsRotaryCursor[n5];
                fArray[2] = maxStepsRotaryCursor[n6];
                break;
            }
            default: {
                logHMI.log(10000, 0x110018);
            }
        }
        fArray[5] = initialDelays[nArray[5]];
    }

    private void adjustSelections(int n, int n2) {
        int n3 = EngineeringApp.modelPool.animationTypeChoice.getValue();
        int n4 = animationMapping[n3];
        int[] nArray = animationSelections[n4];
        switch (n) {
            case 170031: {
                nArray[0] = n2;
                break;
            }
            case 170034: {
                nArray[3] = n2;
                break;
            }
            case 170035: {
                nArray[1] = n2;
                break;
            }
            case 170033: {
                nArray[2] = n2;
                break;
            }
            default: {
                logHMI.log(10000000, 0x110019, (long)n);
            }
        }
    }

    public void itemReleased(int n, int n2, int n3) {
    }

    public void itemSelected(int n, int n2, int n3) {
        if (n >= 170001 && n <= 170030) {
            ChoiceModelApp choiceModelApp = (ChoiceModelApp)((Object)this.getModel(n));
            choiceModelApp.setValue(n2);
        } else {
            switch (n) {
                case 170036: {
                    this.setInitialAnimationValues(n2);
                    break;
                }
                case 170031: {
                    this.changeAnimationValues(n, n2);
                    break;
                }
                case 170034: {
                    this.changeAnimationValues(n, n2);
                    break;
                }
                case 170033: {
                    this.changeAnimationValues(n, n2);
                    break;
                }
                case 170035: {
                    this.changeAnimationValues(n, n2);
                    break;
                }
                default: {
                    logMain.log(100000, 0x11001A, (long)n);
                }
            }
        }
    }

    public void keyPressed(int n) {
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
        switch (n) {
            case 170173:
                Framework.getSysApp().getModelBank().greenEngineeringModeChoice.setValue(0);
                break;
            case 170172:
                String string = System.getProperty("DevJXEPath");
                if (string != null) {
                    this.deleteJXE(string);
                }
                break;
            case 170175:
                String string2 = System.getProperty("DevJXEPath");
                if (string2 != null) {
                    this.installJXE(string2);
                }
                break;
            default:
        }
    }

    private void startMessageTimer() {
        if (this.messageTimer == null) {
            this.messageTimer = new Timer(5000L, true, this);
        }
        this.messageTimer.restart();
    }

    public void popupHidden(int n) {
    }

    public void popupRemoved(int n) {
    }

    public void popupVisible(int n) {
    }

    public void processMessage(int n) {
        if (Framework.getStartupManager().isDownloadActive()) {
            return;
        }
        if (n == 46) {
        } else if (n == 4) {
            if (!System.getProperty("ReleaseLabel").startsWith("Integration")) {
                HMITerminalRegistry.setUnsupportedDevelopmentBuild(true);
                Framework.getLogChannel("Benchmark").log(1000, 0x11001B);
                EngineeringApp.modelPool.engShowDeveloperMenuChoice.setValue(1);
            }
            DSIVersionChecker dSIVersionChecker = DSIVersionChecker.getInstance();
            DSIVersionInfo dSIVersionInfo = dSIVersionChecker.evaluate();
            ListCell[] listCellArray = new ListCell[2];
            listCellArray[0] = new TextListCell("EB Label");
            listCellArray[1] = new TextListCell(dSIVersionInfo.jxeReleaseLabel);
            EngineeringApp.modelPool.swdlApplConfigList.addRow(listCellArray);
            listCellArray = new ListCell[2];
            listCellArray[0] = new TextListCell("HB Label");
            listCellArray[1] = new TextListCell(dSIVersionInfo.dsiSource);
            EngineeringApp.modelPool.swdlApplConfigList.addRow(listCellArray);
            listCellArray = new ListCell[2];
            listCellArray[0] = new TextListCell("Checksum");
            listCellArray[1] = new TextListCell(dSIVersionInfo.checkSumManifest);
            EngineeringApp.modelPool.swdlApplConfigList.addRow(listCellArray);
            for (int i = 0; i < dSIVersionInfo.dsiInstanceInfo.length; ++i) {
                String string = dSIVersionInfo.dsiInstanceInfo[i][0];
                if (string == null) continue;
                string = string.substring(3, string.length() - 4);
                listCellArray = new ListCell[2];
                listCellArray[0] = new TextListCell(string);
                listCellArray[1] = new TextListCell(dSIVersionInfo.dsiInstanceInfo[i][1] + "/" + dSIVersionInfo.dsiInstanceInfo[i][2]);
                EngineeringApp.modelPool.swdlApplConfigList.addRow(listCellArray);
            }
            this.startMemPollTimer();
            this.hmiActivated();
        }
    }

    public void startMemPollTimer() {
        if (this.memPollTimer == null) {
            this.memPollTimer = new Timer("MemoryPollTimer", 5000L, false, this);
        }
        this.memPollTimer.restart();
    }

    public void processPowerEvent(int n) {
    }

    public void screenHidden(int n) {
    }

    public void screenVisible(int n) {
    }

    public void swDlEnter() {
    }

    public void swDlExit() {
    }

    public void updateDetectedBundles() {
        this.bundlesInfo.updateDetectedBundles();
    }

    private void setInitialAnimationValues(int n) {
        EngineeringApp.modelPool.animationTypeChoice.setValue(n);
        int[] nArray = animationSelections[animationMapping[n]];
        EngineeringApp.modelPool.animationFactorChoice.setValue(nArray[0]);
        EngineeringApp.modelPool.animationMinDurationChoice.setValue(nArray[3]);
        EngineeringApp.modelPool.animationMinStepChoice.setValue(nArray[1]);
        EngineeringApp.modelPool.animationMaxStepChoice.setValue(nArray[2]);
    }

    private void setListenerForAnimationModels() {
        EngineeringApp.modelPool.animationTypeChoice.setChoiceListener(this);
        EngineeringApp.modelPool.animationFactorChoice.setChoiceListener(this);
        EngineeringApp.modelPool.animationMinDurationChoice.setChoiceListener(this);
        EngineeringApp.modelPool.animationMinStepChoice.setChoiceListener(this);
        EngineeringApp.modelPool.animationMaxStepChoice.setChoiceListener(this);
        EngineeringApp.modelPool.ani2l1Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani2l2Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani2l3Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani2l4Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani2l5Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani2l6Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani3l1Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani3l2Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani3l3Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani3l4Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani3l5Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani3l6Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani4l1Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani4l2Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani4l3Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani4l4Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani4l5Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani4l6Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani5l1Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani5l2Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani5l3Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani5l4Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani5l5Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani5l6Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani6l1Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani6l2Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani6l3Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani6l4Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani6l5Choice.setChoiceListener(this);
        EngineeringApp.modelPool.ani6l6Choice.setChoiceListener(this);
    }

    private void deleteJXE(String string) {
        File file = new File(string + "/lsd.jxe");
        File file2 = new File(string + "/lsd2.jxe");
        if (file.exists()) {
            file.delete();
        }
        if (file2.exists()) {
            file2.delete();
        }
    }

    private String getSourcePath() {
        if (Framework.isWindows()) {
            return "c:\\HBextended\\source\\lsd.jxe";
        }
        String string = null;
        File file = new File("/fs/usb0/lsd.jxe");
        if (file.exists()) {
            string = "/fs/usb0/lsd.jxe";
        } else {
            file = new File("/fs/sd0/lsd.jxe");
            if (file.exists()) {
                string = "/fs/sd0/lsd.jxe";
            } else {
                file = new File("/fs/sd1/lsd.jxe");
                if (file.exists()) {
                    string = "/fs/sd1/lsd.jxe";
                }
            }
        }
        return string;
    }

    private void installJXE(String string) {
        String string2 = string + "/lsd.jxe";
        File file = new File(string2);
        if (file.exists()) {
            file.delete();
            this.copyJXE(this.getSourcePath(), string + "/lsd2.jxe");
        } else {
            File file2 = new File(this.getSourcePath(), string + "/lsd2.jxe");
            if (file2.exists()) {
                file2.delete();
            }
            this.copyJXE(this.getSourcePath(), string2);
        }
    }

    private void copyJXE(String string, String string2) {
        File file = new File(string);
        if (file.exists()) {
            StringBuffer stringBuffer = new StringBuffer();
            stringBuffer.append("/bin/cp -V ");
            stringBuffer.append(string);
            stringBuffer.append(" ");
            stringBuffer.append(string2);
            String string3 = stringBuffer.toString();
            if (Framework.isWindows()) {
                string3 = "cp c:\\HBextended\\source\\lsd.jxe c:\\HBextended\\lsd.jxe";
            }
            System.out.println("Copy command: " + string3);
            Thread thread = new Thread(new ProcessExecuter(string3));
            thread.run();
        }
    }

    static {
        factors = new float[]{2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
        minDurationsPageflip = new float[]{200.0f, 250.0f, 300.0f, 350.0f, 400.0f, 450.0f};
        maxDurationsPageflip = new float[]{300.0f, 350.0f, 400.0f, 450.0f, 500.0f, 550.0f};
        minDurationsMenuCursor = new float[]{80.0f, 100.0f, 120.0f, 140.0f, 160.0f, 180.0f};
        maxDurationsMenuCursor = new float[]{160.0f, 180.0f, 200.0f, 220.0f, 240.0f, 260.0f};
        minDurationsComboMorph = new float[]{80.0f, 100.0f, 120.0f, 140.0f, 160.0f, 180.0f};
        maxDurationsComboMorph = new float[]{240.0f, 260.0f, 280.0f, 300.0f, 320.0f, 340.0f};
        minDurationsComboCursor = new float[]{80.0f, 100.0f, 120.0f, 140.0f, 160.0f, 180.0f};
        maxDurationsComboCursor = new float[]{100.0f, 120.0f, 140.0f, 160.0f, 180.0f, 200.0f};
        minDurationsAppChange = new float[]{200.0f, 250.0f, 300.0f, 350.0f, 400.0f, 450.0f};
        maxDurationsAppChange = new float[]{300.0f, 350.0f, 400.0f, 450.0f, 500.0f, 550.0f};
        minDurationsRotaryCursor = new float[]{60.0f, 80.0f, 100.0f, 120.0f, 140.0f, 160.0f};
        maxDurationsRotaryCursor = new float[]{140.0f, 160.0f, 180.0f, 200.0f, 220.0f, 240.0f};
        minStepsPageflip = new float[]{5.0f, 10.0f, 15.0f, 20.0f, 25.0f, 30.0f};
        maxStepsPageflip = new float[]{6.0f, 7.0f, 8.0f, 9.0f, 10.0f, 11.0f};
        minStepsMenuCursor = new float[]{1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f};
        maxStepsMenuCursor = new float[]{3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
        minStepsComboMorph = new float[]{5.0f, 10.0f, 15.0f, 20.0f, 25.0f, 30.0f};
        maxStepsComboMorph = new float[]{2.0f, 2.3f, 2.6f, 2.9f, 3.2f, 3.5f};
        minStepsComboCursor = new float[]{12.0f, 15.0f, 18.0f, 21.0f, 24.0f, 27.0f};
        maxStepsComboCursor = new float[]{2.0f, 2.3f, 2.6f, 2.9f, 3.2f, 3.5f};
        minStepsRotaryCursor = new float[]{2.6f, 2.9f, 3.2f, 3.5f, 3.8f, 4.1f};
        maxStepsRotaryCursor = new float[]{2.0f, 2.3f, 2.6f, 2.9f, 3.2f, 3.5f};
        initialDelays = new float[]{1.0f, 10.0f, 20.0f, 40.0f, 60.0f, 80.0f};
        animationSelections = new int[32][6];
        animationMapping = new int[6];
        EngineeringApp.animationMapping[0] = 0;
        EngineeringApp.animationMapping[1] = 1;
        EngineeringApp.animationMapping[2] = 2;
        EngineeringApp.animationMapping[3] = 3;
        EngineeringApp.animationMapping[4] = 4;
        EngineeringApp.animationMapping[5] = 6;
        EngineeringApp.animationSelections[0] = new int[6];
        EngineeringApp.animationSelections[0][0] = 3;
        EngineeringApp.animationSelections[0][3] = 2;
        EngineeringApp.animationSelections[0][4] = 2;
        EngineeringApp.animationSelections[0][1] = 1;
        EngineeringApp.animationSelections[0][2] = 3;
        EngineeringApp.animationSelections[0][5] = 0;
        EngineeringApp.animationSelections[1] = new int[6];
        EngineeringApp.animationSelections[1][0] = 1;
        EngineeringApp.animationSelections[1][3] = 1;
        EngineeringApp.animationSelections[1][4] = 2;
        EngineeringApp.animationSelections[1][1] = 2;
        EngineeringApp.animationSelections[1][2] = 2;
        EngineeringApp.animationSelections[1][5] = 0;
        EngineeringApp.animationSelections[2] = new int[6];
        EngineeringApp.animationSelections[2][0] = 0;
        EngineeringApp.animationSelections[2][3] = 1;
        EngineeringApp.animationSelections[2][4] = 0;
        EngineeringApp.animationSelections[2][1] = 2;
        EngineeringApp.animationSelections[2][2] = 2;
        EngineeringApp.animationSelections[2][5] = 0;
        EngineeringApp.animationSelections[3] = new int[6];
        EngineeringApp.animationSelections[3][0] = 0;
        EngineeringApp.animationSelections[3][3] = 1;
        EngineeringApp.animationSelections[3][4] = 1;
        EngineeringApp.animationSelections[3][1] = 2;
        EngineeringApp.animationSelections[3][2] = 0;
        EngineeringApp.animationSelections[3][5] = 0;
        EngineeringApp.animationSelections[4] = new int[6];
        EngineeringApp.animationSelections[4][0] = 0;
        EngineeringApp.animationSelections[4][3] = 2;
        EngineeringApp.animationSelections[4][4] = 2;
        EngineeringApp.animationSelections[4][1] = 0;
        EngineeringApp.animationSelections[4][2] = 0;
        EngineeringApp.animationSelections[4][5] = 0;
        EngineeringApp.animationSelections[6] = new int[6];
        EngineeringApp.animationSelections[6][0] = 0;
        EngineeringApp.animationSelections[6][3] = 0;
        EngineeringApp.animationSelections[6][4] = 3;
        EngineeringApp.animationSelections[6][1] = 3;
        EngineeringApp.animationSelections[6][2] = 0;
        EngineeringApp.animationSelections[6][5] = 0;
    }

    private class ProcessExecuter
    implements Runnable {
        private String command;

        public ProcessExecuter(String string) {
            this.command = string;
        }

        public void run() {
            Runtime runtime = Runtime.getRuntime();
            try {
                Framework.getSysApp().getModelBank().messageScreenMessageLabel.setText("Execute command:\n" + this.command + "\nPlease be patient!");
                Framework.getHMIService().showPopup(14);
                EngineeringApp.this.startMessageTimer();
                Process process = runtime.exec(this.command);
                Thread thread = new Thread(new ProcessReader(process, true));
                thread.start();
                Thread thread2 = new Thread(new ProcessReader(process, false));
                thread2.start();
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
        }
    }

    private class ProcessReader
    implements Runnable {
        private Process pr;
        private boolean err;

        public ProcessReader(Process process, boolean bl) {
            this.pr = process;
            this.err = bl;
        }

        public void run() {
            InputStream inputStream = this.err ? this.pr.getErrorStream() : this.pr.getInputStream();
            BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(inputStream));
            String string;
            try {
                while ((string = bufferedReader.readLine()) != null) {
                    System.out.println(string);
                    Thread.sleep(1000L);
                    Framework.getSysApp().getModelBank().messageScreenMessageLabel.setText(string);
                }
            }
            catch (IOException iOException) {
                iOException.printStackTrace();
            }
            catch (InterruptedException interruptedException) {
                interruptedException.printStackTrace();
            }
        }
    }
}

