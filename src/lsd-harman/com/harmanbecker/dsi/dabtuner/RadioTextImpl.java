/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.RadioText;

public final class RadioTextImpl
extends RadioText
implements DSIStreamElement {
    public RadioTextImpl() {
    }

    public RadioTextImpl(int n, short s, int n2, int n3, String string) {
        super(n, s, n2, n3, string);
    }

    public RadioTextImpl(RadioText radioText) {
        super(radioText.EnsID, radioText.EnsECC, radioText.SID, radioText.SCIDI, radioText.Text);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 12;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.EnsID = dataInputStream.readInt();
        this.EnsECC = dataInputStream.readShort();
        this.SID = dataInputStream.readInt();
        this.SCIDI = dataInputStream.readInt();
        try {
            this.Text = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.Text = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.EnsID);
        dataOutputStream.writeShort(this.EnsECC);
        dataOutputStream.writeInt(this.SID);
        dataOutputStream.writeInt(this.SCIDI);
        if (null != this.Text) {
            dataOutputStream.writeUTF(this.Text);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

