/*
 * Decompiled with CFR 0.152.
 */
package com.harmanbecker.dsi.navigation;

import com.harmanbecker.dsi.base.DSIStream;
import com.harmanbecker.dsi.base.DSIStreamElement;
import java.io.DataInputStream;
import java.io.DataOutputStream;
import java.io.IOException;
import org.dsi.ifc.navigation.DistanceToNextManeuver;

public final class DistanceToNextManeuverImpl
extends DistanceToNextManeuver
implements DSIStreamElement {
    public DistanceToNextManeuverImpl() {
    }

    public DistanceToNextManeuverImpl(boolean bl, int n, boolean bl2, int n2) {
        super(bl, n, bl2, n2);
    }

    public DistanceToNextManeuverImpl(DistanceToNextManeuver distanceToNextManeuver) {
        super(distanceToNextManeuver.showDistance, distanceToNextManeuver.distance, distanceToNextManeuver.showBargraph, distanceToNextManeuver.bargraph);
    }

    public short getComponentType() {
        return 11;
    }

    public short getElementType() {
        return 49;
    }

    public boolean decodePayload(DataInputStream dataInputStream) throws IOException {
        this.showDistance = dataInputStream.readBoolean();
        this.distance = dataInputStream.readInt();
        this.showBargraph = dataInputStream.readBoolean();
        this.bargraph = dataInputStream.readInt();
        return true;
    }

    public boolean decodePayload(DSIStream dSIStream) throws IOException {
        DataInputStream dataInputStream = dSIStream.getPayloadDataInputStream();
        return this.decodePayload(dataInputStream);
    }

    public boolean encodePayload(DataOutputStream dataOutputStream) throws IOException {
        dataOutputStream.writeBoolean(this.showDistance);
        dataOutputStream.writeInt(this.distance);
        dataOutputStream.writeBoolean(this.showBargraph);
        dataOutputStream.writeInt(this.bargraph);
        return true;
    }
}

