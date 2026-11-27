/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.addressbook;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.addressbook.ADBPersonalData;

public final class ADBPersonalDataImpl
extends ADBPersonalData
implements DSIStreamElement {
    public ADBPersonalDataImpl() {
    }

    public ADBPersonalDataImpl(String string, String string2, String string3, String string4, String string5, String string6) {
        super(string, string2, string3, string4, string5, string6);
    }

    public ADBPersonalDataImpl(ADBPersonalData aDBPersonalData) {
        super(aDBPersonalData.lastName, aDBPersonalData.lastNameSnd, aDBPersonalData.firstName, aDBPersonalData.firstNameSnd, aDBPersonalData.organizationName, aDBPersonalData.position);
    }

    public short getComponentType() {
        return 23;
    }

    public short getElementType() {
        return 9;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.lastName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.lastName = "Invalid String";
        }
        try {
            this.lastNameSnd = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.lastNameSnd = "Invalid String";
        }
        try {
            this.firstName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.firstName = "Invalid String";
        }
        try {
            this.firstNameSnd = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.firstNameSnd = "Invalid String";
        }
        try {
            this.organizationName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.organizationName = "Invalid String";
        }
        try {
            this.position = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.position = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.lastName) {
            dataOutputStream.writeUTF(this.lastName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.lastNameSnd) {
            dataOutputStream.writeUTF(this.lastNameSnd);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.firstName) {
            dataOutputStream.writeUTF(this.firstName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.firstNameSnd) {
            dataOutputStream.writeUTF(this.firstNameSnd);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.organizationName) {
            dataOutputStream.writeUTF(this.organizationName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.position) {
            dataOutputStream.writeUTF(this.position);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

