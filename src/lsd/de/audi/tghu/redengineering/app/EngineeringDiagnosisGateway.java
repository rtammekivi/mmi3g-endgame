/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.redengineering.app.BundlesInfo;
import de.audi.tghu.redengineering.app.EngineeringActivator;
import de.audi.tghu.redengineering.app.EngineeringApp;
import de.audi.tghu.redengineering.app.SystemInfo;
import de.audi.tghu.redengineering.app.ie.IEApplication;
import de.audi.tghu.tools.version.DSIVersionChecker;
import de.audi.tghu.tools.version.DSIVersionInfo;
import java.io.File;

public class EngineeringDiagnosisGateway
implements SwDiagnosisGateway {
    private static final String CMD_EXPORT = "export";
    private static final String CMD_USER_IMPORT = "user.import";
    private static final String CMD_SHOW_IMPORT_POPUP = "show.import.popup";
    private static final String CMD_IMPORT_FINISHED = "import.finished_boolean";
    private static final String CMD_EXPORT_FINISHED = "export.finished_boolean";
    private static final String CMD_SET_FIDS = "irc.setFids";
    private static final String CMD_SET_TRIG = "irc.setTriggers";
    private static final String CMD_SET_DISPLAY_FLAG = "setDisplayFlag";
    private String[] keys = new String[]{"DSIAudiomanagement_found", "DSISwDownload_found", "isAudible", "hasAudioConnection", "hmiActive", "ModelBank", "infoSystem", "infoDSI", "infoSW", "infoDetectedBundles", "getFreeMem", "getCPULoad", "getDisplayFlag"};
    private String[] cmds = new String[]{"irc.setFids", "irc.setTriggers", "export", "user.import", "show.import.popup", "import.finished_boolean", "export.finished_boolean", "irc.setTriggers", "setDisplayFlag"};
    private final EngineeringApp engApp;

    EngineeringDiagnosisGateway(EngineeringApp engineeringApp) {
        this.engApp = engineeringApp;
    }

    public int getId() {
        return this.engApp.getId();
    }

    public String[] getKeys() {
        return this.keys;
    }

    public String getName() {
        return "AppEngineering";
    }

    public Object getValue(String string) {
        if (string.equals((Object)"hmiActive")) {
            return EngineeringApp.hmiActive ? Boolean.TRUE : Boolean.FALSE;
        }
        if (string.equals((Object)"ModelBank")) {
            return EngineeringApp.modelPool;
        }
        if (string.equals((Object)"infoDSI")) {
            StringBuffer stringBuffer = new StringBuffer();
            DSIVersionInfo dSIVersionInfo = DSIVersionChecker.getInstance().getVersionInfo();
            stringBuffer.append((String)"Service adapter versions:;");
            for (int i = 0; i < dSIVersionInfo.dsiInstanceInfo.length; ++i) {
                String string2 = dSIVersionInfo.dsiInstanceInfo[i][0];
                if (string2 == null) continue;
                stringBuffer.append((String)string2);
                stringBuffer.append((String)"\t");
                stringBuffer.append((String)(dSIVersionInfo.dsiInstanceInfo[i][1] + "/" + dSIVersionInfo.dsiInstanceInfo[i][2]));
                stringBuffer.append((String)";");
            }
            return stringBuffer.toString();
        }
        if (string.equals((Object)"infoSystem")) {
            return SystemInfo.sysInfo;
        }
        if (string.equals((Object)"infoSW")) {
            StringBuffer stringBuffer = new StringBuffer();
            DSIVersionInfo dSIVersionInfo = DSIVersionChecker.getInstance().getVersionInfo();
            if (!dSIVersionInfo.checkSumMatch) {
                stringBuffer.append((String)"DSI mismatch;");
            } else {
                stringBuffer.append((String)"DSI match;");
            }
            stringBuffer.append((String)"DSI Version:\t\t");
            stringBuffer.append((String)dSIVersionInfo.dsiBundleVersion3Soft);
            stringBuffer.append((String)";");
            stringBuffer.append((String)"DSI Checksum:\t");
            stringBuffer.append((String)dSIVersionInfo.checkSumManifest);
            stringBuffer.append((String)";");
            stringBuffer.append((String)"DSI Source\t\t");
            stringBuffer.append((String)dSIVersionInfo.dsiSource);
            stringBuffer.append((String)";");
            stringBuffer.append((String)"DSI Build\t\t\t");
            stringBuffer.append((String)dSIVersionInfo.dsiBuild);
            stringBuffer.append((String)";");
            stringBuffer.append((String)"3Soft Label\t\t");
            stringBuffer.append((String)dSIVersionInfo.jxeReleaseLabel);
            String string3 = stringBuffer.toString();
            return string3;
        }
        if (string.equals((Object)"infoDetectedBundles")) {
            EngineeringActivator.engApp.bundlesInfo.updateDetectedBundles();
            return BundlesInfo.bundleDiag;
        }
        if (string.equals((Object)"getFreeMem")) {
            int n = this.engApp.systemInfo.getFreeMem();
            return this.engApp.systemInfo.getMemoryValue((long)((long)n)) + this.engApp.systemInfo.getUnit((long)((long)n));
        }
        if (string.equals((Object)"getCPULoad")) {
            return "" + this.engApp.systemInfo.getCPULoad() + "%";
        }
        if (string.equals((Object)"getDisplayFlag")) {
            return "" + this.engApp.systemInfo.getFlagMemCPU();
        }
        return null;
    }

    public String[] getCommands() {
        return this.cmds;
    }

    public int processCommand(String string, Object object) {
        if (CMD_EXPORT.equals((Object)string)) {
            return this.processCmdExport((Object)object);
        }
        if (CMD_USER_IMPORT.equals((Object)string)) {
            return this.processCmdUserTriggeredImport();
        }
        if (CMD_SHOW_IMPORT_POPUP.equals((Object)string)) {
            return this.processShowImportPopup();
        }
        if (CMD_IMPORT_FINISHED.equals((Object)string)) {
            return this.processImportFinished((Object)object);
        }
        if (CMD_EXPORT_FINISHED.equals((Object)string)) {
            return this.processExportFinished((Object)object);
        }
        if (CMD_SET_FIDS.equals((Object)string)) {
            return this.processSetFids();
        }
        if (CMD_SET_TRIG.equals((Object)string)) {
            return this.processSetTriggers();
        }
        if (CMD_SET_DISPLAY_FLAG.equals((Object)string)) {
            int n = 0;
            try {
                if (object instanceof String) {
                    n = Integer.parseInt((String)((String)object));
                }
            }
            catch (Exception exception) {
                n = 0;
            }
            this.engApp.systemInfo.setFlagMemCPU((int)n);
            return 0;
        }
        return -10;
    }

    private int processCmdExport(Object object) {
        System.err.println((String)("EngineeringDiagnosisGateway.processCmdExport( " + object + " )"));
        try {
            File file = new File((String)System.getProperty((String)"java.io.tmpdir"));
            String string = new File((File)file, (String)"addressbook").getAbsolutePath();
            IEApplication.diagnoseInstance.addressbookHandler.createBackupFileResult((String)string, (boolean)true);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processCmdUserTriggeredImport() {
        System.err.println((String)"EngineeringDiagnosisGateway.processCmdUserTriggeredImport()");
        try {
            IEApplication.diagnoseInstance.runUserImport((String)"MMI3G");
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processSetFids() {
        System.err.println((String)"EngineeringDiagnosisGateway.processSetFids()");
        try {
            EngineeringApp.irc.getDsiHandler().updateAvailableFids(new int[]{1, 2, 3, 4}, (int)1);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processSetTriggers() {
        System.err.println((String)"EngineeringDiagnosisGateway.processSetTriggers()");
        try {
            EngineeringApp.irc.getDsiHandler().updateEnabledTriggers(new boolean[]{false, false, true, false}, (int)1);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processShowImportPopup() {
        System.err.println((String)"EngineeringDiagnosisGateway.processShowImportPopup()");
        try {
            Framework.getHMIService().showPopup((int)170012);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processImportFinished(Object object) {
        boolean bl;
        try {
            bl = Boolean.valueOf((String)((String)object).trim()).booleanValue();
            System.err.println((String)("EngineeringDiagnosisGateway.processImportFinished( " + bl + " )"));
        }
        catch (Exception exception) {
            System.err.println((String)("EngineeringDiagnosisGateway.processImportFinished( " + object + " ): Wrong parameter! Use true|false"));
            return -3;
        }
        try {
            IEApplication.diagnoseInstance.importFinished((boolean)bl);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processExportFinished(Object object) {
        boolean bl;
        try {
            bl = Boolean.valueOf((String)((String)object).trim()).booleanValue();
            System.err.println((String)("EngineeringDiagnosisGateway.processExportFinished( " + bl + " )"));
        }
        catch (Exception exception) {
            System.err.println((String)("EngineeringDiagnosisGateway.processExportFinished( " + object + " ): Wrong parameter! Use true|false"));
            return -3;
        }
        try {
            IEApplication.diagnoseInstance.importFinished((boolean)bl);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }
}

