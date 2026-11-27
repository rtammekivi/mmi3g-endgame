/*
 * Decompiled with CFR 0.152.
 */
package org.dsi.ifc.media;

import java.io.StringWriter;

public class Capabilities {
    public boolean skipFwd;
    public boolean skipBwd;
    public boolean browseWhilePlay;
    public boolean fastFwd;
    public boolean fastBwd;
    public boolean sloMoFwd;
    public boolean sloMoBwd;
    public boolean stillFwd;
    public boolean stillBwd;
    public boolean play;
    public boolean resume;
    public boolean pause;
    public boolean stop;
    public boolean setEntry;
    public boolean setTimePos;
    public boolean playbackModes;
    public boolean detailInfos;
    public boolean listHandling;

    public Capabilities() {
        this.skipFwd = false;
        this.skipBwd = false;
        this.browseWhilePlay = false;
        this.fastFwd = false;
        this.fastBwd = false;
        this.sloMoFwd = false;
        this.sloMoBwd = false;
        this.stillFwd = false;
        this.stillBwd = false;
        this.play = false;
        this.resume = false;
        this.pause = false;
        this.stop = false;
        this.setEntry = false;
        this.setTimePos = false;
        this.playbackModes = false;
        this.detailInfos = false;
        this.listHandling = false;
    }

    public Capabilities(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7, boolean bl8, boolean bl9, boolean bl10, boolean bl11, boolean bl12, boolean bl13, boolean bl14, boolean bl15, boolean bl16, boolean bl17, boolean bl18) {
        this.skipFwd = bl;
        this.skipBwd = bl2;
        this.browseWhilePlay = bl3;
        this.fastFwd = bl4;
        this.fastBwd = bl5;
        this.sloMoFwd = bl6;
        this.sloMoBwd = bl7;
        this.stillFwd = bl8;
        this.stillBwd = bl9;
        this.play = bl10;
        this.resume = bl11;
        this.pause = bl12;
        this.stop = bl13;
        this.setEntry = bl14;
        this.setTimePos = bl15;
        this.playbackModes = bl16;
        this.detailInfos = bl17;
        this.listHandling = bl18;
    }

    public boolean isSkipFwd() {
        return this.skipFwd;
    }

    public boolean isSkipBwd() {
        return this.skipBwd;
    }

    public boolean isBrowseWhilePlay() {
        return this.browseWhilePlay;
    }

    public boolean isFastFwd() {
        return this.fastFwd;
    }

    public boolean isFastBwd() {
        return this.fastBwd;
    }

    public boolean isSloMoFwd() {
        return this.sloMoFwd;
    }

    public boolean isSloMoBwd() {
        return this.sloMoBwd;
    }

    public boolean isStillFwd() {
        return this.stillFwd;
    }

    public boolean isStillBwd() {
        return this.stillBwd;
    }

    public boolean isPlay() {
        return this.play;
    }

    public boolean isResume() {
        return this.resume;
    }

    public boolean isPause() {
        return this.pause;
    }

    public boolean isStop() {
        return this.stop;
    }

    public boolean isSetEntry() {
        return this.setEntry;
    }

    public boolean isSetTimePos() {
        return this.setTimePos;
    }

    public boolean isPlaybackModes() {
        return this.playbackModes;
    }

    public boolean isDetailInfos() {
        return this.detailInfos;
    }

    public boolean isListHandling() {
        return this.listHandling;
    }

    public String toString() {
        StringWriter stringWriter = new StringWriter();
        stringWriter.write("Capabilities(");
        stringWriter.write(String.valueOf(this.skipFwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.skipBwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.browseWhilePlay));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fastFwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.fastBwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sloMoFwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.sloMoBwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.stillFwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.stillBwd));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.play));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.resume));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.pause));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.stop));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.setEntry));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.setTimePos));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.playbackModes));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.detailInfos));
        stringWriter.write(",");
        stringWriter.write(String.valueOf(this.listHandling));
        stringWriter.write(")");
        return stringWriter.toString();
    }
}

