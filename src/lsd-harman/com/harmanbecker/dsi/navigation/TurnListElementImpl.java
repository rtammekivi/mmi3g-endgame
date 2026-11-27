/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import com.harmanbecker.dsi.navigation.ManeuverElementImpl;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.ManeuverElement;
import org.dsi.ifc.navigation.TurnListElement;

public final class TurnListElementImpl
extends TurnListElement
implements DSIStreamElement {
    public TurnListElementImpl() {
    }

    public TurnListElementImpl(long l, long l2, ManeuverElement[] maneuverElementArray, String string, String string2, int n, int n2) {
        super(l, l2, maneuverElementArray, string, string2, n, n2);
    }

    public TurnListElementImpl(TurnListElement turnListElement) {
        super(turnListElement.distance, turnListElement.eta, turnListElement.maneuver, turnListElement.turnToStreet, turnListElement.streetIconText, turnListElement.streetIconId, turnListElement.exitNumber);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 48;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.distance = dataInputStream.readLong();
        this.eta = dataInputStream.readLong();
        int n = dataInputStream.readInt();
        this.maneuver = new ManeuverElement[n];
        if (0 < n) {
            for (int i = 0; i < n; ++i) {
                ManeuverElementImpl maneuverElementImpl = new ManeuverElementImpl();
                maneuverElementImpl.decodePayload(dataInputStream);
                this.maneuver[i] = maneuverElementImpl;
            }
        }
        try {
            this.turnToStreet = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.turnToStreet = "Invalid String";
        }
        try {
            this.streetIconText = dataInputStream.readUTF();
        }
        catch (Exception exception) {
            this.streetIconText = "Invalid String";
        }
        this.streetIconId = dataInputStream.readInt();
        this.exitNumber = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeLong(this.distance);
        dataOutputStream.writeLong(this.eta);
        if (null != this.maneuver) {
            dataOutputStream.writeInt(this.maneuver.length);
            for (int i = 0; i < this.maneuver.length; ++i) {
                ManeuverElementImpl maneuverElementImpl = new ManeuverElementImpl(this.maneuver[i]);
                maneuverElementImpl.encodePayload(dataOutputStream);
            }
        } else {
            dataOutputStream.writeInt(0);
        }
        if (null != this.turnToStreet) {
            dataOutputStream.writeUTF(this.turnToStreet);
        } else {
            dataOutputStream.writeUTF("");
        }
        if (null != this.streetIconText) {
            dataOutputStream.writeUTF(this.streetIconText);
        } else {
            dataOutputStream.writeUTF("");
        }
        dataOutputStream.writeInt(this.streetIconId);
        dataOutputStream.writeInt(this.exitNumber);
        return true;
    }
}

