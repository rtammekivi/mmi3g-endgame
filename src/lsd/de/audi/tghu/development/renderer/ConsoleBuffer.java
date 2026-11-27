// 
// Decompiled by Procyon v0.6.0
// 

package de.audi.tghu.development.renderer;

import java.util.Observable;

public class ConsoleBuffer extends Observable
{
    String[] lines;
    int bufferSize;
    int position;
    
    public ConsoleBuffer(final int bufferSize) {
        this.lines = null;
        this.bufferSize = 0;
        this.position = 0;
        this.position = 0;
        this.lines = new String[bufferSize];
        this.bufferSize = bufferSize;
    }
    
    public void addLine(final String s) {
        if (this.position == this.bufferSize - 1) {
            this.moveBuffer();
        }
        this.lines[this.position] = s;
        if (this.position < this.bufferSize - 1) {
            ++this.position;
        }
        this.setChanged();
    }
    
    public String removeLine() {
        String s = null;
        if (this.position > 0) {
            s = this.lines[0];
            this.moveBuffer();
            --this.position;
        }
        return s;
    }
    
    private void moveBuffer() {
        for (int i = 0; i < this.bufferSize - 1; ++i) {
            this.lines[i] = this.lines[i + 1];
        }
    }
}
