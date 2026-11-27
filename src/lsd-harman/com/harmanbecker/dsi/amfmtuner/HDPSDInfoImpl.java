/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.amfmtuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.amfmtuner.HDPSDInfo;

public final class HDPSDInfoImpl
extends HDPSDInfo
implements DSIStreamElement {
    public HDPSDInfoImpl() {
    }

    public HDPSDInfoImpl(String string, long l, String string2, String string3, String string4, String string5, String string6, short s, String string7, String string8, String string9, byte[] byArray) {
        super(string, l, string2, string3, string4, string5, string6, s, string7, string8, string9, byArray);
    }

    public HDPSDInfoImpl(HDPSDInfo hDPSDInfo) {
        super(hDPSDInfo.genre, hDPSDInfo.language, hDPSDInfo.shortDescription, hDPSDInfo.contentField, hDPSDInfo.price, hDPSDInfo.validUntil, hDPSDInfo.contactURL, hDPSDInfo.receivedAs, hDPSDInfo.nameOfSeller, hDPSDInfo.comrDescription, hDPSDInfo.mimeType, hDPSDInfo.binaryData);
    }

    public short getComponentType() {
        return 3;
    }

    public short getElementType() {
        return 10;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.genre = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.genre = "Invalid String";
        }
        this.language = dataInputStream.readLong();
        try {
            this.shortDescription = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.shortDescription = "Invalid String";
        }
        try {
            this.contentField = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.contentField = "Invalid String";
        }
        try {
            this.price = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.price = "Invalid String";
        }
        try {
            this.validUntil = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.validUntil = "Invalid String";
        }
        try {
            this.contactURL = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.contactURL = "Invalid String";
        }
        this.receivedAs = dataInputStream.readShort();
        try {
            this.nameOfSeller = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.nameOfSeller = "Invalid String";
        }
        try {
            this.comrDescription = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.comrDescription = "Invalid String";
        }
        try {
            this.mimeType = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.mimeType = "Invalid String";
        }
        int n = dataInputStream.readInt();
        this.binaryData = new byte[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                this.binaryData[i] = dataInputStream.readByte();
            }
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.genre) {
            dataOutputStream.writeUTF(this.genre);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeLong(this.language);
        if (null != this.shortDescription) {
            dataOutputStream.writeUTF(this.shortDescription);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.contentField) {
            dataOutputStream.writeUTF(this.contentField);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.price) {
            dataOutputStream.writeUTF(this.price);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.validUntil) {
            dataOutputStream.writeUTF(this.validUntil);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.contactURL) {
            dataOutputStream.writeUTF(this.contactURL);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeShort(this.receivedAs);
        if (null != this.nameOfSeller) {
            dataOutputStream.writeUTF(this.nameOfSeller);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.comrDescription) {
            dataOutputStream.writeUTF(this.comrDescription);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.mimeType) {
            dataOutputStream.writeUTF(this.mimeType);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.binaryData) {
            dataOutputStream.writeInt(this.binaryData.length);
            for (int i = 0; i < this.binaryData.length; ++i) {
                dataOutputStream.writeByte(this.binaryData[i]);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        return true;
    }
}

