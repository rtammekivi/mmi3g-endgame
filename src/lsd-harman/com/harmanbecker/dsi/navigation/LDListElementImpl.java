/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.LDListElement;

public final class LDListElementImpl
extends LDListElement
implements DSIStreamElement {
    public LDListElementImpl() {
    }

    public LDListElementImpl(long l, long l2, String string) {
        super(l, l2, string);
    }

    public LDListElementImpl(LDListElement lDListElement) {
        super(lDListElement.id, lDListElement.flag, lDListElement.title);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.id = dataInputStream.readLong();
        this.flag = dataInputStream.readLong();
        try {
            this.title = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.title = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.id);
        dataOutputStream.writeLong(this.flag);
        if (null != this.title) {
            dataOutputStream.writeUTF(this.title);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

