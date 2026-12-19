#include <stddef.h>
#include <genesis.h>
#include <string.h>
#include <stdio.h>

#define W 40
#define H 28
#define BX 10
#define BY 12
#define BW 20
#define BH 8

static char line[W + 1];
static u16 joy, prevJoy;
static s16 hx = BW / 2, hy = BH - 2;
static u16 turn = 0;
static u16 mercy = 0;
static u16 hp = 20;
static u16 frame = 0;
static u8 bullets[4][2];
static u8 state = 0;

static void text(u16 x, u16 y, const char *s) { VDP_drawText(s, x, y); }
static void clear(void) { VDP_clearPlane(BG_A, TRUE); }

static void drawTitle(void) {
    clear();
    text(13, 5, "UNDERTALE");
    text(9, 8, "MEGA DRIVE FAN DEMO");
    text(7, 14, "A small monster waits beneath the ruins.");
    text(9, 19, "PRESS START TO BEGIN");
    text(5, 24, "ARROWS MOVE  A MERCY  B FIGHT");
}

static void drawRoom(void) {
    clear();
    text(2, 2, "THE RUINS");
    text(2, 5, "A flower watches you from the path.");
    text(2, 7, "It smiles. Something feels wrong.");
    text(2, 12, "        .-~~~~-. ");
    text(2, 13, "       /  o  o  \\");
    text(2, 14, "       |   __   |");
    text(2, 15, "        \\____/");
    text(2, 19, "A strange presence blocks the way.");
    text(2, 23, "PRESS START TO APPROACH");
}

static void drawBattle(void) {
    u16 x, y;
    clear();
    text(2, 1, "F L O W E Y");
    text(2, 3, mercy ? "FLOWEY: ...you really won't fight?" : "FLOWEY: Let's see what you can do!");
    sprintf(line, "HP %02d / 20", hp); text(2, 5, line);
    for (y = 0; y < BH; y++) {
        for (x = 0; x < BW; x++) line[x] = ' ';
        line[BW] = 0;
        if (y == 0 || y == BH-1) { for (x=0; x<BW; x++) line[x]='-'; }
        else { line[0]='|'; line[BW-1]='|'; }
        for (x=0; x<4; x++) if (bullets[x][1] == y && bullets[x][0] > 0 && bullets[x][0] < BW-1) line[bullets[x][0]]='*';
        if (hy == y && hx > 0 && hx < BW-1) line[hx] = '@';
        text(BX, BY+y, line);
    }
    text(4, 22, "ARROWS: DODGE   B: FIGHT   A: MERCY");
    text(7, 25, "@ = YOU     * = ATTACK");
}

static void startBattle(void) {
    state = 2; hp = 20; hx = BW/2; hy = BH-2; turn = 0; mercy = 0; frame = 0;
    bullets[0][0]=3; bullets[0][1]=2;
    bullets[1][0]=8; bullets[1][1]=4;
    bullets[2][0]=14; bullets[2][1]=2;
    bullets[3][0]=17; bullets[3][1]=5;
    drawBattle();
}

int main(bool hard) {
    VDP_setScreenWidth320();
    VDP_setTextPlane(BG_A);
    drawTitle();
    while (1) {
        joy = JOY_readJoypad(JOY_1);
        if (state == 0 && (joy & BUTTON_START)) { state=1; drawRoom(); }
        else if (state == 1 && (joy & BUTTON_START)) startBattle();
        else if (state == 2) {
            if ((joy & BUTTON_LEFT) && hx > 1) hx--;
            if ((joy & BUTTON_RIGHT) && hx < BW-2) hx++;
            if ((joy & BUTTON_UP) && hy > 1) hy--;
            if ((joy & BUTTON_DOWN) && hy < BH-2) hy++;
            if ((joy & BUTTON_A) && !(prevJoy & BUTTON_A)) { mercy=1; state=3; clear(); text(5,10,"You offered FLOWEY mercy."); text(5,13,"He doesn't understand kindness."); text(5,18,"PRESS START"); }
            if ((joy & BUTTON_B) && !(prevJoy & BUTTON_B)) { state=3; clear(); text(5,10,"You strike at the flower!"); text(5,13,"It vanishes in a burst of petals."); text(5,18,"PRESS START"); }
            frame++;
            if ((frame % 8)==0) {
                u16 i;
                for(i=0;i<4;i++) { bullets[i][0]++; if(bullets[i][0]>=BW-1) bullets[i][0]=1; }
                for(i=0;i<4;i++) if(bullets[i][0]==hx && bullets[i][1]==hy && hp>0) hp--;
                if(hp==0) { state=3; clear(); text(8,10,"Your soul needs a rest."); text(8,14,"PRESS START TO TRY AGAIN"); }
            }
            drawBattle();
        } else if (state == 3 && (joy & BUTTON_START) && !(prevJoy & BUTTON_START)) { state=0; drawTitle(); }
        prevJoy = joy;
        SYS_doVBlankProcess();
    }
    return 0;
}
