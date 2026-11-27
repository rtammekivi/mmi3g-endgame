/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.sdarstuner;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.sdarstuner.CategoryInfo;

public final class CategoryInfoImpl
extends CategoryInfo
implements DSIStreamElement {
    public CategoryInfoImpl() {
    }

    public CategoryInfoImpl(short s, String string, String string2) {
        super(s, string, string2);
    }

    public CategoryInfoImpl(CategoryInfo categoryInfo) {
        super(categoryInfo.CategoryNumber, categoryInfo.ShortLabel, categoryInfo.FullLabel);
    }

    public short getComponentType() {
        return 44;
    }

    public short getElementType() {
        return 3;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.CategoryNumber = dataInputStream.readShort();
        try {
            this.ShortLabel = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.ShortLabel = "Invalid String";
        }
        try {
            this.FullLabel = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.FullLabel = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeShort(this.CategoryNumber);
        if (null != this.ShortLabel) {
            dataOutputStream.writeUTF(this.ShortLabel);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.FullLabel) {
            dataOutputStream.writeUTF(this.FullLabel);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

