// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.media.app.tvbroadcast;

import de.audi.atip.hmi.model.ButtonListener;

public class HardKeyListener implements ButtonListener
{
    private final TVContent tv;
    private ServiceList activeList;
    
    HardKeyListener(final TVContent tv) {
        this.tv = tv;
        this.activeList = this.tv.dynamicList;
    }
    
    public void setFocusToMemoryList(final boolean b) {
        if (b) {
            this.activeList = this.tv.memoryList;
        }
        else {
            this.activeList = this.tv.dynamicList;
        }
    }
    
    public void keyTyped(final int n) {
        if (!this.tv.mediaPlayer.getAudioManager().isAudioEstablished(7)) {
            this.tv.logger.hmi.log(10000000, 132112, n);
            return;
        }
        this.tv.logger.hmi.log(10000000, 132113, n);
        if (n == 20107) {
            this.tuneNextStation();
        }
        else if (n == 20108) {
            this.tunePreviousStation();
        }
    }
    
    void tuneNextStation() {
        this.tv.logger.hmi.log(10000000, 132114);
        this.tv.dsi.selectService(this.activeList.getNextService());
    }
    
    void tunePreviousStation() {
        this.tv.logger.hmi.log(10000000, 132115);
        this.tv.dsi.selectService(this.activeList.getPreviousService());
    }
    
    public void keyPressed(final int n) {
    }
    
    public void keyReleased(final int n) {
    }
}
