/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.amfmtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.amfmtuner.RadioText;

public final class RadioTextImpl
extends RadioText
implements DSIStreamElement {
    public RadioTextImpl() {
    }

    public RadioTextImpl(int n, String string) {
        super(n, string);
    }

    public RadioTextImpl(RadioText radioText) {
        super(radioText.pi, radioText.text);
    }

    public short getComponentType() {
        return 3;
    }

    public short getElementType() {
        return 6;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.pi = dataInputStream.readInt();
        try {
            this.text = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.text = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.pi);
        if (null != this.text) {
            dataOutputStream.writeUTF(this.text);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

