/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.navi.app.sds;

class PLFEntry {
    private String ortho;
    private String poiID;

    PLFEntry(String string, String string2) {
        this.ortho = string;
        this.poiID = string2;
    }

    public String toString() {
        return "ortho: " + this.ortho + "; id: " + this.poiID;
    }

    String getOrtho() {
        return this.ortho;
    }

    String getPOIID() {
        if (this.poiID == null) {
            return null;
        }
        int n = this.poiID.lastIndexOf("#");
        if (n == -1) {
            return this.poiID;
        }
        return this.poiID.substring(n + 1);
    }
}

