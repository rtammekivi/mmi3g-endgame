/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.sysapp;

import de.audi.atip.base.Framework;
import de.audi.atip.diag.sw.SwDiagnosisGateway;
import de.audi.atip.hmi.model.ChoiceModel;
import de.audi.atip.hmi.model.HMIModel;
import de.audi.atip.hmi.model.RangeModel;
import de.audi.atip.sysapp.SysApp;
import de.audi.atip.sysapp.SysConst;
import java.io.File;
import java.util.HashMap;
import java.util.Iterator;
import java.util.StringTokenizer;
import org.dsi.ifc.carservice.SClampSignal;

public class SysAppDiag
implements SwDiagnosisGateway {
    private static final String MODEL_BANK = "ModelBank";
    private static final String SWDL_ACTIVE = "SwdlActive";
    private static final String USERDL_ACTIVE = "UserDownloadActive";
    private static final String DUMP_SYSCONST = "SysConst";
    private static final String READ_HFP_FLAG = "ReadHfpFlag";
    private static final String READ_AMI_FLAG = "ReadAMIFlag";
    private static final String LEGAL_DISCLAIMER = "LegalDisclaimer";
    private static final String[] KEYS = new String[]{"ModelBank", "SwdlActive", "UserDownloadActive", "SysConst", "ReadHfpFlag", "ReadAMIFlag", "LegalDisclaimer"};
    private static final String SET_SPEED = "set_speed";
    private static final String SET_REVS = "set_revolution";
    private static final String PROFILE_TIMER = "profile_timer";
    private static final String SET_CLAMP_STATE = "set_clamp_state";
    private static final String SET_FSC_ALL = "set_fsc_all";
    private static final String SET_FSC_NONE = "set_fsc_none";
    private static final String SET_FSC_NAVI = "set_fsc_navi";
    private static final String REREAD_FSC = "reread_fsc";
    private static final String CREATE_SWDL_FLAGFILE = "create_swdl";
    private static final String REMOVE_SWDL_FLAGFILE = "remove_swdl";
    private static final String CMD_MODEL_VALUE = "update.model.value";
    private static final String CMD_RANGE_MODEL_LIMITS = "update.range.model.limits";
    private static final String CMD_MODEL_STATUS = "update.model.status";
    private static final String[] COMMANDS = new String[]{"set_speed", "set_revolution", "set_clamp_state", "set_fsc_all", "set_fsc_none", "set_fsc_navi", "reread_fsc", "create_swdl", "remove_swdl", "update.model.status", "update.model.value", "update.range.model.limits", "profile_timer"};
    private static final String SYSAPP_DIAG_NAME = "SysApp";

    public int getId() {
        return 815;
    }

    public String[] getKeys() {
        return KEYS;
    }

    public String getName() {
        return SYSAPP_DIAG_NAME;
    }

    public Object getValue(String string) {
        if (string.equals(MODEL_BANK)) {
            return SysApp.getInstance().getModelBank();
        }
        if (string.equals(SWDL_ACTIVE)) {
            return Framework.getStartupManager().isSwdlActive() ? "SWDL active" : "Normal Operation";
        }
        if (string.equals(USERDL_ACTIVE)) {
            return Framework.getStartupManager().isUserDownloadActive() ? "User Download active" : "Normal Operation";
        }
        if (string.equals(READ_HFP_FLAG)) {
            return "" + SysApp.getInstance().getSysConstManager().getCarCodingOptions().getEOLFlagHFPActivation();
        }
        if (string.equals(READ_AMI_FLAG)) {
            return "b" + Integer.toBinaryString(SysApp.getInstance().getSysConstManager().getCarCodingOptions().getAMIFlags());
        }
        if (string.equals(LEGAL_DISCLAIMER)) {
            return Framework.getHMIService().getLegalDisclaimer();
        }
        if (string.equals(DUMP_SYSCONST)) {
            StringBuffer stringBuffer;
            stringBuffer = new StringBuffer();
            int[] nArray = SysConst.getSysConstData();
            HashMap hashMap = SysApp.getInstance().getSysConstManager().readNameIdMap();
            String[] stringArray = new String[nArray.length];
            for (Iterator iterator = hashMap.keySet().iterator(); iterator.hasNext(); ) {
                String string2 = "";
                try {
                    string2 = (String)iterator.next();
                    stringArray[((Integer)hashMap.get((Object)string2)).intValue()] = string2;
                }
                catch (RuntimeException runtimeException) {
                    stringBuffer.append("Cannot resolve ");
                    stringBuffer.append(string2);
                    stringBuffer.append(" to Id, list will be incomplete!\n");
                }
            }
            stringBuffer.append("EOL Flags:\n");
            int n;
            for (n = 1; n <= 62; ++n) {
                stringBuffer.append(stringArray[n]);
                stringBuffer.append("[");
                stringBuffer.append(n);
                stringBuffer.append("]= ");
                stringBuffer.append(nArray[n]);
                stringBuffer.append("\n");
            }
            stringBuffer.append("\nConstants:\n");
            for (n = 101; n <= 104; ++n) {
                stringBuffer.append(stringArray[n]);
                stringBuffer.append("[");
                stringBuffer.append(n);
                stringBuffer.append("]= ");
                stringBuffer.append(nArray[n]);
                stringBuffer.append("\n");
            }
            stringBuffer.append("\nTimer values:\n");
            for (n = 201; n <= 210; ++n) {
                stringBuffer.append(stringArray[n]);
                stringBuffer.append("[");
                stringBuffer.append(n);
                stringBuffer.append("]= ");
                stringBuffer.append(nArray[n]);
                stringBuffer.append("\n");
            }
            stringBuffer.append("\nSpeed Thresholds:\n");
            for (n = 301; n <= 302; ++n) {
                stringBuffer.append(stringArray[n]);
                stringBuffer.append("[");
                stringBuffer.append(n);
                stringBuffer.append("]= ");
                stringBuffer.append(nArray[n]);
                stringBuffer.append("\n");
            }
            return stringBuffer.toString();
        }
        return null;
    }

    public String[] getCommands() {
        return COMMANDS;
    }

    public int processCommand(String string, Object object) {
        {
            if (CMD_MODEL_STATUS.equals(string)) {
                return this.processUpdateModelStatus(object);
            }
            if (CMD_MODEL_VALUE.equals(string)) {
                return this.processUpdateModelValue(object);
            }
            if (CMD_RANGE_MODEL_LIMITS.equals(string)) {
                return this.processUpdateModelLimits(object);
            }
            try {
                if (string.equals(SET_SPEED)) {
                    int n = Integer.parseInt(object.toString());
                    SysApp.getInstance().updateVelocity(n, 1);
                }
                if (string.equals(SET_REVS)) {
                    int n = Integer.parseInt(object.toString());
                    SysApp.getInstance().updateRevolution(n, 1);
                } else if (string.equals(SET_CLAMP_STATE)) {
                    String string2 = (String)object;
                    boolean bl = string2.charAt(0) != '0';
                    boolean bl2 = string2.charAt(1) != '0';
                    boolean bl3 = string2.charAt(2) != '0';
                    boolean bl4 = false;
                    SClampSignal sClampSignal = new SClampSignal(bl, bl2, bl3, false);
                    SysApp.getInstance().updateClampSignal(sClampSignal, 1);
                } else if (string.equals(SET_FSC_ALL)) {
                    SysApp.getInstance().getFscHandler().updateSoftwareEnabling(new int[0], 1);
                } else if (string.equals(SET_FSC_NONE)) {
                    SysApp.getInstance().getFscHandler().updateSoftwareEnabling(new int[]{-1}, 1);
                } else if (string.equals(SET_FSC_NAVI)) {
                    SysApp.getInstance().getFscHandler().updateSoftwareEnabling(new int[]{262144}, 1);
                } else if (string.equals(REREAD_FSC)) {
                    Framework.getMessageDistributor().sendMessage(20);
                } else if (string.equals(CREATE_SWDL_FLAGFILE)) {
                    new File("/HBpersistence/SWDL/").mkdirs();
                    new File("/HBpersistence/SWDL/update.txt").createNewFile();
                } else if (string.equals(REMOVE_SWDL_FLAGFILE)) {
                    new File("/HBpersistence/SWDL/update.txt").delete();
                } else if (string.equals(PROFILE_TIMER)) {
                    long l = System.currentTimeMillis();
                    long l2 = 0L;
                    int n2;
                    for (n2 = 0; n2 < 1000; ++n2) {
                        l2 = System.currentTimeMillis();
                    }
                    System.out.println("1000 getCurrentTimeMillis() calls need: " + (l2 - l) + "ms");
                    l = System.currentTimeMillis();
                    for (n2 = 0; n2 < 10000; ++n2) {
                        l2 = System.currentTimeMillis();
                    }
                    System.out.println("10000 getCurrentTimeMillis() calls need: " + (l2 - l) + "ms");
                    l = System.currentTimeMillis();
                    for (n2 = 0; n2 < 100000; ++n2) {
                        l2 = System.currentTimeMillis();
                    }
                    System.out.println("100000 getCurrentTimeMillis() calls need: " + (l2 - l) + "ms");
                } else {
                    return -10;
                }
            }
            catch (Exception exception) {
                return -1;
            }
        }
        return 0;
    }

    private int processUpdateModelLimits(Object object) {
        System.err.println("SysAppDiag.processUpdateModelLimits(" + object + ")");
        try {
            StringTokenizer stringTokenizer = new StringTokenizer((String)object, ",");
            int n = Integer.parseInt(stringTokenizer.nextToken().trim());
            int n2 = Integer.parseInt(stringTokenizer.nextToken().trim());
            int n3 = Integer.parseInt(stringTokenizer.nextToken().trim());
            ((RangeModel)this.getModel(n)).setLimits(n2, n3, 1);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processUpdateModelValue(Object object) {
        System.err.println("SysAppDiag.processUpdateModelValue(" + object + ")");
        try {
            StringTokenizer stringTokenizer = new StringTokenizer((String)object, ",");
            int n = Integer.parseInt(stringTokenizer.nextToken().trim());
            HMIModel hMIModel = this.getModel(n);
            if (hMIModel instanceof ChoiceModel) {
                int n2 = Integer.parseInt(stringTokenizer.nextToken().trim());
                ((ChoiceModel)hMIModel).setValue(n2);
            } else if (hMIModel instanceof RangeModel) {
                int n3 = Integer.parseInt(stringTokenizer.nextToken().trim());
                ((RangeModel)hMIModel).setValue(n3);
            } else {
                throw new IllegalArgumentException("Model " + hMIModel.getClass().getName() + " not yet supported!");
            }
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private int processUpdateModelStatus(Object object) {
        System.err.println("SysAppDiag.processUpdateModelStatus(" + object + ")");
        try {
            StringTokenizer stringTokenizer = new StringTokenizer((String)object, ",");
            int n = Integer.parseInt(stringTokenizer.nextToken().trim());
            int n2 = Integer.parseInt(stringTokenizer.nextToken().trim());
            this.getModel(n).setStatus(n2);
            return 0;
        }
        catch (Exception exception) {
            exception.printStackTrace();
            return -1;
        }
    }

    private HMIModel getModel(int n) {
        HMIModel hMIModel = Framework.getHMIService().getModel(n);
        if (hMIModel == null) {
            throw new IllegalArgumentException("Model " + n + " not found!");
        }
        return hMIModel;
    }
}

