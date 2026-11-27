/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.waveplayer;

import de.audi.atip.log.LogChannel;
import de.audi.tghu.waveplayer.WavePlayerClient;
import de.audi.tghu.waveplayer.WavePlayerListener;
import java.util.ArrayList;
import java.util.List;
import org.dsi.ifc.waveplayer.DSIWavePlayer;
import org.dsi.ifc.waveplayer.DSIWavePlayerListener;

public class WavePlayerMaster {
    static final int NO_SESSION = -1;
    static final int REQUEST_NONE = -1;
    static final int REQUEST_PLAY_ONCE = 0;
    static final int REQUEST_PLAY_REPEATEDLY = 1;
    static final int REQUEST_ABORT = 2;
    static final int REQUEST_INTERRUPT = 3;
    static final int PLAY_ACTIVE_TONE = 0;
    static final int PLAY_DEFAULT_TONE = 1;
    private final Object mutex = new Object();
    private final RequestQueue queue = new RequestQueue();
    private final DSIWavePlayerListener dsiListener = new DSIWavePlayerListenerImpl();
    final LogChannel lc;
    private DSIWavePlayer dsiWavePlayer;
    private WavePlayerListener playToneListener;
    private Request lastClientRequest;
    private int playerState = 0;
    private int activeSession = -1;
    private final List listeners = new ArrayList();
    private short currentPlayToneInfo = (short)-1;

    public WavePlayerMaster(LogChannel logChannel) {
        this.lc = logChannel;
    }

    void addListener(WavePlayerListener wavePlayerListener) {
        this.lc.log(10000000, 2033369, (Object)wavePlayerListener);
        this.listeners.add(wavePlayerListener);
        if (this.currentPlayToneInfo != -1) {
            this.lc.log(10000000, 2033370, (Object)wavePlayerListener, (long)this.currentPlayToneInfo);
            wavePlayerListener.playToneInfo(this.currentPlayToneInfo);
        }
    }

    void registerDSI(DSIWavePlayer dSIWavePlayer) {
        this.dsiWavePlayer = dSIWavePlayer;
    }

