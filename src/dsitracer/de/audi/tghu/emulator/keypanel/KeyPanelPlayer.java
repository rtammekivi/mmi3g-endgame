/*
 * Decompiled with CFR 0.152.
 * 
 * Could not load the following classes:
 *  org.dsi.ifc.keypanel.EncoderInfo
 *  org.dsi.ifc.keypanel.KeyInfo
 */
package de.audi.tghu.emulator.keypanel;

import de.audi.tghu.emulator.keypanel.DSIKeyPanelPlayerAdapter;
import java.io.BufferedReader;
import java.io.File;
import java.io.FileReader;
import java.io.IOException;
import java.io.Reader;
import java.io.StringReader;
import java.util.StringTokenizer;
import org.dsi.ifc.keypanel.EncoderInfo;
import org.dsi.ifc.keypanel.KeyInfo;

public class KeyPanelPlayer {
    private DSIKeyPanelPlayerAdapter adapter;
    private boolean playing;
    private boolean loop;
    private double speed;
    private String _buffer = null;
    private boolean useBuffer;

    public KeyPanelPlayer(DSIKeyPanelPlayerAdapter dSIKeyPanelPlayerAdapter, double d, boolean bl) {
        this.speed = d;
        this.adapter = dSIKeyPanelPlayerAdapter;
        this.useBuffer = bl;
    }

    public synchronized boolean isPlaying() {
        return this.playing == true;
    }

    private synchronized void setPlaying(boolean bl) {
        this.playing = bl;
    }

    public boolean loop() {
        return this.loop;
    }

    public void play(File file, File file2) throws Exception {
        this.loop = false;
        if (this.isPlaying()) {
            return;
        }
        if (file != null && file.exists() && file.canRead()) {
            System.out.println("[KeyPanelPlayer] playing prepare " + file.getAbsolutePath());
            try {
                this.setPlaying(true);
                Thread thread = new Thread(new KeepPlayingSignal());
                thread.start();
                BufferedReader bufferedReader = new BufferedReader(new FileReader(file));
                String string;
                int n = 1;
                while ((string = bufferedReader.readLine()) != null) {
                    this.process(string, n);
                    ++n;
                }
                bufferedReader.close();
                this.setPlaying(false);
                System.out.println("[KeyPanelPlayer] prepare finished");
            }
            catch (Exception exception) {
                this.setPlaying(false);
                this.loop = false;
                throw exception;
            }
        }
        System.out.println("[KeyPanelPlayer] playing " + file2.getAbsolutePath());
        try {
            this.setPlaying(true);
            Thread thread = new Thread(new KeepPlayingSignal());
            thread.start();
            BufferedReader bufferedReader = null;
            if (this.useBuffer && this.readIntoBuffer(file2)) {
                bufferedReader = new BufferedReader(new StringReader(this._buffer));
            }
            if (bufferedReader == null) {
                bufferedReader = new BufferedReader(new FileReader(file2));
            }
            String string;
            int n = 1;
            while ((string = bufferedReader.readLine()) != null) {
                this.process(string, n);
                ++n;
            }
            bufferedReader.close();
            this.setPlaying(false);
            System.out.println("[KeyPanelPlayer] finished");
        }
        catch (Exception exception) {
            this.setPlaying(false);
            this.loop = false;
            throw exception;
        }
        while (this.loop) {
            System.out.print("[KeyPanelPlayer] playing " + file2.getAbsolutePath());
            try {
                this.setPlaying(true);
                BufferedReader bufferedReader = null;
                if (this.useBuffer && this._buffer != null) {
                    bufferedReader = new BufferedReader(new StringReader(this._buffer));
                }
                if (bufferedReader == null) {
                    bufferedReader = new BufferedReader(new FileReader(file2));
                }
                String string;
                int n = 1;
                while ((string = bufferedReader.readLine()) != null) {
                    this.process(string, n);
                    ++n;
                }
                bufferedReader.close();
                this.setPlaying(false);
                System.out.println("[KeyPanelPlayer] finished");
            }
            catch (Exception exception) {
                this.setPlaying(false);
                this.loop = false;
                throw exception;
            }
        }
    }

