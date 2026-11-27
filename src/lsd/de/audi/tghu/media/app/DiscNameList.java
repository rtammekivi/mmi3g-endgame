/*
 * Decompiled with CFR 0.152.
 */
package de.audi.tghu.media.app;

import de.audi.atip.hmi.model.ButtonListener;
import de.audi.atip.hmi.model.ListCell;
import de.audi.atip.hmi.model.ListListener;
import de.audi.atip.hmi.model.SpellerListener;
import de.audi.atip.hmi.model.TextListCell;
import de.audi.tghu.media.app.Logger;
import de.audi.tghu.media.app.MediaModelBank;
import de.audi.tghu.media.app.MediaPlayer;

class DiscNameList {
    private static final int COLUMNS = 2;
    private static final int COL_DISC_NAME = 0;
    private static final int COL_DISC_ID = 1;
    private MediaPlayer mediaPlayer;
    private MediaModelBank modelBank;
    private Logger logger;
    private ModelListener modelListener = new ModelListener();

    public DiscNameList(MediaPlayer mediaPlayer) {
        this.mediaPlayer = mediaPlayer;
        this.logger = mediaPlayer.getLogger();
        this.modelBank = mediaPlayer.getModelBank();
        this.initModels();
    }

    private void initModels() {
        this.modelBank.cddaDiscNameList.setMaxColumns(2);
        this.modelBank.cddaDiscNameList.setMaxRows(100);
        this.modelBank.cddaDiscNameList.setListListener(this.modelListener);
        this.modelBank.cddaDiscNameSpeller.setSpellerListener(this.modelListener);
        this.modelBank.cddaDiscNameTextfield.setButtonListener(this.modelListener);
        this.modelBank.cddaDeleteDiscNamesButton.setButtonListener(this.modelListener);
    }

    public String getDiscName(String string) {
        int n = this.getDiscListIdx(string);
        if (n == -1) {
            return null;
        }
        return ((TextListCell)this.modelBank.cddaDiscNameList.getCell(n, 0)).getText();
    }

    private int getDiscListIdx(String string) {
        int n = this.modelBank.cddaDiscNameList.getLength();
        TextListCell textListCell;
        for (int i = 0; i < n; ++i) {
            textListCell = (TextListCell)this.modelBank.cddaDiscNameList.getCell(i, 1);
            if (string.equals(textListCell.getText())) {
                return i;
            }
        }
        return -1;
    }

    private class ModelListener
    implements ListListener,
    SpellerListener,
    ButtonListener {
        private ModelListener() {
        }

        public void textChanged(int n, String string) {
        }

        public void itemFocused(int n, int n2, int n3) {
        }

        public void itemSelected(int n, int n2, int n3) {
            ((DiscNameList)DiscNameList.this).logger.hmi.log(10000000, 131140, (long)n);
            switch (n) {
                case 20021: {
                    ((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameList.removeRow(n2);
                    break;
                }
                default: {
                    ((DiscNameList)DiscNameList.this).logger.hmi.log(100000, 131141, (long)n);
                    return;
                }
            }
        }

        public void itemReleased(int n, int n2, int n3) {
        }

        public void keyTyped(int n) {
            ((DiscNameList)DiscNameList.this).logger.hmi.log(10000000, 131142, (long)n);
            switch (n) {
                case 20019: {
                    ((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameTextfield.fireEvent(0);
                    break;
                }
                case 20020: {
                    String string = ((DiscNameList)DiscNameList.this).mediaPlayer.sourceCtrl.mediaCtrl.getMediaID();
                    int n2 = DiscNameList.this.getDiscListIdx(string);
                    if (n2 == -1) {
                        ListCell[] listCellArray = new ListCell[2];
                        listCellArray[0] = new TextListCell(((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameSpeller.getText());
                        listCellArray[1] = new TextListCell(string);
                        ((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameList.addRow(listCellArray);
                    } else {
                        TextListCell textListCell = (TextListCell)((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameList.getCell(n2, 0);
                        textListCell.setText(((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameSpeller.getText());
                    }
                    if (!((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameSpeller.fireEvent(0)) {
                        ((DiscNameList)DiscNameList.this).logger.hmi.log(10000, 131143, 20018L);
                    }
                    break;
                }
                case 20018: {
                    ((DiscNameList)DiscNameList.this).modelBank.cddaDiscNameList.clear();
                    if (!((DiscNameList)DiscNameList.this).modelBank.cddaDeleteDiscNamesButton.fireEvent(0)) {
                        ((DiscNameList)DiscNameList.this).logger.hmi.log(10000, 131143, 20018L);
                    }
                    break;
                }
                default: {
                    ((DiscNameList)DiscNameList.this).logger.hmi.log(100000, 131141, (long)n);
                    return;
                }
            }
        }

        public void keyPressed(int n) {
        }

        public void keyReleased(int n) {
        }

        public void commandPressed(int n, int n2) {
        }
    }
}

