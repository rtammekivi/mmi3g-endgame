/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SwdlApp;
import de.audi.tghu.swdl.app.SwdlBaseDSIHandler;
import de.audi.tghu.swdl.app.Utilities;
import org.dsi.ifc.base.DSIBase;
import org.dsi.ifc.base.DSIFatalException;
import org.dsi.ifc.base.DSINonFatalException;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfo;
import org.dsi.ifc.swdldeviceinfo.DSISwdlDeviceInfoListener;

public class SwdlDeviceInfoDSIHandler
extends SwdlBaseDSIHandler
implements DSISwdlDeviceInfoListener {
    private static final String[] EMPTY_LIST_STRING = new String[0];
    protected DeviceInfoManager deviceInfoManager = null;
    protected DSISwdlDeviceInfo dsi = null;
    private boolean summaryNotification = false;
    private int accessType = 0;
    private String[] defaultFiles = new String[2];

    SwdlDeviceInfoDSIHandler() {
        super("DeviceInfoDSIHandler");
        this.defaultFiles[0] = SwdlBaseDSIHandler.getI18nText(177151);
        this.defaultFiles[1] = SwdlBaseDSIHandler.getI18nText(177150);
    }

    DSIBase getDSI() {
        return this.dsi;
    }

    void deinit() {
        this.dsi = null;
    }

    void init(DeviceInfoManager deviceInfoManager) {
        this.deviceInfoManager = deviceInfoManager;
    }

    void reinit(DSISwdlDeviceInfo dSISwdlDeviceInfo, DeviceInfoManager deviceInfoManager) {
        this.init(deviceInfoManager);
        this.dsi = dSISwdlDeviceInfo;
    }

    String[] getDefaultFiles() {
        return new String[]{SwdlBaseDSIHandler.getI18nText(177151), SwdlBaseDSIHandler.getI18nText(177150)};
    }

    void doSetAccessType(int n) {
        SwdlApp.logDSI.log(10000000, 1114595, (long)n);
        if (this.checkDSI("doSetAccessType", n)) {
            try {
                this.accessType = n;
                this.dsi.setAccessType(n);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("setAccessType", n, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("setAccessType", n, dSIFatalException);
            }
        }
    }

    int getAccessType() {
        return this.accessType;
    }

    void doGetDevices() {
        SwdlApp.logDSI.log(10000000, 1114596);
        if (this.checkDSI("doGetDevices")) {
            try {
                this.dsi.getDevices();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getDevices", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getDevices", dSIFatalException);
            }
        }
    }

    public void getDevices(String[] stringArray, int[] nArray) {
        try {
            SwdlApp.logDSI.log(10000000, 1114597);
            for (int i = 0; i < stringArray.length; ++i) {
                SwdlApp.logDSI.log(10000000, 1114598, (Object)stringArray[i], (long)nArray[i]);
            }
            this.deviceInfoManager.updateDeviceList(stringArray, nArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getDevices", exception);
        }
    }

    void doSetDevice(short s) {
        SwdlApp.logDSI.log(10000000, 1114599, (long)s);
        if (this.checkDSI("doSetDevice", s)) {
            if (s < 0) {
                SwdlApp.logDSI.log(100000, 1114600, (long)s);
                return;
            }
            try {
                this.dsi.setDevice(s);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("setDevice", s, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("setDevice", s, dSIFatalException);
            }
        }
    }

    void doGetFileInfoPath() {
        SwdlApp.logDSI.log(10000000, 1114601);
        if (this.checkDSI("getInfoFilePath")) {
            try {
                this.dsi.getInfoFilePath();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getInfoFilePath", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getInfoFilePath", dSIFatalException);
            }
        }
    }

    public void getInfoFilePath(String string, String string2) {
        try {
            SwdlApp.logDSI.log(10000000, 1114602, (Object)string, (Object)string2);
            this.deviceInfoManager.updateInfoFilePath(string, string2);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getInfoFilePath", exception);
        }
    }

    void doGetModules() {
        SwdlApp.logDSI.log(10000000, 1114603);
        if (this.checkDSI("doGetModules")) {
            try {
                this.dsi.getModules();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getModules", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getModules", dSIFatalException);
            }
        }
    }

    public void getModules(String[] stringArray, int[] nArray, short[] sArray) {
        try {
            SwdlApp.logDSI.log(10000000, 1114604);
            this.deviceInfoManager.updateModuleList(stringArray, nArray, sArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getModules", exception);
        }
    }

    void doSetModule(short s) {
        SwdlApp.logDSI.log(10000000, 1114605, (long)s);
        if (this.checkDSI("doSetModule", s)) {
            if (s < 0) {
                SwdlApp.logDSI.log(100000, 0x1101EE, (long)s);
                return;
            }
            try {
                this.dsi.setModule(s);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("isDataModule", s, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("isDataModule", s, dSIFatalException);
            }
        }
    }

    void queryIsDataModule() {
        if (this.checkDSI("queryIsDataModule")) {
            try {
                this.dsi.isDataModule();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("isDataModule", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("isDataModule", dSIFatalException);
            }
        }
    }

    public void isDataModule(boolean bl) {
        try {
            SwdlApp.logDSI.log(10000000, 1114607, bl);
            this.deviceInfoManager.setIsDataModule(bl);
            if (bl) {
                this.deviceInfoManager.updateFileList(EMPTY_LIST_STRING);
            } else {
                this.deviceInfoManager.updateFileList(this.getDefaultFiles());
            }
        }
        catch (Exception exception) {
            this.dsiCallbackError("isDataModule", exception);
        }
    }

    void queryIsNoExclusiveBoloUpdate() {
        if (this.checkDSI("queryIsNoExclusiveBoloUpdate")) {
            try {
                this.dsi.isNoExclusiveBoloUpdate();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("isNoExclusiveBoloUpdate", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("isNoExclusiveBoloUpdate", dSIFatalException);
            }
        }
    }

    public void isNoExclusiveBoloUpdate(boolean bl) {
        try {
            SwdlApp.logDSI.log(10000000, 0x1101F0, bl);
            this.deviceInfoManager.setIsNoExclusiveBoloUpdate(bl);
        }
        catch (Exception exception) {
            this.dsiCallbackError("isNoExclusiveBoloUpdate", exception);
        }
    }

    void doGetVersions() {
        if (this.checkDSI("doGetVersions")) {
            try {
                this.dsi.getVersions();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getVersions", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getVersions", dSIFatalException);
            }
        }
    }

    public void getVersions(long[] lArray) {
        try {
            SwdlApp.logDSI.log(10000000, 0x1101F1);
            for (int i = 0; i < lArray.length; ++i) {
                SwdlApp.logDSI.log(10000000, 1114610, lArray[i]);
            }
            this.deviceInfoManager.setVersions(lArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getVersions", exception);
        }
    }

    void doGetTargetVersions() {
        if (this.checkDSI("doGetTargetVersions")) {
            try {
                this.dsi.getTargetVersions();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getTargetVersions", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getTargetVersions", dSIFatalException);
            }
        }
    }

    public void getTargetVersions(long[] lArray) {
        try {
            SwdlApp.logDSI.log(10000000, 1114611);
            for (int i = 0; i < lArray.length; ++i) {
                SwdlApp.logDSI.log(10000000, 1114612, lArray[i]);
            }
            this.deviceInfoManager.setTargetVersions(lArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getTargetVersions", exception);
        }
    }

    void doGetAdditionalInfo() {
        if (this.checkDSI("doGetAdditionalInfo")) {
            try {
                this.dsi.getAdditionalInfo();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getAdditionalInfo", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getAdditionalInfo", dSIFatalException);
            }
        }
    }

    public void getAdditionalInfo(int[] nArray) {
        try {
            SwdlApp.logDSI.log(10000000, 1114613, (Object)nArray);
            this.deviceInfoManager.setAdditionalInfo(nArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getAdditionalInfo", exception);
        }
    }

    void doGetFileNames() {
        if (this.checkDSI("doGetFileNames")) {
            try {
                this.dsi.getFileNames();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getFileNames", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getFileNames", dSIFatalException);
            }
        }
    }

    public void getFileNames(String[] stringArray) {
        try {
            SwdlApp.logDSI.log(10000000, 1114614);
            for (int i = 0; i < stringArray.length; ++i) {
                SwdlApp.logDSI.log(10000000, 1114615, (Object)stringArray[i]);
            }
            this.deviceInfoManager.updateFileList(stringArray);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getFileNames", exception);
        }
    }

    void doToggleSelection(short s) {
        SwdlApp.logDSI.log(10000000, 1114616, (long)s);
        if (this.checkDSI("doToggleSelection", s)) {
            try {
                this.dsi.toggleSelection(s);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getLanguages", s, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getLanguages", s, dSIFatalException);
            }
        }
    }

    void doGetFileDetails(short s) {
        SwdlApp.logDSI.log(10000000, 1114617, (long)s);
        if (this.checkDSI("doGetFileDetails", s)) {
            try {
                this.dsi.getFileDetails(s);
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getLanguages", s, dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getLanguages", s, dSIFatalException);
            }
        }
    }

    private String getDetailelSummaryText(int n) {
        switch (n) {
            case 0: {
                return SwdlBaseDSIHandler.getI18nText(177118);
            }
            case 1: {
                return SwdlBaseDSIHandler.getI18nText(177128);
            }
            case 2: {
                return SwdlBaseDSIHandler.getI18nText(177129);
            }
            case 3: {
                return SwdlBaseDSIHandler.getI18nText(177130);
            }
            case 4: {
                return SwdlBaseDSIHandler.getI18nText(177131);
            }
            case 5: {
                return SwdlBaseDSIHandler.getI18nText(177132);
            }
            case 6: {
                return SwdlBaseDSIHandler.getI18nText(177133);
            }
            case 7: {
                return SwdlBaseDSIHandler.getI18nText(177134);
            }
            case 8: {
                return SwdlBaseDSIHandler.getI18nText(177135);
            }
            case 9: {
                return SwdlBaseDSIHandler.getI18nText(177119);
            }
            case 10: {
                return SwdlBaseDSIHandler.getI18nText(177120);
            }
            case 11: {
                return SwdlBaseDSIHandler.getI18nText(177121);
            }
            case 12: {
                return SwdlBaseDSIHandler.getI18nText(177122);
            }
            case 13: {
                return SwdlBaseDSIHandler.getI18nText(177123);
            }
            case 14: {
                return SwdlBaseDSIHandler.getI18nText(177124);
            }
            case 15: {
                return SwdlBaseDSIHandler.getI18nText(177125);
            }
            case 16: {
                return "";
            }
        }
        return "Unknown detailedSummary code " + n;
    }

    private String getLanguageErrorText() {
        return SwdlBaseDSIHandler.getI18nText(177174);
    }

    public void getFileDetails(int n, long l, long l2, long l3, boolean bl, boolean bl2, String string, String string2) {
        try {
            SwdlApp.logDSI.log(10000000, 1114618);
            StringBuffer stringBuffer = new StringBuffer();
            Utilities.formatMessage(stringBuffer, this.getDetailelSummaryText(n), new String[]{Utilities.formatVersion(l), Utilities.formatVersion(l3), Utilities.formatVersion(l2), bl ? "true" : "false"});
            if (bl2) {
                if (stringBuffer.length() > 0) {
                    stringBuffer.append("\n");
                }
                Utilities.formatMessage(stringBuffer, this.getLanguageErrorText(), new String[]{string, string2});
            }
            SwdlApp.logDSI.log(10000000, stringBuffer.toString());
            this.deviceInfoManager.updateFileDetails(stringBuffer.toString());
        }
        catch (Exception exception) {
            this.dsiCallbackError("getFileDetails", exception);
        }
    }

    void doGetLanguages() {
        if (this.checkDSI("doGetLanguages")) {
            try {
                this.dsi.getLanguages();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getLanguages", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getLanguages", dSIFatalException);
            }
        }
    }

    public void getLanguages(String[] stringArray, short s, short s2) {
        try {
            SwdlApp.logDSI.log(10000000, 1114619);
            this.deviceInfoManager.updateLanguageList(stringArray, s, s2);
        }
        catch (Exception exception) {
            this.dsiCallbackError("getLanguages", exception);
        }
    }

    void doGetErrors() {
        if (this.checkDSI("doGetErrors")) {
            try {
                this.dsi.getErrors();
            }
            catch (DSINonFatalException dSINonFatalException) {
                this.dsiNonFatalError("getErrors", dSINonFatalException);
            }
            catch (DSIFatalException dSIFatalException) {
                this.dsiFatalError("getErrors", dSIFatalException);
            }
        }
    }

    private String getErrorText(int n) {
        switch (n) {
            case 0: {
                return SwdlBaseDSIHandler.getI18nText(177118);
            }
            case 1: {
                return SwdlBaseDSIHandler.getI18nText(177158);
            }
            case 2: {
                return SwdlBaseDSIHandler.getI18nText(177159);
            }
            case 3: {
                return SwdlBaseDSIHandler.getI18nText(177160);
            }
            case 4: {
                return SwdlBaseDSIHandler.getI18nText(177161);
            }
            case 5: {
                return SwdlBaseDSIHandler.getI18nText(177162);
            }
            case 6: {
                return SwdlBaseDSIHandler.getI18nText(177163);
            }
            case 7: {
                return SwdlBaseDSIHandler.getI18nText(177164);
            }
        }
        return null;
    }

    public void getErrors(int[] nArray, short[] sArray) {
        try {
            SwdlApp.logDSI.log(10000000, 1114620, (Object)nArray, (Object)sArray);
            StringBuffer stringBuffer = new StringBuffer();
            if (nArray != null && nArray.length > 0) {
                for (int i = 0; i < nArray.length; ++i) {
                    String string = this.getErrorText(nArray[i]);
                    if (string != null) {
                        if (i > 0) {
                            stringBuffer.append("\n");
                        }
                        stringBuffer.append(i + 1).append(") ");
                        Utilities.formatMessage(stringBuffer, string, new String[]{Short.toString(sArray[i])});
                    }
                }
            } else {
                stringBuffer.append(SwdlBaseDSIHandler.getI18nText(177165));
            }
            this.deviceInfoManager.updateErrors(stringBuffer.toString());
        }
        catch (Exception exception) {
            this.dsiCallbackError("getErrors", exception);
        }
    }

    public void startSummaryChangedNotification() {
        this.setNotification(new short[]{1});
        this.summaryNotification = true;
    }

    public void stopSummaryChangedNotification() {
        this.clearNotification(new short[]{1});
        this.summaryNotification = false;
    }

    public void updateSummaryChanged(String string, int n) {
        if (n == 1) {
            try {
                SwdlApp.logDSI.log(1000000, 1114339, (Object)string);
                if (this.summaryNotification && n == 1) {
                    this.deviceInfoManager.updateSummary(string);
                }
            }
            catch (Exception exception) {
                this.dsiCallbackError("updateSummaryChanged", exception);
            }
        } else {
            SwdlApp.logDSI.log(1000000, 1114621, (Object)string);
        }
    }

    public void asyncException(int n, String string, int n2) {
        SwdlApp.logDSI.log(10000, 1114622, (Object)string, (long)n, (long)n2);
    }
}

