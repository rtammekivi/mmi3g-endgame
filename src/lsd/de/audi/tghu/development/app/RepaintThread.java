// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.app;

import de.audi.tghu.development.renderer.ScreenRenderer;

public class RepaintThread extends Thread
{
    private static RepaintThread instance;
    
    private RepaintThread() {
    }
    
    public static synchronized RepaintThread getInstance() {
        if (RepaintThread.instance == null) {
            RepaintThread.instance = new RepaintThread();
        }
        return RepaintThread.instance;
    }
    
    public void run() {
        final ScreenRenderer instance = ScreenRenderer.getInstance();
        synchronized (instance) {
            try {
                instance.wait(2000L);
                do {
                    DevelopmentApp.sendRepaintEvent(-1);
                    try {
                        instance.wait(1000L);
                    }
                    catch (final InterruptedException ex) {
                        ex.printStackTrace();
                    }
                } while (RepaintThread.instance != null);
            }
            catch (final InterruptedException ex2) {
                ex2.printStackTrace();
            }
        }
    }
    
    public synchronized void killRepaintThread() {
        RepaintThread.instance = null;
    }
    
    static {
        RepaintThread.instance = null;
    }
}
