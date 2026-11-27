/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.bluetooth;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.bluetooth.TranslateElement;

public final class TranslateElementImpl
extends TranslateElement
implements DSIStreamElement {
    public TranslateElementImpl() {
    }

    public TranslateElementImpl(String string, int n, int n2, String string2, String string3) {
        super(string, n, n2, string2, string3);
    }

    public TranslateElementImpl(TranslateElement translateElement) {
        super(translateElement.deviceAddress, translateElement.serviceType, translateElement.serviceActive, translateElement.interfaceClassName, translateElement.roleName);
    }

    public short getComponentType() {
        return 18;
    }

    public short getElementType() {
        return 5;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.deviceAddress = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.deviceAddress = "Invalid String";
        }
        this.serviceType = dataInputStream.readInt();
        this.serviceActive = dataInputStream.readInt();
        try {
            this.interfaceClassName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.interfaceClassName = "Invalid String";
        }
        try {
            this.roleName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.roleName = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.deviceAddress) {
            dataOutputStream.writeUTF(this.deviceAddress);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.serviceType);
        dataOutputStream.writeInt(this.serviceActive);
        if (null != this.interfaceClassName) {
            dataOutputStream.writeUTF(this.interfaceClassName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.roleName) {
            dataOutputStream.writeUTF(this.roleName);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

