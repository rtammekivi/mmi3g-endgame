/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.addressbook.ADBAddressDataImpl;
import com.harmanbecker.dsi.addressbook.ADBMessagingDataImpl;
import com.harmanbecker.dsi.addressbook.ADBNavigationDataImpl;
import com.harmanbecker.dsi.addressbook.ADBPersonalDataImpl;
import com.harmanbecker.dsi.addressbook.ADBPhoneDataImpl;
import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBAddressData;
import org.dsi.ifc.addressbook.ADBEntry;
import org.dsi.ifc.addressbook.ADBMessagingData;
import org.dsi.ifc.addressbook.ADBNavigationData;
import org.dsi.ifc.addressbook.ADBPersonalData;
import org.dsi.ifc.addressbook.ADBPhoneData;

public final class ADBEntryImpl
extends ADBEntry
implements DSIStreamElement {
    public ADBEntryImpl() {
    }

    public ADBEntryImpl(long l, long l2, String string, int n, int n2, ADBPersonalData aDBPersonalData, ADBPhoneData[] aDBPhoneDataArray, ADBAddressData[] aDBAddressDataArray, ADBNavigationData[] aDBNavigationDataArray, ADBMessagingData[] aDBMessagingDataArray) {
        super(l, l2, string, n, n2, aDBPersonalData, aDBPhoneDataArray, aDBAddressDataArray, aDBNavigationDataArray, aDBMessagingDataArray);
    }

    public ADBEntryImpl(ADBEntry aDBEntry) {
        super(aDBEntry.entryID, aDBEntry.entryType, aDBEntry.generalDescription, aDBEntry.voiceTagID, aDBEntry.preferedNumber, aDBEntry.personalData, aDBEntry.phoneData, aDBEntry.addressData, aDBEntry.navigationData, aDBEntry.messagingData);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(final DataInputStream dataInputStream) throws IOException {
        super.entryID = dataInputStream.readLong();
        super.entryType = dataInputStream.readLong();
        try {
            super.generalDescription = dataInputStream.readUTF();
        }
        catch (final Exception ex) {
            super.generalDescription = "Invalid String";
        }
        super.voiceTagID = dataInputStream.readInt();
        super.preferedNumber = dataInputStream.readInt();
        final ADBPersonalDataImpl personalData = new ADBPersonalDataImpl();
        personalData.decodePayload(dataInputStream);
        super.personalData = personalData;
        final int int1 = dataInputStream.readInt();
        super.phoneData = new ADBPhoneData[int1];
        if (0 < int1) {
            for (int i = 0; i < int1; ++i) {
                final ADBPhoneDataImpl adbPhoneDataImpl = new ADBPhoneDataImpl();
                adbPhoneDataImpl.decodePayload(dataInputStream);
                super.phoneData[i] = adbPhoneDataImpl;
            }
        }
        final int int2 = dataInputStream.readInt();
        super.addressData = new ADBAddressData[int2];
        if (0 < int2) {
            for (int j = 0; j < int2; ++j) {
                final ADBAddressDataImpl adbAddressDataImpl = new ADBAddressDataImpl();
                adbAddressDataImpl.decodePayload(dataInputStream);
                super.addressData[j] = adbAddressDataImpl;
            }
        }
        final int int3 = dataInputStream.readInt();
        super.navigationData = new ADBNavigationData[int3];
        if (0 < int3) {
            for (int k = 0; k < int3; ++k) {
                final ADBNavigationDataImpl adbNavigationDataImpl = new ADBNavigationDataImpl();
                adbNavigationDataImpl.decodePayload(dataInputStream);
                super.navigationData[k] = adbNavigationDataImpl;
            }
        }
        final int int4 = dataInputStream.readInt();
        super.messagingData = new ADBMessagingData[int4];
        if (0 < int4) {
            for (int l = 0; l < int4; ++l) {
                final ADBMessagingDataImpl adbMessagingDataImpl = new ADBMessagingDataImpl();
                adbMessagingDataImpl.decodePayload(dataInputStream);
                super.messagingData[l] = adbMessagingDataImpl;
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.entryID);
        dataOutputStream.writeLong(this.entryType);
        if (null != this.generalDescription) {
            dataOutputStream.writeUTF(this.generalDescription);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.voiceTagID);
        dataOutputStream.writeInt(this.preferedNumber);
        if (null != this.personalData) {
            ADBPersonalDataImpl aDBPersonalDataImpl;
            (aDBPersonalDataImpl = new ADBPersonalDataImpl(this.personalData)).encodePayload(dataOutputStream);
        } else {
            ADBPersonalDataImpl aDBPersonalDataImpl;
            (aDBPersonalDataImpl = new ADBPersonalDataImpl(this.personalData)).encodePayload(dataOutputStream);
        }
        if (null != this.phoneData) {
            dataOutputStream.writeInt(this.phoneData.length);
            for (int i = 0; i < this.phoneData.length; ++i) {
                ADBPhoneDataImpl dSIStreamElement;
                (dSIStreamElement = new ADBPhoneDataImpl(this.phoneData[i])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.addressData) {
            dataOutputStream.writeInt(this.addressData.length);
            for (int i = 0; i < this.addressData.length; ++i) {
                ADBAddressDataImpl dSIStreamElement;
                (dSIStreamElement = new ADBAddressDataImpl(this.addressData[i])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.navigationData) {
            dataOutputStream.writeInt(this.navigationData.length);
            for (int i = 0; i < this.navigationData.length; ++i) {
                ADBNavigationDataImpl dSIStreamElement;
                (dSIStreamElement = new ADBNavigationDataImpl(this.navigationData[i])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.messagingData) {
            dataOutputStream.writeInt(this.messagingData.length);
            for (int i = 0; i < this.messagingData.length; ++i) {
                ADBMessagingDataImpl dSIStreamElement;
                (dSIStreamElement = new ADBMessagingDataImpl(this.messagingData[i])).encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

