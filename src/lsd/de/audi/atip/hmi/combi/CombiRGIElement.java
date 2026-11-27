/*
 * Decompiled with CFR 0.152.
 */
package de.audi.atip.hmi.combi;

import de.audi.atip.hmi.combi.AbstractCombiElement;

public class CombiRGIElement
extends AbstractCombiElement {
    public short[] rgiStream;

    public final void copy(CombiRGIElement combiRGIElement) {
        super.copy(combiRGIElement);
        if (this.rgiStream != null) {
            combiRGIElement.rgiStream = new short[this.rgiStream.length];
            for (int i = 0; i < this.rgiStream.length; ++i) {
                combiRGIElement.rgiStream[i] = this.rgiStream[i];
            }
        } else {
            combiRGIElement.rgiStream = null;
        }
    }

    public void reset() {
        this.rgiStream = null;
        this.dirty = true;
    }

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer("stream: [");
        if (this.rgiStream != null) {
            for (int i = 0; i < this.rgiStream.length; ++i) {
                stringBuffer.append(this.rgiStream[i]).append(" ");
            }
        }
        stringBuffer.append("]");
        return stringBuffer.toString();
    }
}