    DSIWavePlayerListener getDSIListener() {
        return this.dsiListener;
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void playOnce(WavePlayerClient wavePlayerClient) {
        this.lc.log(10000000, 2033371, (Object)wavePlayerClient);
        synchronized (this.mutex) {
            this.queue.clear();
            if (!this.canPlay(wavePlayerClient)) {
                return;
            }
            boolean bl = this.callDSIaudioTrigger(0, wavePlayerClient.getRequestedTone());
            if (bl) {
                this.lastClientRequest = new Request(wavePlayerClient, 0);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void playRepeatedly(WavePlayerClient wavePlayerClient) {
        this.lc.log(10000000, 2033372, (long)wavePlayerClient.sessionID);
        synchronized (this.mutex) {
            this.queue.clear();
            if (!this.canPlay(wavePlayerClient)) {
                return;
            }
            boolean bl = this.callDSIaudioTrigger(1, wavePlayerClient.getRequestedTone());
            if (bl) {
                this.lastClientRequest = new Request(wavePlayerClient, 1);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void abort(WavePlayerClient wavePlayerClient) {
        this.lc.log(10000000, 2033373, (long)wavePlayerClient.sessionID);
        synchronized (this.mutex) {
            if (!this.canAbort(wavePlayerClient)) {
                return;
            }
            boolean bl = this.callDSIaudioTrigger(2, wavePlayerClient.getRequestedTone());
            if (bl) {
                this.lastClientRequest = new Request(wavePlayerClient, 2);
            }
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    void setPlayTone(WavePlayerListener wavePlayerListener, short s) {
        synchronized (this.mutex) {
            this.playToneListener = wavePlayerListener;
        }
        this.callDSIsetPlayTone(s);
    }

    private boolean isDSIRegistered() {
        if (this.dsiWavePlayer != null) {
            return true;
        }
        this.lc.log(10000, 2033374);
        return false;
    }

    private boolean canPlay(WavePlayerClient wavePlayerClient) {
        boolean bl;
        switch (this.playerState) {
            case 0: {
                this.lc.log(10000000, 2033375, (Object)wavePlayerClient);
                bl = true;
                break;
            }
            case 3: {
                this.lc.log(10000000, 2033376, (Object)wavePlayerClient);
                this.queue.add(new Request(wavePlayerClient, wavePlayerClient.getLastRequest()));
                bl = false;
                break;
            }
            case 1: {
                this.lc.log(10000000, 2033377, (Object)wavePlayerClient);
                this.queue.add(new Request(this.lastClientRequest.client, 3));
                this.queue.add(new Request(wavePlayerClient, wavePlayerClient.getLastRequest()));
                bl = false;
                break;
            }
            case 2: {
                this.lc.log(10000000, 2033378, (Object)wavePlayerClient);
                this.interrupt(wavePlayerClient);
                this.queue.add(new Request(wavePlayerClient, wavePlayerClient.getLastRequest()));
                bl = false;
                break;
            }
            default: {
                this.lc.log(10000, 2033379, (Object)wavePlayerClient, (long)this.playerState);
                bl = false;
            }
        }
        this.activeSession = wavePlayerClient.sessionID;
        return bl;
    }

    private void interrupt(WavePlayerClient wavePlayerClient) {
        if (this.lastClientRequest != null) {
            this.updateListenerState(this.lastClientRequest.client, 3);
            this.callDSIaudioTrigger(2, wavePlayerClient.getRequestedTone());
            this.lastClientRequest = new Request(this.lastClientRequest.client, 3);
        }
    }

    private boolean canAbort(WavePlayerClient wavePlayerClient) {
        if (this.activeSession == -1) {
            this.lc.log(100000, 2033380);
            return false;
        }
        if (wavePlayerClient.sessionID != this.activeSession) {
            this.lc.log(1000000, 2033381);
            return false;
        }
        switch (this.playerState) {
            case 0: 
            case 3: {
                this.lc.log(10000000, 2033382);
                return false;
            }
            case 1: {
                this.lc.log(10000000, 2033383);
                this.queue.add(new Request(wavePlayerClient, 2));
                return false;
            }
            case 2: {
                this.lc.log(10000000, 2033384);
                return true;
            }
        }
        this.lc.log(10000, 2033385, (long)this.playerState);
        return false;
    }

    private void updateListenerState(WavePlayerClient wavePlayerClient, int n) {
        if (wavePlayerClient != null && wavePlayerClient.listener != null) {
            wavePlayerClient.listener.state(n);
        }
    }

    private void updateClientState(int n) {
        if (this.lastClientRequest == null) {
            return;
        }
        block0 : switch (n) {
            case 2: {
                if (this.lastClientRequest.id == 0 || this.lastClientRequest.id == 1) {
                    this.lc.log(10000000, 2033386, (long)this.lastClientRequest.client.sessionID);
                    this.updateListenerState(this.lastClientRequest.client, 0);
                }
                break;
            }
            case 0: {
                switch (this.lastClientRequest.id) {
                    case 2: {
                        this.lc.log(10000000, 2033387, (long)this.lastClientRequest.client.sessionID);
                        this.updateListenerState(this.lastClientRequest.client, 1);
                        break block0;
                    }
                    case 3: {
                        this.lc.log(10000000, 2033388, (long)this.lastClientRequest.client.sessionID);
                        this.updateListenerState(this.lastClientRequest.client, 3);
                        break block0;
                    }
                }
                this.lc.log(10000000, 2033389, (long)this.lastClientRequest.client.sessionID);
                this.updateListenerState(this.lastClientRequest.client, 2);
                break;
            }
            case 1: 
            case 3: {
                break;
            }
            default: {
                this.lc.log(10000, 2033390, (long)n);
            }
        }
    }

    private boolean isPreviousRequestAbort() {
        try {
            return this.lastClientRequest.id == 2 || this.lastClientRequest.id == 3;
        }
        catch (NullPointerException nullPointerException) {
            return false;
        }
    }

    /*
     * WARNING - Removed try catching itself - possible behaviour change.
     */
    private boolean callDSIaudioTrigger(int n, int n2) {
        if (!this.isDSIRegistered()) {
            return false;
        }
        synchronized (this.mutex) {
            if (n == 2 && this.isPreviousRequestAbort()) {
                this.lc.log(10000000, 2033391, (long)n, (long)n2);
                return false;
            }
            try {
                if (n2 == 0) {
                    this.lc.log(10000000, 2033392, (long)n);
                    this.dsiWavePlayer.audioTrigger(n);
                } else {
                    this.lc.log(10000000, 2033393, (long)n);
                    this.dsiWavePlayer.audioTriggerDefaultTone(n);
                }
                return true;
            }
            catch (Exception exception) {
                String string = n2 == 0 ? "audioTrigger" : "audioTriggerDefaultTone";
                this.lc.log(10000, 2033394, (Object)string, (long)n, (Throwable)exception);
                return false;
            }
        }
    }

    private void callDSIsetPlayTone(short s) {
        if (!this.isDSIRegistered()) {
            return;
        }
        try {
            this.lc.log(10000000, 2033395, (long)s);
            this.dsiWavePlayer.setPlayTone(s);
        }
        catch (Exception exception) {
            this.lc.log(10000, 2033396, (Throwable)exception);
        }
    }

    private class DSIWavePlayerListenerImpl
    implements DSIWavePlayerListener {
        private DSIWavePlayerListenerImpl() {
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updateAudioRequest(int i, int i2) {
            if (i2 != 1) {
                WavePlayerMaster.this.lc.log(1000000, 2033397, i2);
                return;
            }
            if (WavePlayerMaster.this.lc.getCurrentLogThreshold() < 100000000) {
                WavePlayerMaster.this.lc.log(10000000, 2033398, i);
            } else {
                String string;
                switch (i) {
                    case 2:
                        string = "PLAYERSTATE_ACTIVE";
                        break;
                    case 0:
                        string = "PLAYERSTATE_IDLE";
                        break;
                    case 3:
                        string = "PLAYERSTATE_PROCESSING_ABORT";
                        break;
                    case 1:
                        string = "PLAYERSTATE_PROCESSING_PLAY";
                        break;
                    case 4:
                        string = "PLAYERSTATE_NO_AM";
                        break;
                    default:
                        string = Integer.toString(i);
                        break;
                }
                WavePlayerMaster.this.lc.log(100000000, 2033398, string);
            }
            synchronized (WavePlayerMaster.this.mutex) {
                WavePlayerMaster.this.updateClientState(i);
                WavePlayerMaster.this.playerState = i;
                Request request = WavePlayerMaster.this.queue.get();
                if (request == null) {
                    return;
                }
                switch (i) {
                    case 2:
                        if (request.id == 2 || request.id == 3) {
                            WavePlayerMaster.this.lc.log(10000000, 2033399);
                            WavePlayerMaster.this.queue.remove();
                            WavePlayerMaster.this.abort(request.client);
                            return;
                        }
                        break;
                    case 0:
                        if (request.id == 0) {
                            WavePlayerMaster.this.lc.log(10000000, 2033400);
                            WavePlayerMaster.this.queue.remove();
                            WavePlayerMaster.this.playOnce(request.client);
                            return;
                        } else {
                            if (request.id == 1) {
                                WavePlayerMaster.this.lc.log(10000000, 2033401);
                                WavePlayerMaster.this.queue.remove();
                                WavePlayerMaster.this.playRepeatedly(request.client);
                                return;
                            }
                        }
                        break;
                }
            }
        }

        public void audioTrigger(int n) {
            if (WavePlayerMaster.this.lc.getCurrentLogThreshold() < 100000000) {
                WavePlayerMaster.this.lc.log(10000000, 2033402, (long)n);
            } else {
                String string;
                switch (n) {
                    case 2: {
                        string = "AUDIOSTATE_ABORT";
                        break;
                    }
                    case 0: {
                        string = "AUDIOSTATE_ACTIVE";
                        break;
                    }
                    case 3: {
                        string = "AUDIOSTATE_BUSY";
                        break;
                    }
                    case 1: {
                        string = "AUDIOSTATE_FINISHED";
                        break;
                    }
                    case 4: {
                        string = "AUDIOSTATE_PROCESSING";
                        break;
                    }
                    default: {
                        string = "UNKNOWN";
                    }
                }
                WavePlayerMaster.this.lc.log(100000000, 2033402, (Object)string);
            }
        }

        /*
         * WARNING - Removed try catching itself - possible behaviour change.
         */
        public void updatePlayToneInfo(short s, int n) {
            if (n == 1) {
                WavePlayerMaster.this.lc.log(10000000, 2033403, (long)s);
                WavePlayerMaster.this.currentPlayToneInfo = s;
                synchronized (WavePlayerMaster.this.mutex) {
                    if (WavePlayerMaster.this.playToneListener != null) {
                        WavePlayerMaster.this.playToneListener = null;
                    }
                }
                for (int i = 0, n2 = WavePlayerMaster.this.listeners.size(); i < n2; ++i) {
                    WavePlayerListener wavePlayerListener = (WavePlayerListener)WavePlayerMaster.this.listeners.get(i);
                    WavePlayerMaster.this.lc.log(10000000, 2033404, (Object)wavePlayerListener, (long)s);
                    wavePlayerListener.playToneInfo(s);
                }
            } else {
                WavePlayerMaster.this.lc.log(1000000, 2033405, (long)n);
            }
        }

        public void setPlayTone(int n) {
            if (WavePlayerMaster.this.lc.getCurrentLogThreshold() < 100000000) {
                WavePlayerMaster.this.lc.log(10000000, 2033406, (long)n);
            } else {
                String string;
                switch (n) {
                    case 0: {
                        string = "SUCCESS";
                        break;
                    }
                    case 1: {
                        string = "INVALID_TONE_ID";
                        break;
                    }
                    default: {
                        string = Integer.toString(n);
                    }
                }
                WavePlayerMaster.this.lc.log(100000000, 2033406, (Object)string);
            }
        }

        public void asyncException(int n, String string, int n2) {
            WavePlayerMaster.this.lc.log(10000, 2033407, (Object)string, (long)n, (long)n2);
        }
    }

    private static class Request {
        final WavePlayerClient client;
        final int id;

        Request(WavePlayerClient wavePlayerClient, int n) {
            this.client = wavePlayerClient;
            this.id = n;
        }
    }

    private static class RequestQueue {
        private final List list = new ArrayList();

        private RequestQueue() {
        }

        void add(Request request) {
            this.list.add(request);
        }

        Request get() {
            if (this.list.size() > 0) {
                return (Request)this.list.get(0);
            }
            return null;
        }

        Request remove() {
            if (this.list.size() > 0) {
                return (Request)this.list.remove(0);
            }
            return null;
        }

        void clear() {
            this.list.clear();
        }
    }
}

