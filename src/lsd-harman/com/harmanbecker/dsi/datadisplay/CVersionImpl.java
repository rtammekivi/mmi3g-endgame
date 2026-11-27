/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.datadisplay;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.datadisplay.CVersion;

public final class CVersionImpl
extends CVersion
implements DSIStreamElement {
    public CVersionImpl() {
    }

    public CVersionImpl(int n, byte by, byte by2, String string, int n2, int n3, int n4, byte by3, byte by4, byte by5, byte by6, int n5) {
        super(n, by, by2, string, n2, n3, n4, by3, by4, by5, by6, n5);
    }

    public CVersionImpl(CVersion cVersion) {
        super(cVersion.manufacturer, cVersion.productionSWYear, cVersion.productionSWCW, cVersion.projectDescription, cVersion.country, cVersion.variant, cVersion.language, cVersion.interfaceMinorVersion, cVersion.interfaceMajorVersion, cVersion.frameVersionNumber, cVersion.bitmapVersionNumber, cVersion.colorDepth);
    }

    public short getComponentType() {
        return 20;
    }

    public short getElementType() {
        return 2;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.manufacturer = dataInputStream.readInt();
        this.productionSWYear = dataInputStream.readByte();
        this.productionSWCW = dataInputStream.readByte();
        try {
            this.projectDescription = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.projectDescription = "Invalid String";
        }
        this.country = dataInputStream.readInt();
        this.variant = dataInputStream.readInt();
        this.language = dataInputStream.readInt();
        this.interfaceMinorVersion = dataInputStream.readByte();
        this.interfaceMajorVersion = dataInputStream.readByte();
        this.frameVersionNumber = dataInputStream.readByte();
        this.bitmapVersionNumber = dataInputStream.readByte();
        this.colorDepth = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeInt(this.manufacturer);
        dataOutputStream.writeByte(this.productionSWYear);
        dataOutputStream.writeByte(this.productionSWCW);
        if (null != this.projectDescription) {
            dataOutputStream.writeUTF(this.projectDescription);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.country);
        dataOutputStream.writeInt(this.variant);
        dataOutputStream.writeInt(this.language);
        dataOutputStream.writeByte(this.interfaceMinorVersion);
        dataOutputStream.writeByte(this.interfaceMajorVersion);
        dataOutputStream.writeByte(this.frameVersionNumber);
        dataOutputStream.writeByte(this.bitmapVersionNumber);
        dataOutputStream.writeInt(this.colorDepth);
        return true;
    }
}

