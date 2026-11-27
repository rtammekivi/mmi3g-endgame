// 
// Decompiled by Procyon v0.6.0
// 

package org.dsi.ifc.addressbook;

import java.io.StringWriter;

public class ADBEntry
{
    public long entryID;
    public long entryType;
    public String generalDescription;
    public int voiceTagID;
    public int preferedNumber;
    public ADBPersonalData personalData;
    public ADBPhoneData[] phoneData;
    public ADBAddressData[] addressData;
    public ADBNavigationData[] navigationData;
    public ADBMessagingData[] messagingData;
    
    public ADBEntry() {
        this.entryID = 0L;
        this.entryType = 0L;
        this.generalDescription = null;
        this.voiceTagID = 0;
        this.preferedNumber = 0;
        this.personalData = null;
        this.phoneData = null;
        this.addressData = null;
        this.navigationData = null;
        this.messagingData = null;
    }
    
    public ADBEntry(final long entryID, final long entryType, final String generalDescription, final int voiceTagID, final int preferedNumber, final ADBPersonalData personalData, final ADBPhoneData[] phoneData, final ADBAddressData[] addressData, final ADBNavigationData[] navigationData, final ADBMessagingData[] messagingData) {
        this.entryID = entryID;
        this.entryType = entryType;
        this.generalDescription = generalDescription;
        this.voiceTagID = voiceTagID;
        this.preferedNumber = preferedNumber;
        this.personalData = personalData;
        this.phoneData = phoneData;
        this.addressData = addressData;
        this.navigationData = navigationData;
        this.messagingData = messagingData;
    }
    
    public long getEntryID() {
        return this.entryID;
    }
    
    public long getEntryType() {
        return this.entryType;
    }
    
    public String getGeneralDescription() {
        return this.generalDescription;
    }
    
    public int getVoiceTagID() {
        return this.voiceTagID;
    }
    
    public int getPreferedNumber() {
        return this.preferedNumber;
    }
    
    public ADBPersonalData getPersonalData() {
        return this.personalData;
    }
    
    public ADBPhoneData[] getPhoneData() {
        return this.phoneData;
    }
    
    public ADBAddressData[] getAddressData() {
        return this.addressData;
    }
    
    public ADBNavigationData[] getNavigationData() {
        return this.navigationData;
    }
    
    public ADBMessagingData[] getMessagingData() {
        return this.messagingData;
    }
    
    public String toString() {
        final StringWriter stringWriter = new StringWriter();
        stringWriter.write("ADBEntry(");
        stringWriter.write(String.valueOf(this.entryID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.entryType));
        stringWriter.write(",");
        stringWriter.write(this.generalDescription);
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.voiceTagID));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.preferedNumber));
        stringWriter.write(",");
        stringWriter.write((null != this.personalData) ? this.personalData.toString() : "<null>");
        stringWriter.write(",");
        if (null == this.phoneData) {
            stringWriter.write("<null>");
        }
        else {
            for (int i = 0; i < this.phoneData.length; ++i) {
                stringWriter.write(this.phoneData[i].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.addressData) {
            stringWriter.write("<null>");
        }
        else {
            for (int j = 0; j < this.addressData.length; ++j) {
                stringWriter.write(this.addressData[j].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.navigationData) {
            stringWriter.write("<null>");
        }
        else {
            for (int k = 0; k < this.navigationData.length; ++k) {
                stringWriter.write(this.navigationData[k].toString());
            }
        }
        stringWriter.write(",");
        if (null == this.messagingData) {
            stringWriter.write("<null>");
        }
        else {
            for (int l = 0; l < this.messagingData.length; ++l) {
                stringWriter.write(this.messagingData[l].toString());
            }
        }
        stringWriter.write(")");
        return stringWriter.toString();
    }
}
