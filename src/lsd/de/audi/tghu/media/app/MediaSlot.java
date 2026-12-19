/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.tghu.media.app.ATIPServices;

public class MediaSlot {
    public static final int SS_EMPTY = 0;
    public static final int SS_LOADING = 1;
    public static final int SS_LOADED = 2;
    public static final int SS_UNREADABLE = 3;
    public static final int SS_UNSUPPORTED = 4;
    private int state = 1;
    private int mediaType = 0;
    private String mediaID = null;
    private String mediaName = null;
    private Flags mediaFlags = new Flags();
    private long dsiDeviceID = 0L;
    private long dsiMediaID = 0L;
    private boolean stream = false;

    public String toString() {
        StringBuffer stringBuffer = new StringBuffer(200);
        stringBuffer.append("MediaSlot (state:");
        stringBuffer.append(this.state);
        stringBuffer.append(", mediaType:");
        stringBuffer.append(this.mediaType);
        stringBuffer.append(", mediaID:");
        stringBuffer.append(this.mediaID);
        stringBuffer.append(", mediaName:");
        stringBuffer.append(this.mediaName);
        stringBuffer.append(", dsiDeviceID:");
        stringBuffer.append(this.dsiDeviceID);
        stringBuffer.append(", dsiMediaID:");
        stringBuffer.append(this.dsiMediaID);
        stringBuffer.append(")");
        return stringBuffer.toString();
    }

    public void setEmpty(long l, long l2) {
        this.state = 0;
        this.mediaType = 0;
        this.mediaID = null;
        this.mediaName = null;
        this.mediaFlags.setFlags(true, false, false, false, false, false, false);
        this.dsiDeviceID = l;
        this.dsiMediaID = l2;
    }

    public void setLoading(long l, long l2) {
        this.state = 1;
        if (l != this.dsiDeviceID || l2 != this.dsiMediaID) {
            this.mediaType = 0;
            this.mediaID = null;
            this.mediaName = null;
            this.mediaFlags.setFlags(false, false, false, false, false, false, false);
        }
        this.dsiDeviceID = l;
        this.dsiMediaID = l2;
    }

    public void setMedia(int n, String string, String string2, Flags flags, long l, long l2) {
        this.state = 2;
        this.mediaType = n;
        this.mediaID = string;
        this.mediaName = string2;
        this.mediaFlags.setFlags(flags);
        this.dsiDeviceID = l;
        this.dsiMediaID = l2;
    }

    public void setUnreadable(long l, long l2) {
        this.state = 3;
        this.mediaType = 0;
        this.mediaID = null;
        this.mediaName = null;
        this.mediaFlags.setFlags(true, false, false, false, true, false, false);
        this.dsiDeviceID = l;
        this.dsiMediaID = l2;
    }

    public void setUnsupported(long l, long l2) {
        this.state = 4;
        this.mediaType = 0;
        this.mediaID = null;
        this.mediaName = null;
        this.mediaFlags.setFlags(true, false, false, false, true, false, false);
        this.dsiDeviceID = l;
        this.dsiMediaID = l2;
    }

    public void setUnsupported(long l, long l2, boolean bl) {
        this.state = 4;
        this.mediaType = 0;
        this.mediaID = null;
        this.mediaName = null;
        this.mediaFlags.setFlags(true, false, false, false, true, false, true);
        this.dsiDeviceID = l;
        this.dsiMediaID = l2;
    }

    public int getState() {
        return this.state;
    }

    public int getContentType() {
        int n = -1;
        switch (this.mediaType) {
            case 1: {
                n = 0;
                break;
            }
            case 3: 
            case 4: 
            case 5: 
            case 6: {
                n = 4;
                break;
            }
            case 2: 
            case 7: 
            case 9: 
            case 10: 
            case 11: 
            case 12: {
                n = 1;
                break;
            }
            case 13: {
                n = this.stream ? 7 : 1;
                break;
            }
            case 8: {
                n = 8;
                break;
            }
            case 14: 
            case 15: {
                n = 7;
                break;
            }
            default:
        }
        return n;
    }

    public void setStream() {
        this.stream = true;
    }

    public int getMediaType() {
        return this.mediaType;
    }

