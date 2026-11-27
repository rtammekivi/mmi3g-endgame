/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sound;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sound.SubwooferInfo;

public final class SubwooferInfoImpl
extends SubwooferInfo
implements DSIStreamElement {
    public SubwooferInfoImpl() {
    }

    public SubwooferInfoImpl(int n, short s) {
        super(n, s);
    }

    public SubwooferInfoImpl(SubwooferInfo subwooferInfo) {
        super(subwooferInfo.connection, subwooferInfo.subwoofer);
    }

    public short getComponentType() {
        return 7;
    }

    public short getElementType() {
        return 8;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.connection = dataInputStream.readInt();
        this.subwoofer = dataInputStream.readShort();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.connection);
        dataOutputStream.writeShort(this.subwoofer);
        return true;
    }
}

