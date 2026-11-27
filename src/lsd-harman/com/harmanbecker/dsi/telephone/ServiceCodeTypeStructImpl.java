/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.telephone;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.telephone.ServiceCodeTypeStruct;

public final class ServiceCodeTypeStructImpl
extends ServiceCodeTypeStruct
implements DSIStreamElement {
    public ServiceCodeTypeStructImpl() {
    }

    public ServiceCodeTypeStructImpl(int n, String string, int n2) {
        super(n, string, n2);
    }

    public ServiceCodeTypeStructImpl(ServiceCodeTypeStruct serviceCodeTypeStruct) {
        super(serviceCodeTypeStruct.telDialNumberType, serviceCodeTypeStruct.telServiceCode, serviceCodeTypeStruct.telServiceCodeRequestType);
    }

    public short getComponentType() {
        return 10;
    }

    public short getElementType() {
        return 24;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.telDialNumberType = dataInputStream.readInt();
        try {
            this.telServiceCode = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.telServiceCode = "Invalid String";
        }
        this.telServiceCodeRequestType = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.telDialNumberType);
        if (null != this.telServiceCode) {
            dataOutputStream.writeUTF(this.telServiceCode);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.telServiceCodeRequestType);
        return true;
    }
}

