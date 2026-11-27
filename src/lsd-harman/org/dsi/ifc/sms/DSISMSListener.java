/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.sms;

import org.dsi.ifc.base.DSIListener;
import org.dsi.ifc.sms.SMData;
import org.dsi.ifc.sms.SMListEntry;
import org.dsi.ifc.sms.SMSSettings;
import org.dsi.ifc.sms.SMStatusReportData;
import org.dsi.ifc.sms.SMStorage;

public interface DSISMSListener
extends DSIListener {
    public void updateSMIndication(int var1, int var2);

    public void updateSMSSettings(SMSSettings var1, int var2);

    public void updateSMStorages(SMStorage[] var1, int var2);

    public void updateSMList(SMListEntry[] var1, int var2);

    public void updateSMOverflowIndication(boolean var1, int var2);

    public void updateSMSConnected(boolean var1, int var2);

    public void updateSMCenterNumber(String var1, int var2);

    public void readSMDetails(int var1, SMData var2);

    public void setSMStatusRead(int var1);

    public void sendTextSM(int var1);

    public void storeTextSM(int var1);

    public void deleteSM(int var1);

    public void deleteAllSM(int var1);

    public void setCenterNumber(int var1);

    public void setValidityPeriod(int var1);

    public void setDeliveryReport(int var1);

    public void setStoreSMOnSend(int var1);

    public void readStatusReportDetails(int var1, SMStatusReportData var2);
}

