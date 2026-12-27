package de.audi.tghu.tone.app.volume.popup;

class AudioSource implements Comparable {
    static final int NAVI = 1;
    static final int TA = 2;
    static final int SDS = 3;
    static final int RINGING = 4;
    static final int PHONE_CALL = 5;
    static final int TMC = 7;
    static final int ENT_MUTE = 8;
    static final int ENT_VOL_LOCK = 9;
    static final int ENTERTAINMENT = 10;
    static final int VOL_MENU = 11;
    static final int COUNT = 12;

    final int type;
    final int titleText;

    AudioSource(int type) {
        this.type = type;
        switch (type) {
            case RINGING: {
                this.titleText = 1;
                break;
            }
            case PHONE_CALL: {
                this.titleText = 2;
                break;
            }
            case NAVI: {
                this.titleText = 4;
                break;
            }
            case TMC: {
                this.titleText = 5;
                break;
            }
            case SDS: {
                this.titleText = 6;
                break;
            }
            case TA: {
                this.titleText = 7;
                break;
            }
            default: {
                this.titleText = 0;
            }
        }
    }

    public int compareTo(Object object) {
        return this.type - ((AudioSource)object).type;
    }

    public boolean equals(Object object) {
        return object instanceof AudioSource && ((AudioSource)object).type == this.type;
    }

    public int hashCode() {
        return this.type;
    }

    static int typeOf(int connection) {
        switch (connection) {
            case 116:
            case 117: {
                return NAVI;
            }
            case 31:
            case 32:
            case 33:
            case 34: {
                return TA;
            }
            case 112:
            case 113: {
                return SDS;
            }
            case 87:
            case 98:
            case 103: {
                return RINGING;
            }
            case 97:
            case 99:
            case 100:
            case 101:
            case 102:
            case 104:
            case 105:
            case 106:
            case 107:
            case 110:
            case 111: {
                return PHONE_CALL;
            }
            case 114:
            case 115:
            case 118:
            case 119: {
                return TMC;
            }
            case 8: {
                return ENT_MUTE;
            }
            case 5: {
                return ENT_VOL_LOCK;
            }
            case 83:
            case 84:
            case 86:
            case 90: {
                return VOL_MENU;
            }
        }
        return ENTERTAINMENT;
    }
}