    private void process(String string, int n) {
        if (string == null || string.length() == 0) {
            return;
        }
        string = string.trim();
        if (string.startsWith("#")) {
            int n2 = string.indexOf("loop");
            if (n2 != -1) {
                this.loop = true;
            }
            return;
        }
        StringTokenizer stringTokenizer = new StringTokenizer(string, ":", false);
        int n3 = stringTokenizer.countTokens();
        if (n3 <= 1) {
            throw new IllegalArgumentException("illegal command format in line " + n);
        }
        String[] stringArray = new String[n3 - 1];
        String string2 = stringTokenizer.nextToken();
        int n4 = 0;
        while (stringTokenizer.hasMoreTokens()) {
            stringArray[n4] = stringTokenizer.nextToken();
            ++n4;
        }
        if (string2.equals("pause")) {
            if (stringArray.length != 1) {
                throw new IllegalArgumentException("pause need 1 argument");
            }
            this.pause(Long.parseLong(stringArray[0]));
        } else if (string2.equals("KeyInfo")) {
            if (stringArray.length != 3) {
                throw new IllegalArgumentException("KeyInfo needs 3 arguments");
            }
            this.updateKey(Integer.parseInt(stringArray[0]), Integer.parseInt(stringArray[1]), Integer.parseInt(stringArray[2]));
        } else if (string2.equals("EncoderInfo")) {
            if (stringArray.length != 3) {
                throw new IllegalArgumentException("EncoderInfo needs 3 arguments");
            }
            this.updateEncoder(Integer.parseInt(stringArray[0]), Integer.parseInt(stringArray[1]), Integer.parseInt(stringArray[2]));
        } else {
            throw new IllegalArgumentException("illegal command in line " + n);
        }
    }

    private void pause(long l) {
        try {
            long l2 = (long)((double)l / this.speed);
            if (l2 > 0L) {
                Thread.sleep(l2);
            }
        }
        catch (InterruptedException interruptedException) {
            // empty catch block
        }
    }

    private void updateKey(int n, int n2, int n3) {
        this.adapter.sendUpdateKey(new KeyInfo(n, n2, n3), 1);
    }

    private void updateEncoder(int n, int n2, int n3) {
        this.adapter.sendUpdateEncoder(new EncoderInfo(n, n2, (byte)n3), 1);
    }

    private boolean readIntoBuffer(File file) {
        char[] cArray = new char[1024];
        StringBuffer stringBuffer = new StringBuffer((int)file.length());
        Reader reader = null;
        try {
            reader = new FileReader(file);
            int n;
            while ((n = reader.read(cArray)) >= 0) {
                stringBuffer.append(cArray, 0, n);
            }
        }
        catch (IOException iOException) {
            return false;
        }
        finally {
            if (reader != null) {
                try {
                    reader.close();
                }
                catch (IOException iOException) {}
            }
        }
        this._buffer = stringBuffer.toString();
        return true;
    }

    private class KeepPlayingSignal
    implements Runnable {
        int state = 0;
        int[] keys = new int[]{11, 12, 9, 8};

        public KeepPlayingSignal() {
        }

        public void run() {
            while (KeyPanelPlayer.this.isPlaying()) {
                try {
                    KeyPanelPlayer.this.adapter.setIllumination(1, this.keys[this.state], false);
                    int n = (this.state + 1) % this.keys.length;
                    KeyPanelPlayer.this.adapter.setIllumination(1, this.keys[n], true);
                    this.state = (this.state + 1) % this.keys.length;
                    Thread.sleep(650L);
                }
                catch (Throwable throwable) {}
            }
        }
    }
}

