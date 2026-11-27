/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.diag;

import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.tghu.diag.DiagnosisApp;
import de.audi.tghu.diag.DiagnosisDSIHandler;

public class DiagnosisSwDiagGateway
implements SwDiagnosisGateway {
    private static final String[] keys = new String[]{"DSIDiagnosis_found"};
    private static final String[] cmds = new String[]{"updateTestPictureDisplay", "updateDeleteMemory", "updateDiagnosticMode", "updateEngineeringMenuState", "updateHMIState", "updatePopUpFlag", "updateSourceSwitch", "updateTrafficProgramState"};
    private DiagnosisDSIHandler dsiHandler = DiagnosisApp.getInstance().getDsiHandler();

    public String[] getCommands() {
        return cmds;
    }

    public int getId() {
        return 99;
    }

    public String[] getKeys() {
        return keys;
    }

    public String getName() {
        return "FwDiagnosis";
    }

    public Object getValue(String string) {
        if (string.equals((Object)"DSIDiagnosis_found")) {
            return new Boolean((boolean)DiagnosisApp.getInstance().isDsiFound());
        }
        return null;
    }

    public int processCommand(String string, Object object) {
        try {
            if (string.equals((Object)"updateHMIState")) {
                int n = Integer.parseInt((String)((String)object));
                this.dsiHandler.updateHMIState((int)n, (int)1);
            } else if (string.equals((Object)"updateDiagnosticMode")) {
                int n = Integer.parseInt((String)((String)object));
                this.dsiHandler.updateDiagnosticMode((int)n, (int)1);
            } else if (string.equals((Object)"updateDeleteMemory")) {
                int n = Integer.parseInt((String)((String)object));
                this.dsiHandler.updateDeleteMemory((int)n, (int)1);
            } else if (string.equals((Object)"updateTestPictureDisplay")) {
                short s = Short.parseShort((String)((String)object));
                this.dsiHandler.updateTestPictureDisplay((short)s, (int)1);
            } else if (string.equals((Object)"updateTrafficProgramState")) {
                int n = Integer.parseInt((String)((String)object));
                this.dsiHandler.updateTrafficProgramState((int)n, (int)1);
            } else if (string.equals((Object)"updateEngineeringMenuState")) {
                boolean bl = Boolean.valueOf((String)((String)object)).booleanValue();
                this.dsiHandler.updateEngineeringMenuState((int)(bl ? 1 : 0), (int)1);
            } else if (string.equals((Object)"updateSourceSwitch")) {
                int n = Integer.parseInt((String)((String)object));
                this.dsiHandler.updateSourceSwitch((int)n, (int)1);
            } else {
                return -10;
            }
            return 1;
        }
        catch (Exception exception) {
            return -1;
        }
    }
}

