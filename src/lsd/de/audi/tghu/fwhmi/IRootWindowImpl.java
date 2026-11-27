// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.fwhmi;

import de.audi.atip.hmi.event.JoystickEvent;
import de.audi.atip.hmi.event.WheelButtonEvent;
import de.audi.atip.hmi.event.KeyEvent;
import de.audi.atip.hmi.event.SDSEvent;
import de.audi.atip.hmi.event.StateMachineEvent;
import de.audi.atip.base.Framework;
import de.audi.atip.hmi.view.PopinScreen;
import de.audi.atip.hmi.event.ModelUpdateEvent;
import de.audi.atip.hmi.event.ATIPEvent;
import de.audi.atip.hmi.event.KeyListener;
import de.audi.atip.hmi.view.Screen;
import de.audi.atip.statemachine.SMInterpreter;
import java.util.Vector;
import de.audi.atip.hmi.IRootWindow;

public abstract class IRootWindowImpl implements IRootWindow
{
    protected static final boolean DEBUG = false;
    protected static final boolean ENABLE_MULTI_OS_SUPPORT = true;
    protected int terminalID;
    protected int width;
    protected int height;
    protected int x;
    protected int y;
    private static Vector hardkeyListeners;
    private static KeyEventDistributor keyEventDistributor;
    protected static SMInterpreter smInterpreter;
    protected static FwHMI hmiService;
    private static IRootWindow instanceMain;
    private static IRootWindow instanceCombi;
    protected Screen currentScreen;
    
    IRootWindowImpl(final int terminalID) {
        this.width = 640;
        this.height = 480;
        if (System.getProperty("os.name").indexOf("QNX") >= 0) {
            this.x = 0;
            this.y = 15;
            this.width = 800;
            this.height = 450;
        }
        else {
            this.x = 50;
            this.y = 50;
            this.width = 800;
            this.height = 450;
        }
        this.terminalID = terminalID;
        if (IRootWindowImpl.hardkeyListeners == null) {
            IRootWindowImpl.hardkeyListeners = new Vector();
            IRootWindowImpl.keyEventDistributor = new KeyEventDistributor(IRootWindowImpl.hardkeyListeners, this);
        }
    }
    
    protected abstract void paintGUI();
    
    public static IRootWindow getInstance() {
        return getInstance(0);
    }
    
    public static IRootWindow getInstance(final int n) {
        IRootWindow rootWindow = null;
        switch (n) {
            case 0: {
                if (IRootWindowImpl.instanceMain == null) {
                    if (System.getProperty("os.name").indexOf("QNX") >= 0) {
                        IRootWindowImpl.instanceMain = new IRootWindowImplQNX();
                    }
                    else {
                        IRootWindowImpl.instanceMain = new IRootWindowImplWin(0);
                    }
                }
                rootWindow = IRootWindowImpl.instanceMain;
                break;
            }
            case 1: {
                if (IRootWindowImpl.instanceCombi == null) {
                    if (System.getProperty("os.name").indexOf("QNX") >= 0) {
                        if (System.getProperty("showcombi") != null) {
                            IRootWindowImpl.instanceCombi = new IRootWindowImpl(1) {
                                protected void paintGUI() {
                                    if (super.currentScreen != null) {
                                        super.currentScreen.paint();
                                    }
                                }
                                
                                public void repaint() {
                                    this.paintGUI();
                                }
                            };
                        }
                    }
                    else if (System.getProperty("showcombi") != null) {
                        IRootWindowImpl.instanceCombi = new IRootWindowImplWin(1);
                    }
                }
                rootWindow = IRootWindowImpl.instanceCombi;
                break;
            }
            case 2: {
                FwHMI.logHMIServiceHMI.log(10000, 2032445);
                break;
            }
            case 3: {
                FwHMI.logHMIServiceHMI.log(10000, 2032446);
                break;
            }
            default: {
                FwHMI.logHMIServiceHMI.log(10000, 2032447);
                break;
            }
        }
        return rootWindow;
    }
    
