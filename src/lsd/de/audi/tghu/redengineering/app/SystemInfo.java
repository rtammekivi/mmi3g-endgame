/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.redengineering.app;

import de.audi.atip.base.Framework;
import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.IntegerListCell;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.atip.hmi.modelaccess.ButtonModelApp;
import de.audi.atip.hmi.modelaccess.ListModelApp;
import de.audi.atip.sysapp.SysConst;
import de.audi.tghu.redengineering.app.EngineeringApp;
import de.audi.tghu.redengineering.app.Utilities;
import de.audi.tghu.swdl.app.SWDLModelBank;
import de.audi.tghu.swdl.app.SwdlApp;
import java.io.BufferedReader;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.io.Reader;
import org.dsi.ifc.navigation.RouteOptions;

public class SystemInfo
implements ButtonListener {
    private static int[] ADDR_FREE_MEM = new int[]{1, 0, 0, 0, 0, 0, 5, 63};
    private static int[] ADDR_CPU_LOAD = new int[]{1, 0, 0, 0, 0, 0, 5, 59};
    private static int[] ADDR_PRODUCTION_MODE = new int[]{3, 0, 0, 0, 0, 0, 17, 19};
    private static int[] ADDR_DISPLAY_MEM_CPU_FLAG = new int[]{4, 0, 0, 0, 0, 0, 0, 4103};
    private static final int DISPLAY_NOTHING = 0;
    private static final int DISPLAY_MEM = 1;
    private ListModelApp mSWConfig;
    private ListModelApp mSWAuth;
    private ButtonModelApp mSystemInfoButton;
    private int prodMode = -1;
    private long memMin = Long.MAX_VALUE;
    private long memMax = Long.MIN_VALUE;
    long mTotalMem = 0L;
    private long mFreeMem = 0L;
    static String sysInfo;
    static StringBuffer buf;
    SWDLModelBank mb = SwdlApp.modelPool;
    public static boolean useOfStatusLabelAllowed;
    private static int displayFlag;

    public SystemInfo() {
        Framework.getSysApp().getModelBank().settingsVersionMediaVersionLabel.setText((String)Utilities.getMostTrainVerion((boolean)true));
        this.mb.mostTrainNumberLabel.setText((String)Utilities.getMostTrainVerion((boolean)false));
        this.mb.mainUnitSoftwareLabel.setText((String)Utilities.getHUSwVersion());
        displayFlag = this.getFlagMemCPU();
        this.getProductionModeFlag();
        if (displayFlag != 0) {
            if (System.getProperty((String)"enableVersionLabel") != null) {
                useOfStatusLabelAllowed = true;
                Framework.getSysApp().getModelBank().tunDabDebugInfoLabel.setText((String)Utilities.getMostTrainVerion((boolean)false));
            }
            if (useOfStatusLabelAllowed) {
                displayFlag = 1;
            }
            if (!useOfStatusLabelAllowed && displayFlag != 0) {
                useOfStatusLabelAllowed = true;
            }
        }
        if (this.getProductionModeFlag()) {
            useOfStatusLabelAllowed = false;
            Framework.getSysApp().getModelBank().tunDabDebugInfoLabel.setText((String)"P");
        }
        this.mb.swdlTextToolVersionLabel.setText((String)Utilities.getTextToolVersion());
        this.mb.mostTrainNumberLabel.setText((String)Utilities.getMostTrainVerion((boolean)false));
    }

    String getMemoryValue(long l) {
        if (l > 0x100000L) {
            return Long.toString((long)(l / 0x100000L));
        }
        if (l > 1024L) {
            return Long.toString((long)(l / 1024L));
        }
        return Long.toString((long)l);
    }

    String getUnit(long l) {
        if (l > 0x100000L) {
            return "MB";
        }
        if (l > 1024L) {
            return "kB";
        }
        return "B";
    }

    private boolean getProductionModeFlag() {
        if (this.prodMode == -1) {
            this.prodMode = Framework.getStorageManager().getInt(ADDR_PRODUCTION_MODE, (int)0);
        }
        return this.prodMode == 0 ? false : true;
    }

    public int getCPULoad() {
        int n = Framework.getStorageManager().getInt(ADDR_CPU_LOAD, (int)-1);
        if (n == 100) {
            n = 99;
        }
        return n;
    }

    public int getFreeMem() {
        return Framework.getStorageManager().getInt(ADDR_FREE_MEM, (int)-1);
    }

    public int getFlagMemCPU() {
        int n = Framework.getStorageManager().getInt(ADDR_DISPLAY_MEM_CPU_FLAG, (int)0);
        EngineeringApp.logMain.log((int)10000000, (String)"Loaded statusline mode is: %1", (long)((long)n));
        return n;
    }

    public void setFlagMemCPU(int n) {
        Framework.getStorageManager().setInt(ADDR_DISPLAY_MEM_CPU_FLAG, (int)n);
        displayFlag = n;
        useOfStatusLabelAllowed = displayFlag != 0;
    }

    public String updateSystemMemory() {
        try {
            Runtime runtime = Runtime.getRuntime();
            if (Framework.isQNX()) {
                this.mFreeMem = Framework.getStorageManager().getInt(ADDR_FREE_MEM, 0);
            } else {
                Process process = runtime.exec("cat /proc/meminfo");
                BufferedReader bufferedReader = new BufferedReader(new InputStreamReader(process.getInputStream()));
                String line;
                while ((line = bufferedReader.readLine()) != null) {
                    int iIndexOf;
                    if ((iIndexOf = line.indexOf("MemTotal:")) >= 0) {
                        line = line.substring(iIndexOf + 10, line.length() - 3);
                        this.mTotalMem = 1024 * Long.valueOf(line.trim()).longValue();
                    } else if ((iIndexOf = line.indexOf("MemFree:")) >= 0) {
                        line = line.substring(iIndexOf + 9, line.length() - 3);
                        this.mFreeMem = 1024 * Long.valueOf(line.trim()).longValue();
                    }
                }
                bufferedReader.close();
            }
        } catch (IOException e) {
            e.printStackTrace();
        }
        if (this.mFreeMem > this.memMax) {
            this.memMax = this.mFreeMem;
            this.mb.engModeParamMemMaxLabel.setText(new StringBuffer().append(getMemoryValue(this.mFreeMem)).append(getUnit(this.mFreeMem)).toString());
        } else if (this.mFreeMem < this.memMin) {
            this.memMin = this.mFreeMem;
            this.mb.engModeParamMemLowLabel.setText(new StringBuffer().append(getMemoryValue(this.mFreeMem)).append(getUnit(this.mFreeMem)).toString());
        }
        buf.delete(0, buf.length());
        buf.append(getMemoryValue(this.mFreeMem));
        if (this.prodMode == 1) {
            buf.append("P");
        } else {
            buf.append("|");
        }
        buf.append(getCPULoad());
        return buf.toString();
    }

    public void keyPressed(int n) {
        this.updateSystemMemory();
        this.mSystemInfoButton.fireEvent((int)0);
    }

    public void keyReleased(int n) {
    }

    public void keyTyped(int n) {
    }

    private String getRegion() {
        int n;
        String string;
        n = SysConst.getSysConst((int)29);
        switch (n) {
            case 0: {
                string = "REGION_EURDW";
                break;
            }
            case 2: {
                string = "REGION_CN";
                break;
            }
            case 3: {
                string = "REGION_JP";
                break;
            }
            case 4: {
                string = "REGION_KOREA";
                break;
            }
            case 1: {
                string = "REGION_NAR";
                break;
            }
            default: {
                string = "REGION_UNKNOWN";
            }
        }
        return string;
    }

    private String getVariant() {
        int n;
        String string;
        n = SysConst.getSysConst((int)52);
        switch (n) {
            case 2: {
                string = "VAR_BASIC_BT_EU";
                break;
            }
            case 3: {
                string = "VAR_BASIC_BT_NAR";
                break;
            }
            case 1: {
                string = "VAR_BASIC_EU";
                break;
            }
            case 10: {
                string = "VAR_BASIC_NAV_EU";
                break;
            }
            case 4: {
                string = "VAR_BASIC_NAV_JP";
                break;
            }
            case 8: {
                string = "VAR_HIGH_NAV_CN";
                break;
            }
            case 5: {
                string = "VAR_HIGH_NAV_EU_RDW";
                break;
            }
            case 7: {
                string = "VAR_HIGH_NAV_JP";
                break;
            }
            case 9: {
                string = "VAR_HIGH_NAV_KOR";
                break;
            }
            case 6: {
                string = "VAR_HIGH_NAV_NAR";
                break;
            }
            default: {
                string = "VAR_UNKNOWN";
            }
        }
        return string;
    }

    private String getVehicleType() {
        int n;
        String string;
        n = SysConst.getSysConst((int)30);
        switch (n) {
            case 3: {
                string = "VEHICLETYPE_B8";
                break;
            }
            case 1: {
                string = "VEHICLETYPE_C6";
                break;
            }
            case 0: {
                string = "VEHICLETYPE_D3";
                break;
            }
            case 4: {
                string = "VEHICLETYPE_Q5";
                break;
            }
            case 2: {
                string = "VEHICLETYPE_Q7";
                break;
            }
            default: {
                string = "VEHICLETYPE_DEFAULT";
            }
        }
        return string;
    }

    private String getVehicleSubType() {
        int n;
        String string;
        n = SysConst.getSysConst((int)27);
        switch (n) {
            case 1: {
                string = "SUBTYPE_AVANT";
                break;
            }
            case 2: {
                string = "SUBTYPE_CABRIO";
                break;
            }
            case 3: {
                string = "SUBTYPE_COUPE";
                break;
            }
            case 0: {
                string = "SUBTYPE_LIMO";
                break;
            }
            default: {
                string = "SUBTYPE_DEFAULT";
            }
        }
        return string;
    }

    private String getVehicleLine() {
        int n;
        String string;
        n = SysConst.getSysConst((int)49);
        switch (n) {
            case 2: {
                string = "VEHICLE_LINE_RS";
                break;
            }
            case 1: {
                string = "VEHICLE_LINE_S";
                break;
            }
            case 0: {
                string = "VEHICLE_LINE_SLINE";
                break;
            }
            default: {
                string = "VEHICLE_LINE_DEFAULT";
            }
        }
        return string;
    }

    public void fillParameter() {
        this.mb.engModeParamBrightnessLabel.setText((String)" - ");
        this.mb.engModeParamDisplayTempLabel.setText((String)" \u00b0C");
        this.mb.engModeParamFotTempLabel.setText((String)(Utilities.getFOTTemp() + " \u00b0C"));
        this.mb.engModeParamMemLowLabel.setText((String)"");
        this.mb.engModeParamMemMaxLabel.setText((String)"");
        this.mb.engModeParamPowerLabel.setText((String)" - ");
        this.mb.engModeParamUbcEnabledLabel.setText((String)"false");
    }

    public void fillSwConfigurationList() {
        this.mSWAuth = this.mb.swdlApplAuthorizedList;
        this.mSWConfig.clear();
        this.mSWConfig.setMaxRows((int)100);
        this.mSWConfig.setMaxColumns((int)2);
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)this.getVehicleType());
        listCellArray[1] = new IntegerListCell((int)1, (int)1);
        this.mSWConfig.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)this.getVehicleSubType());
        listCellArray[1] = new IntegerListCell((int)1, (int)1);
        this.mSWConfig.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)this.getVehicleLine());
        listCellArray[1] = new IntegerListCell((int)1, (int)1);
        this.mSWConfig.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)this.getRegion());
        listCellArray[1] = new IntegerListCell((int)1, (int)1);
        this.mSWConfig.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)this.getVariant());
        listCellArray[1] = new IntegerListCell((int)1, (int)1);
        this.mSWConfig.addRow(listCellArray);
    }

    public void fillSwAuthorizationList() {
        this.mSWAuth = this.mb.swdlApplAuthorizedList;
        this.mSWAuth.clear();
        this.mSWAuth.setMaxRows((int)100);
        this.mSWAuth.setMaxColumns((int)2);
        int n = SysConst.getSysConst((int)42);
        int n2 = SysConst.getSysConst((int)33);
        int n3 = SysConst.getSysConst((int)43);
        int n4 = SysConst.getSysConst((int)44);
        ListCell[] listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Addressbook");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateAddressBookApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Car");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateCarApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Engineering");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateSwdlApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Info");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateInfoApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Media");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateMediaApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Navi");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateNaviApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Phone");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStatePhoneApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Settings");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateSettingsApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Tone");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateToneApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Tuner");
        listCellArray[1] = new IntegerListCell((int)(Framework.getSysApp().getStateTunerApp().getValue() == 0 ? 0 : 1));
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"Bluetooth");
        listCellArray[1] = new IntegerListCell((int)n3);
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"WLAN");
        listCellArray[1] = new IntegerListCell((int)n4);
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"SDS");
        listCellArray[1] = new IntegerListCell((int)n2);
        this.mSWAuth.addRow(listCellArray);
        listCellArray = new ListCell[2];
        listCellArray[0] = new TextListCell((String)"AUX");
        listCellArray[1] = new IntegerListCell((int)n);
        this.mSWAuth.addRow(listCellArray);
    }

    static {
        buf = new StringBuffer();
        useOfStatusLabelAllowed = false;
        displayFlag = 0;
    }
}

