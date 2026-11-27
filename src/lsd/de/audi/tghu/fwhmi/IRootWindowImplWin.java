/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.HMITerminal;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.ATIPEventListener;
import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.view.IGUIManager;
import de.audi.tghu.fwhmi.EventQueue;
import de.audi.tghu.fwhmi.FwHMI;
import de.audi.tghu.fwhmi.HMITerminalRegistry;
import de.audi.tghu.fwhmi.IRootWindowImpl;
import java.awt.Canvas;
import java.awt.Color;
import java.awt.Component;
import java.awt.Font;
import java.awt.Frame;
import java.awt.Graphics;
import java.awt.Image;
import java.awt.Label;
import java.awt.event.KeyListener;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;
import java.awt.image.MemoryImageSource;
import java.util.ArrayList;

public class IRootWindowImplWin
extends IRootWindowImpl {
    private static final boolean USE_AWT_GUI = false;
    private static final boolean TEST_SCREEN = false;
    protected Component awtComponent;
    protected int[] screenBuffer = new int[384000];
    protected Image image;
    protected Image offscreenImage;
    protected Graphics og;
    protected ArrayList imageList = new ArrayList();
    protected Object bindTarget;
    protected MemoryImageSource memoryImageSource;
    protected long paintTimeEnd;
    protected long paintTimeBegin;
    private Thread nativeWindowUpdaterThread;
    private static final int[][] tableWin = new int[][]{{65, 16}, {112, 1}, {113, 2}, {114, 3}, {115, 4}, {103, 9}, {55, 9}, {97, 10}, {49, 10}, {37, 13}, {101, 17}, {53, 17}, {32, 15}, {105, 11}, {57, 11}, {99, 12}, {51, 12}, {39, 14}, {116, 5}, {117, 6}, {118, 7}, {119, 8}, {121, 18}, {120, 19}, {76, 20}, {122, 23}, {123, 28}, {87, 21}, {82, 24}, {71, 25}, {83, 26}, {67, 36}};

    IRootWindowImplWin(int n) {
        super(n);
        String string;
        switch (n) {
            case 0: {
                super.x = 50;
                super.y = 50;
                super.width = 808;
                super.height = 120;
                string = "MMI3G input window";
                break;
            }
            case 1: {
                return;
            }
            default: {
                string = "???";
            }
        }
        Frame frame = new Frame(string);
        frame.setBounds(super.x, super.y, super.width, super.height);
        frame.setLayout(null);
        frame.setBackground(Color.white);
        Label label = new Label("Klick here - this window must have input focus!");
        label.setBounds(40, 50, super.width - 80, super.height - 100);
        label.addKeyListener(new EventEmulator());
        if (USE_AWT_GUI) {
            this.awtComponent = new Canvas(){

                public void paint(Graphics graphics) {
                    graphics.drawImage(IRootWindowImplWin.this.image, 0, 0, this);
                }
            };
        } else {
            this.awtComponent = label;
        }
        frame.add(label);
        if (n == 0) {
            this.nativeWindowUpdaterThread = new Thread(new NativeWindowUpdater(this));
            this.nativeWindowUpdaterThread.start();
        }
        if (n == 0) {
            frame.addWindowListener(new WindowAdapter(){

                public void windowClosing(WindowEvent windowEvent) {
                    System.exit(0);
                }

                public void windowActivated(WindowEvent windowEvent) {
                    IRootWindowImplWin.this.awtComponent.requestFocus();
                }

                public void windowOpened(WindowEvent windowEvent) {
                    NativeWindowUpdater.startUpdating();
                    IRootWindowImplWin.this.awtComponent.requestFocus();
                }

                public void windowDeiconified(WindowEvent windowEvent) {
                    IRootWindowImplWin.this.awtComponent.requestFocus();
                }
            });
        }
        frame.setVisible(true);
        label.setFont(new Font(label.getFont().getName(), label.getFont().getSize(), 24));
    }

    protected final void paintGUI() {
        this.paintTimeBegin = System.currentTimeMillis();
        IGUIManager iGUIManager = HMITerminalRegistry.getTerminal(super.terminalID).getGUIManager();
        if (super.currentScreen != null) {
            try {
                iGUIManager.makeContextCurrent();
                super.currentScreen.paint();
            }
            catch (IllegalStateException illegalStateException) {
                ((Throwable)illegalStateException).printStackTrace();
                FwHMI.logHMIServiceHMI.log(10000, 2032326, (Throwable)illegalStateException);
            }
            iGUIManager.draw();
            if (iGUIManager != null) {
                iGUIManager.swapBuffers();
            }
        }
        this.paintTimeEnd = System.currentTimeMillis();
    }

    public void repaint() {
        this.paintGUI();
        if (this.awtComponent != null) {
            this.awtComponent.repaint();
        }
    }

    private void updateNativeWindow() {
        HMITerminal hMITerminal = HMITerminalRegistry.getTerminal(super.terminalID);
        if (hMITerminal == null) {
            return;
        }
        if (super.currentScreen != null) {
            IGUIManager iGUIManager = hMITerminal.getGUIManager();
            iGUIManager.makeContextCurrent();
            super.currentScreen.paint();
            iGUIManager.draw();
            iGUIManager.swapBuffers();
        }
    }

    public void processEvent(ATIPEvent aTIPEvent) {
        if (aTIPEvent.getID() == 10801) {
            this.updateNativeWindow();
        } else {
            super.processEvent(aTIPEvent);
        }
    }

    public void dispose() {
    }

    static class EventEmulator
    implements KeyListener {
        public EventEmulator() {
        }

        private static final boolean TEST_VERSION = false;

        static {
        }

        int translateWinKeyCodeToInternal(int n) {
            for (int i = 0; i < tableWin.length; ++i) {
                if (tableWin[i][0] == n) {
                    return tableWin[i][1];
                }
            }
            return 0;
        }

        public void keyTyped(java.awt.event.KeyEvent keyEvent) {
            FwHMI.logHMIServiceHMI.log(10000000, 2032327, (Object)keyEvent);
            WheelButtonEvent wheelButtonEvent = null;
            switch (keyEvent.getKeyChar()) {
                case '4': {
                    wheelButtonEvent = new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, 17, 1, 1);
                    break;
                }
                case '6': {
                    wheelButtonEvent = new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, 17, 0, 1);
                    break;
                }
                case '-': {
                    wheelButtonEvent = new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, 16, 1, 1);
                    break;
                }
                case '+': {
                    wheelButtonEvent = new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, 16, 0, 1);
                    break;
                }
                case '8': {
                    wheelButtonEvent = new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, 20, 0, 1);
                    break;
                }
                case '2': {
                    wheelButtonEvent = new WheelButtonEvent(IRootWindowImpl.getInstance(), 10403, 0L, 20, 1, 1);
                    break;
                }
                default:
            }
            FwHMI.logHMIServiceHMI.log(10000000, 2032328, wheelButtonEvent);
            if (wheelButtonEvent != null) {
                EventQueue.getEventSink().postEvent(wheelButtonEvent);
            }
        }

        public void keyPressed(java.awt.event.KeyEvent keyEvent) {
            if (keyEvent.getKeyCode() == 81) {
                System.exit(0);
            }
            if ((keyEvent.getModifiers() & 2) != 0) {
                this.emulateJoystickReleased(keyEvent);
                return;
            }
            if (keyEvent.getKeyChar() != '4' && keyEvent.getKeyChar() != '6' && keyEvent.getKeyChar() != '2' && keyEvent.getKeyChar() != '8' && keyEvent.getKeyChar() != '-' && keyEvent.getKeyChar() != '+') {
                int n = this.translateWinKeyCodeToInternal(keyEvent.getKeyCode());
                EventQueue.getEventSink().postEvent(new KeyEvent(IRootWindowImpl.getInstance(), 10401, System.currentTimeMillis(), n));
            }
        }

        private void emulateJoystickReleased(java.awt.event.KeyEvent keyEvent) {
            int n = -1;
            switch (keyEvent.getKeyCode()) {
                case 103: {
                    n = 1;
                    break;
                }
                case 104: {
                    n = 2;
                    break;
                }
                case 105: {
                    n = 3;
                    break;
                }
                case 102: {
                    n = 4;
                    break;
                }
                case 99: {
                    n = 5;
                    break;
                }
                case 98: {
                    n = 6;
                    break;
                }
                case 97: {
                    n = 7;
                    break;
                }
                case 100: {
                    n = 8;
                    break;
                }
                case 101: {
                    n = 0;
                }
            }
            if (n != -1) {
                EventQueue.getEventSink().postEvent(new JoystickEvent(IRootWindowImpl.getInstance(), 10404, System.currentTimeMillis(), 22, n));
            }
        }

        public void keyReleased(java.awt.event.KeyEvent keyEvent) {
            if (keyEvent.getKeyChar() != '4' && keyEvent.getKeyChar() != '6' && keyEvent.getKeyChar() != '2' && keyEvent.getKeyChar() != '8' && keyEvent.getKeyChar() != '-' && keyEvent.getKeyChar() != '+') {
                int n = this.translateWinKeyCodeToInternal(keyEvent.getKeyCode());
                EventQueue.getEventSink().postEvent(new KeyEvent(IRootWindowImpl.getInstance(), 10402, System.currentTimeMillis(), n));
            }
        }
    }

    private static class RepaintEvent
    extends ATIPEvent {
        static final int EVENT_ID = 10801;

        RepaintEvent(ATIPEventListener aTIPEventListener) {
            super(aTIPEventListener, 10801);
        }
    }

    private static class NativeWindowUpdater
    implements Runnable {
        boolean working = true;
        private static final int timeIntervall = 400;
        private static boolean doUpdate = false;
        private ATIPEventListener receiver;
        private EventQueue queue;

        public NativeWindowUpdater(ATIPEventListener aTIPEventListener) {
            this.receiver = aTIPEventListener;
        }

        public static void startUpdating() {
            doUpdate = true;
        }

        public static void stopUpdating() {
            doUpdate = false;
        }

        public void run() {
            while (this.working) {
                try {
                    Thread.sleep(400L);
                }
                catch (InterruptedException interruptedException) {
                    System.out.println("InterruptedException: This should never happen!");
                    ((Throwable)interruptedException).printStackTrace();
                }
                if (doUpdate) {
                    if (this.queue == null && IRootWindowImpl.hmiService != null) {
                        this.queue = IRootWindowImpl.hmiService.eventQueue;
                    }
                    if (this.queue != null) {
                        this.queue.postEvent(new RepaintEvent(this.receiver));
                    }
                }
            }
        }
    }
}