    public void clear() {
    }
    
    public void dispose() {
    }
    
    public void addHardkeyListener(final KeyListener keyListener) {
        IRootWindowImpl.hardkeyListeners.addElement(keyListener);
    }
    
    public void add(final Screen currentScreen) {
        this.currentScreen = currentScreen;
    }
    
    public void remove(final Screen screen) {
        this.currentScreen = null;
    }
    
    public Screen getCurrentScreen() {
        return this.currentScreen;
    }
    
    protected void processEventImpl(final ATIPEvent atipEvent) {
        if (atipEvent instanceof ModelUpdateEvent) {
            if (this.currentScreen != null) {
                FwHMI.logATIPEvent.log(10000000, 2032448);
                this.currentScreen.processModelUpdateEvent((ModelUpdateEvent)atipEvent);
            }
            if (IRootWindowImpl.instanceCombi != null && IRootWindowImpl.instanceCombi.getCurrentScreen() != null) {
                IRootWindowImpl.instanceCombi.getCurrentScreen().processModelUpdateEvent((ModelUpdateEvent)atipEvent);
            }
            final int size = IRootWindowImpl.hmiService.popins.size();
            if (size > 0) {
                for (int i = 0; i < size; ++i) {
                    ((PopinScreen)IRootWindowImpl.hmiService.popins.get(i)).processModelUpdateEvent((ModelUpdateEvent)atipEvent);
                }
            }
            if (IRootWindowImpl.smInterpreter == null) {
                IRootWindowImpl.smInterpreter = Framework.getSMInterpreter();
            }
            FwHMI.logATIPEvent.log(10000000, 2032449);
            IRootWindowImpl.smInterpreter.processUpdate((ModelUpdateEvent)atipEvent);
        }
        else if (atipEvent instanceof StateMachineEvent) {
            if (IRootWindowImpl.smInterpreter == null) {
                IRootWindowImpl.smInterpreter = Framework.getSMInterpreter();
            }
            try {
                FwHMI.logATIPEvent.log(10000000, 2032450);
                IRootWindowImpl.smInterpreter.processEvent((StateMachineEvent)atipEvent);
            }
            catch (final Throwable t) {
                t.printStackTrace();
            }
        }
        else if (atipEvent instanceof SDSEvent && this.currentScreen != null) {
            FwHMI.logATIPEvent.log(10000000, 2032451);
            this.currentScreen.processSDSEvent((SDSEvent)atipEvent);
        }
    }
    
    public void processEvent(final ATIPEvent atipEvent) {
        FwHMI.logATIPEvent.log(10000000, 2032452, atipEvent);
        if (atipEvent instanceof KeyEvent) {
            IRootWindowImpl.hmiService.logTimestamp("IRootWindowImpl.processEvent: got KeyEvent");
            switch (((KeyEvent)atipEvent).getID()) {
                case 10401: {
                    IRootWindowImpl.keyEventDistributor.keyPressed((KeyEvent)atipEvent);
                    break;
                }
                case 10402: {
                    IRootWindowImpl.keyEventDistributor.keyReleased((KeyEvent)atipEvent);
                    break;
                }
                case 10403: {
                    IRootWindowImpl.keyEventDistributor.keyTurned((WheelButtonEvent)atipEvent);
                    break;
                }
                case 10404: {
                    IRootWindowImpl.keyEventDistributor.keyMoved((JoystickEvent)atipEvent);
                    break;
                }
                default: {
                    break;
                }
            }
        }
        else {
            this.processEventImpl(atipEvent);
        }
    }
    
    public void keyPressed(final KeyEvent keyEvent) {
    }
    
    public void keyReleased(final KeyEvent keyEvent) {
    }
    
    public void keyTurned(final WheelButtonEvent wheelButtonEvent) {
    }
    
    public void keyMoved(final JoystickEvent joystickEvent) {
    }
    
    public static KeyEventDistributor getKeyEventDistributor() {
        return IRootWindowImpl.keyEventDistributor;
    }
}
