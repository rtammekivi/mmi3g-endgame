/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.dabtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.dabtuner.ComponentInfo;

public final class ComponentInfoImpl
extends ComponentInfo
implements DSIStreamElement {
    public ComponentInfoImpl() {
    }

    public ComponentInfoImpl(int n, short s, long l, int n2, int n3, String string, String string2, boolean bl) {
        super(n, s, l, n2, n3, string, string2, bl);
    }

    public ComponentInfoImpl(ComponentInfo componentInfo) {
        super(componentInfo.EnsID, componentInfo.EnsECC, componentInfo.SID, componentInfo.SCIDI, componentInfo.AbbreviationMatrix, componentInfo.ShortName, componentInfo.FullName, componentInfo.IsPrimaryService);
    }

    public short getComponentType() {
        return 43;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.EnsID = dataInputStream.readInt();
        this.EnsECC = dataInputStream.readShort();
        this.SID = dataInputStream.readLong();
        this.SCIDI = dataInputStream.readInt();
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
        this.IsPrimaryService = dataInputStream.readBoolean();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.EnsID);
        dataOutputStream.writeShort(this.EnsECC);
        dataOutputStream.writeLong(this.SID);
        dataOutputStream.writeInt(this.SCIDI);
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
        dataOutputStream.writeBoolean(this.IsPrimaryService);
        return true;
    }
}

