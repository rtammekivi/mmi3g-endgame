/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBAddressData;

public final class ADBAddressDataImpl
extends ADBAddressData
implements DSIStreamElement {
    public ADBAddressDataImpl() {
    }

    public ADBAddressDataImpl(long l, long l2, String string, String string2, String string3, String string4, String string5, String string6, String string7) {
        super(l, l2, string, string2, string3, string4, string5, string6, string7);
    }

    public ADBAddressDataImpl(ADBAddressData aDBAddressData) {
        super(aDBAddressData.addressID, aDBAddressData.addressType, aDBAddressData.street, aDBAddressData.locality, aDBAddressData.country, aDBAddressData.postOfficeBox, aDBAddressData.region, aDBAddressData.postalCode, aDBAddressData.unstructured);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 11;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.addressID = dataInputStream.readLong();
        this.addressType = dataInputStream.readLong();
        try {
            this.street = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.street = "Invalid String";
        }
        try {
            this.locality = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.locality = "Invalid String";
        }
        try {
            this.country = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.country = "Invalid String";
        }
        try {
            this.postOfficeBox = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.postOfficeBox = "Invalid String";
        }
        try {
            this.region = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.region = "Invalid String";
        }
        try {
            this.postalCode = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.postalCode = "Invalid String";
        }
        try {
            this.unstructured = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.unstructured = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.addressID);
        dataOutputStream.writeLong(this.addressType);
        if (null != this.street) {
            dataOutputStream.writeUTF(this.street);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.locality) {
            dataOutputStream.writeUTF(this.locality);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.country) {
            dataOutputStream.writeUTF(this.country);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.postOfficeBox) {
            dataOutputStream.writeUTF(this.postOfficeBox);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.region) {
            dataOutputStream.writeUTF(this.region);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.postalCode) {
            dataOutputStream.writeUTF(this.postalCode);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.unstructured) {
            dataOutputStream.writeUTF(this.unstructured);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

