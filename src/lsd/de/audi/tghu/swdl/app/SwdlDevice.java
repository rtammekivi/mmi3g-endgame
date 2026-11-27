/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.swdl.app;

import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.swdl.app.DeviceInfoManager;
import de.audi.tghu.swdl.app.SwdlItem;
import de.audi.tghu.swdl.app.SwdlLanguage;
import de.audi.tghu.swdl.app.Utilities;

public class SwdlDevice
extends SwdlItem {
    int additionalInfo;
    int reportedLanguage;
    int expectedTargetLanguage;
    int accessType;
    SwdlLanguage[] languages;
    private DeviceInfoManager deviceInfoManager;

    public SwdlDevice(DeviceInfoManager deviceInfoManager, SwdlItem swdlItem, int n, String string, int n2) {
        super(swdlItem, n, string);
        this.deviceInfoManager = deviceInfoManager;
        this.additionalInfo = n2;
        this.reportedLanguage = -1;
        this.expectedTargetLanguage = -1;
        this.languages = null;
    }

    DeviceInfoManager getDeviceInfoManager() {
        return this.deviceInfoManager;
    }

    public void select(int n) {
        this.getDeviceInfoManager().doSelectDevice(n);
    }

    public String getExpandedName() {
        return this.getName();
    }

    public SwdlLanguage[] getLanguages() {
        return this.languages;
    }

    public void setLanguages(SwdlLanguage[] swdlLanguageArray) {
        this.languages = swdlLanguageArray;
    }

    void displayLanguageInfo() {
        StringBuffer stringBuffer = new StringBuffer();
        if (this.reportedLanguage >= 0 && this.reportedLanguage < this.getLanguages().length) {
            stringBuffer.append(this.getLanguages()[this.reportedLanguage].getName());
        }
        if (this.expectedTargetLanguage >= 0 && this.expectedTargetLanguage < this.getLanguages().length && this.expectedTargetLanguage != this.reportedLanguage) {
            stringBuffer.append(" > ");
            stringBuffer.append(this.getLanguages()[this.expectedTargetLanguage].getName());
        }
        this.getDeviceInfoManager().displayLanguageInfo(stringBuffer.toString());
    }

    public void updateLanguages(short s, short s2) {
        if (s >= 0) {
            this.reportedLanguage = s;
        }
        this.expectedTargetLanguage = s2;
    }

    public int getSelectedLanguageId() {
        return this.expectedTargetLanguage;
    }

    public ListCell[] toListRow(ListCell[] listCellArray) {
        super.toListRow(listCellArray);
        ((TextListCell)listCellArray[1]).setText(Utilities.additionalInfo2String(this.additionalInfo, this.getDeviceInfoManager()));
        return listCellArray;
    }

    public String toString() {
        return "SwdlDevice( " + this.getId() + ", " + this.getName() + " )";
    }
}

