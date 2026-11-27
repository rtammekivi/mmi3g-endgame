/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.EnsembleInfo;

public final class EnsembleInfoImpl
extends EnsembleInfo
implements DSIStreamElement {
    public EnsembleInfoImpl() {
    }

    public EnsembleInfoImpl(int n, short s, int n2, String string, String string2) {
        super(n, s, n2, string, string2);
    }

    public EnsembleInfoImpl(EnsembleInfo ensembleInfo) {
        super(ensembleInfo.EnsID, ensembleInfo.EnsECC, ensembleInfo.AbbreviationMatrix, ensembleInfo.ShortName, ensembleInfo.FullName);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 1;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.EnsID = dataInputStream.readInt();
        this.EnsECC = dataInputStream.readShort();
        this.AbbreviationMatrix = dataInputStream.readInt();
        try {
            this.ShortName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ShortName = "Invalid String";
        }
        try {
            this.FullName = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.FullName = "Invalid String";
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
        dataOutputStream.writeInt(this.AbbreviationMatrix);
        if (null != this.ShortName) {
            dataOutputStream.writeUTF(this.ShortName);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.FullName) {
            dataOutputStream.writeUTF(this.FullName);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

