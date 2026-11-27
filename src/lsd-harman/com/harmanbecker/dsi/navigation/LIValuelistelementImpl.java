/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.LIValuelistelement;

public final class LIValuelistelementImpl
extends LIValuelistelement
implements DSIStreamElement {
    public LIValuelistelementImpl() {
    }

    public LIValuelistelementImpl(String string, boolean bl, boolean bl2, int n, int n2, int n3, int n4, int n5, int n6, String string2, boolean bl3, int n7, int n8, String string3, String string4) {
        super(string, bl, bl2, n, n2, n3, n4, n5, n6, string2, bl3, n7, n8, string3, string4);
    }

    public LIValuelistelementImpl(LIValuelistelement lIValuelistelement) {
        super(lIValuelistelement.data, lIValuelistelement.validDestination, lIValuelistelement.toRefine, lIValuelistelement.realDistance, lIValuelistelement.criteriaNumber, lIValuelistelement.iconIndex, lIValuelistelement.subIconIndex, lIValuelistelement.longitude, lIValuelistelement.latitude, lIValuelistelement.countryAbbreviation, lIValuelistelement.hasGeoIndex, lIValuelistelement.geoIndex, lIValuelistelement.additionalFlags, lIValuelistelement.town, lIValuelistelement.street);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 31;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        try {
            this.data = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.data = "Invalid String";
        }
        this.validDestination = dataInputStream.readBoolean();
        this.toRefine = dataInputStream.readBoolean();
        this.realDistance = dataInputStream.readInt();
        this.criteriaNumber = dataInputStream.readInt();
        this.iconIndex = dataInputStream.readInt();
        this.subIconIndex = dataInputStream.readInt();
        this.longitude = dataInputStream.readInt();
        this.latitude = dataInputStream.readInt();
        try {
            this.countryAbbreviation = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.countryAbbreviation = "Invalid String";
        }
        this.hasGeoIndex = dataInputStream.readBoolean();
        this.geoIndex = dataInputStream.readInt();
        this.additionalFlags = dataInputStream.readInt();
        try {
            this.town = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.town = "Invalid String";
        }
        try {
            this.street = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.street = "Invalid String";
        }
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        if (null != this.data) {
            dataOutputStream.writeUTF(this.data);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(this.validDestination);
        dataOutputStream.writeBoolean(this.toRefine);
        dataOutputStream.writeInt(this.realDistance);
        dataOutputStream.writeInt(this.criteriaNumber);
        dataOutputStream.writeInt(this.iconIndex);
        dataOutputStream.writeInt(this.subIconIndex);
        dataOutputStream.writeInt(this.longitude);
        dataOutputStream.writeInt(this.latitude);
        if (null != this.countryAbbreviation) {
            dataOutputStream.writeUTF(this.countryAbbreviation);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeBoolean(this.hasGeoIndex);
        dataOutputStream.writeInt(this.geoIndex);
        dataOutputStream.writeInt(this.additionalFlags);
        if (null != this.town) {
            dataOutputStream.writeUTF(this.town);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.street) {
            dataOutputStream.writeUTF(this.street);
        } else {
            dataOutputStream.writeUTF("");
        }
        return true;
    }
}

