/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.browser;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.browser.Medium;

public final class MediumImpl
extends Medium
implements DSIStreamElement {
    public MediumImpl() {
    }

    public MediumImpl(int n, int n2, String string, boolean bl, int n3) {
        super(n, n2, string, bl, n3);
    }

    public MediumImpl(Medium medium) {
        super(medium.id, medium.mediumType, medium.name, medium.updateMedium, medium.mediumState);
    }

    public short getComponentType() {
        return 13;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.id = dataInputStream.readInt();
        this.mediumType = dataInputStream.readInt();
        try {
            this.name = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.name = "Invalid String";
        }
        this.updateMedium = dataInputStream.readBoolean();
        this.mediumState = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.id);
        dataOutputStream.writeInt(this.mediumType);
        if (null != this.name) {
            dataOutputStream.writeUTF(this.name);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(this.updateMedium);
        dataOutputStream.writeInt(this.mediumState);
        return true;
    }
}