    public String getMediaID() {
        return this.mediaID;
    }

    public String getMediaName() {
        return this.mediaName;
    }

    public Flags getFlags() {
        return this.mediaFlags;
    }

    public boolean isScanFinished() {
        return this.mediaFlags.scanFinished || this.stream || !this.mediaFlags.dataAvailable;
    }

    public boolean isUnreadable() {
        return this.mediaFlags.unreadable || this.state == 3;
    }

    public boolean isUnsupported() {
        return this.state == 4;
    }

    public boolean hasData() {
        return this.mediaFlags.dataAvailable;
    }

    public boolean hasPlayableData() {
        return this.mediaFlags.playableDataAvailable && this.mediaFlags.dataAvailable || this.mediaType == 6 || this.mediaType == 5;
    }

    public boolean isPMLBlocked() {
        return this.mediaFlags.pmlBlocked;
    }

    public boolean hasWrongRegionCode() {
        return this.mediaFlags.regionCodeWrong;
    }

    public long getDSDeviceID() {
        return this.dsiDeviceID;
    }

    public long getDSMediaID() {
        return this.dsiMediaID;
    }

    public boolean isLoaded() {
        return this.state == 2;
    }

    public boolean isLoading() {
        return this.state == 1;
    }

    public boolean isEmpty() {
        return this.state == 0;
    }

    public static final String getMediaTypeName(int n) {
        switch (n) {
            case 1: {
                return ATIPServices.getHMIService().getText(7009);
            }
            case 2: {
                return ATIPServices.getHMIService().getText(7011);
            }
            case 3: 
            case 4: {
                return ATIPServices.getHMIService().getText(7029);
            }
            case 5: {
                return ATIPServices.getHMIService().getText(7015);
            }
            case 6: {
                return ATIPServices.getHMIService().getText(7016);
            }
            case 7: {
                return ATIPServices.getHMIService().getText(7011);
            }
            case 9: {
                return ATIPServices.getHMIService().getText(7024);
            }
            case 10: {
                return ATIPServices.getHMIService().getText(7027);
            }
            case 13: 
            case 14: 
            case 15: {
                return ATIPServices.getHMIService().getText(7010);
            }
            case 11: {
                return ATIPServices.getHMIService().getText(7020);
            }
        }
        return "";
    }

    public static class Flags {
        private boolean scanFinished;
        private boolean playableDataAvailable;
        private boolean regionCodeWrong;
        private boolean pmlBlocked;
        private boolean unreadable;
        private boolean dataAvailable;
        private boolean overcurrent;

        public Flags() {
            this.setFlags(true, true, false, false, false, true, false);
        }

        public Flags(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6) {
            this.setFlags(bl, bl2, bl3, bl4, bl5, bl6, false);
        }

        private void setFlags(Flags flags) {
            this.scanFinished = flags.scanFinished;
            this.playableDataAvailable = flags.playableDataAvailable;
            this.regionCodeWrong = flags.regionCodeWrong;
            this.pmlBlocked = flags.pmlBlocked;
            this.unreadable = flags.unreadable;
            this.dataAvailable = flags.dataAvailable;
            this.overcurrent = flags.overcurrent;
        }

        private void setFlags(boolean bl, boolean bl2, boolean bl3, boolean bl4, boolean bl5, boolean bl6, boolean bl7) {
            this.scanFinished = bl;
            this.playableDataAvailable = bl2;
            this.regionCodeWrong = bl3;
            this.pmlBlocked = bl4;
            this.unreadable = bl5;
            this.dataAvailable = bl6;
            this.overcurrent = bl7;
        }

        public boolean isUnreadable() {
            return this.unreadable;
        }

        public boolean needsOvercurrent() {
            return this.overcurrent;
        }

        public boolean isDataAvailable() {
            return this.dataAvailable;
        }

        public boolean isPlayableDataAvailable() {
            return this.playableDataAvailable;
        }

        public boolean isPmlBlocked() {
            return this.pmlBlocked;
        }

        public boolean isRegionCodeWrong() {
            return this.regionCodeWrong;
        }

        public boolean isScanFinished() {
            return this.scanFinished;
        }
    }
}

