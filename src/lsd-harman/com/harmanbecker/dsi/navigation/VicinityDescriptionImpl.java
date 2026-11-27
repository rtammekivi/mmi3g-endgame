/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.VicinityDescription;

public final class VicinityDescriptionImpl
extends VicinityDescription
implements DSIStreamElement {
    public VicinityDescriptionImpl() {
    }

    public VicinityDescriptionImpl(String string) {
        super(string);
    }

    public VicinityDescriptionImpl(VicinityDescription vicinityDescription) {
        super(vicinityDescription.dummy);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 21;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.dummy = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.dummy = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.dummy) {
            dataOutputStream.writeUTF(this.dummy);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

