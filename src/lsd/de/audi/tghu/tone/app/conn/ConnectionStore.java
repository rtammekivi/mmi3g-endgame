// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.tone.app.conn;

public class ConnectionStore
{
    private final ConnectionList fadedInConnections;
    private final ConnectionList startedConnections;
    private final ConnectionList pausedConnections;
    private int activeConnection;
    private int activeEntertainmentConnection;
    
    public ConnectionStore() {
        this.fadedInConnections = new ConnectionList(10);
        this.startedConnections = new ConnectionList(10);
        this.pausedConnections = new ConnectionList(10);
        this.activeConnection = 0;
        this.activeEntertainmentConnection = 0;
    }
    
    public void fadedIn(final int n) {
        this.fadedInConnections.add(n);
    }
    
    public void startConnection(final int n) {
        this.startedConnections.add(n);
        this.pausedConnections.remove(n);
    }
    
    public void pauseConnection(final int n) {
        this.pausedConnections.add(n);
        this.startedConnections.remove(n);
        this.fadedInConnections.remove(n);
    }
    
    public void stopConnection(final int n) {
        this.pausedConnections.remove(n);
        this.startedConnections.remove(n);
        this.fadedInConnections.remove(n);
    }
    
    public int[] getStartedConnections() {
        return this.startedConnections.toArray();
    }
    
    public boolean hasPausedConnections() {
        return this.pausedConnections.toArray().length > 0;
    }
    
    public void setActiveConnection(final int activeConnection) {
        this.activeConnection = activeConnection;
    }
    
    public void setActiveEntertainmentConnection(final int activeEntertainmentConnection) {
        this.activeEntertainmentConnection = activeEntertainmentConnection;
    }
    
    public int getActiveEntertainmentConnection() {
        return this.activeEntertainmentConnection;
    }
    
    public boolean hasFocus(final int n) {
        return n == this.activeConnection;
    }
    
    public boolean isStarted(final int n) {
        return this.startedConnections.contains(n);
    }
    
    public boolean isFadedIn(final int n) {
        return this.fadedInConnections.contains(n);
    }
    
    public boolean isEntMuteActive() {
        return this.startedConnections.contains(8);
    }
    
    public boolean isMuteActive() {
        return this.startedConnections.contains(8) || this.startedConnections.contains(3) || this.startedConnections.contains(7);
    }
    
    public boolean isNaviActive() {
        return this.startedConnections.contains(116) || this.startedConnections.contains(117);
    }
    
    public boolean isSDSActive() {
        return this.startedConnections.contains(112) || this.startedConnections.contains(113);
    }
    
    public boolean isPhoneActive() {
        final int[] phoneConnections = getPhoneConnections();
        for (int i = 0; i < phoneConnections.length; ++i) {
            if (this.startedConnections.contains(phoneConnections[i])) {
                return true;
            }
        }
        return false;
    }
    
    public boolean isTAActive() {
        return this.startedConnections.contains(31) || this.startedConnections.contains(33) || this.startedConnections.contains(32) || this.startedConnections.contains(34);
    }
    
    public int getStartedTaConnection() {
        if (this.startedConnections.contains(31)) {
            return 31;
        }
        if (this.startedConnections.contains(33)) {
            return 33;
        }
        if (this.startedConnections.contains(32)) {
            return 32;
        }
        if (this.startedConnections.contains(34)) {
            return 34;
        }
        return 0;
    }
    
    public boolean isRingtoneActive() {
        return this.startedConnections.contains(98);
    }
    
    public String toString() {
        final StringBuffer sb = new StringBuffer();
        sb.append("\n");
        sb.append("Started connections: ");
        sb.append(this.startedConnections);
        sb.append("\n");
        sb.append("FadedIn connections: ");
        sb.append(this.fadedInConnections);
        sb.append("\n");
        sb.append("\n");
        sb.append("Active connection: ");
        sb.append(this.activeConnection);
        sb.append("\n");
        sb.append("Active entertainment connection: ");
        sb.append(this.activeEntertainmentConnection);
        return sb.toString();
    }
    
    public static boolean isMediaConnection(final int n) {
        switch (n) {
            case 16:
            case 18:
            case 19:
            case 20:
            case 22:
            case 23:
            case 29: {
                return true;
            }
            default: {
                return false;
            }
        }
    }
    
    public static boolean isTVConnection(final int n) {
        return 29 == n;
    }
    
    public static boolean isTunerConnection(final int n) {
        switch (n) {
            case 12:
            case 13:
            case 14:
            case 26:
            case 28: {
                return true;
            }
            default: {
                return false;
            }
        }
    }
    
    public static boolean isTAConnection(final int n) {
        switch (n) {
            case 31:
            case 32: {
                return true;
            }
            default: {
                return false;
            }
        }
    }
    
    public static int[] getPhoneConnections() {
        return new int[] { 100, 99, 102, 101, 105, 104, 107, 106, 110, 111, 98 };
    }
}
