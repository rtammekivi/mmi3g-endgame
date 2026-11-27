/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.CPNavVersionInfo;

public final class CPNavVersionInfoImpl
extends CPNavVersionInfo
implements DSIStreamElement {
    public CPNavVersionInfoImpl() {
    }

    public CPNavVersionInfoImpl(String string) {
        super(string);
    }

    public CPNavVersionInfoImpl(CPNavVersionInfo cPNavVersionInfo) {
        super(cPNavVersionInfo.navVersion);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 32;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.navVersion = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.navVersion = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.navVersion) {
            dataOutputStream.writeUTF(this.navVersion);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

