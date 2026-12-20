#include <stddef.h>
#include <genesis.h>
#include <string.h>
#include <stdio.h>
#include "resources.h"

#define W 40
#define BX 10
#define BY 12
#define BW 20
#define BH 8

static char line[W + 1];
static char shown[41];

static u16 joy, prevJoy;
static s16 hx = BW / 2;
static s16 hy = BH - 2;
static u16 hp = 20;
static u16 frame = 0;
static u16 page = 0;
static u16 reveal = 0;
static u16 tick = 0;

static u8 bullets[4][2];
static u8 state = 0;

static const char *dialogues[] = {
    "Oh! A new human has fallen.",
    "I am FLOWEY! FLOWEY the FLOWER!",
    "You look confused. Let me help you!"
};

static void text(u16 x, u16 y, const char *s)
{
    VDP_drawText(s, x, y);
}

static void clear(void)
{
    VDP_clearPlane(BG_A, TRUE);
}

static void drawTitle(void)
{
    clear();
    text(14, 4, "UNDERTALE");
    text(12, 6, "MEGA DRIVE");
    text(16, 9, "*");
    text(7, 13, "A fan-made adventure");
    text(10, 19, "PRESS START");
    text(5, 24, "ARROWS MOVE  A MERCY  B FIGHT");

    if (XGM_isPlaying())
        text(10, 28, "MUSIC: PLAYING");
    else
        text(10, 28, "MUSIC: STOPPED");
}

static void drawRoom(void)
{
    clear();
    text(2, 2, "THE RUINS");
    text(2, 5, "A flower waits on the path.");
    text(15, 9, ".-~~~~-.");
    text(15, 10, "/  o  o  \\");
    text(15, 11, "|   __   |");
    text(15, 12, "\\______/");

    text(2, 21, "Something is watching you...");
}

static void drawIntro(void)
{
    u16 i;
    u16 len;

    clear();
    drawRoom();

    text(2, 16, "------------------------------");
    text(2, 17, "FLOWEY:");

    len = strlen(dialogues[page]);

    for (i = 0; i < reveal && i < len; i++)
        shown[i] = dialogues[page][i];

    shown[reveal] = 0;

    text(2, 19, shown);
    text(2, 25, "A / START: CONTINUE");
}

static void startBattle(void)
{
    state = 2;
    hp = 20;
    hx = BW / 2;
    hy = BH - 2;
    frame = 0;

    bullets[0][0] = 3;
    bullets[0][1] = 2;

    bullets[1][0] = 8;
    bullets[1][1] = 4;

    bullets[2][0] = 14;
    bullets[2][1] = 2;

    bullets[3][0] = 17;
    bullets[3][1] = 5;
}

static void drawBattle(void)
{
    u16 x, y, i;

    clear();

    text(2, 1, "F L O W E Y");
    text(2, 3, "Let's see what you can do!");

    sprintf(line, "HP %02d / 20", hp);
    text(2, 5, line);

    for (y = 0; y < BH; y++)
    {
        for (x = 0; x < BW; x++)
            line[x] = ' ';

        line[BW] = 0;

        if (y == 0 || y == BH - 1)
        {
            for (x = 0; x < BW; x++)
                line[x] = '-';
        }
        else
        {
            line[0] = '|';
            line[BW - 1] = '|';
        }

        for (i = 0; i < 4; i++)
        {
            if (bullets[i][1] == y &&
                bullets[i][0] > 0 &&
                bullets[i][0] < BW - 1)
            {
                line[bullets[i][0]] = '*';
            }
        }

        text(BX, BY + y, line);
    }

    VDP_setTextPalette(PAL1);
    text(BX + hx, BY + hy, "@");
    VDP_setTextPalette(PAL0);

    text(2, 22, "ARROWS: DODGE");
    text(2, 24, "B: FIGHT   A: MERCY");
    text(2, 26, "@ YOU   * ATTACK");
}

static void ending(const char *a, const char *b)
{
    state = 3;
    clear();

    text(5, 10, a);
    text(5, 13, b);
    text(9, 20, "PRESS START");
}

int main(bool hard)
{
    u16 i;

    VDP_setScreenWidth320();
    VDP_setTextPlane(BG_A);

    /* RUINS MUSIC */
    XGM_setLoopNumber(-1);
    XGM_startPlay(&ruins_theme);

    drawTitle();

    while (1)
    {
        joy = JOY_readJoypad(JOY_1);

        if (state == 0)
        {
            if ((joy & BUTTON_START) &&
                !(prevJoy & BUTTON_START))
            {
                state = 1;
                page = 0;
                reveal = 0;
                tick = 0;
                drawIntro();
            }
        }
        else if (state == 1)
        {
            tick++;

            if (tick >= 2)
            {
                tick = 0;

                if (reveal < strlen(dialogues[page]))
                {
                    reveal++;
                    drawIntro();
                }
            }

            if (((joy & BUTTON_A) && !(prevJoy & BUTTON_A)) ||
                ((joy & BUTTON_START) && !(prevJoy & BUTTON_START)))
            {
                if (reveal < strlen(dialogues[page]))
                {
                    reveal = strlen(dialogues[page]);
                    drawIntro();
                }
                else
                {
                    page++;

                    if (page >= 3)
                    {
                        startBattle();
                        drawBattle();
                    }
                    else
                    {
                        reveal = 0;
                        tick = 0;
                        drawIntro();
                    }
                }
            }
        }
        else if (state == 2)
        {
            if ((joy & BUTTON_LEFT) && hx > 1)
                hx--;

            if ((joy & BUTTON_RIGHT) && hx < BW - 2)
                hx++;

            if ((joy & BUTTON_UP) && hy > 1)
                hy--;

            if ((joy & BUTTON_DOWN) && hy < BH - 2)
                hy++;

            if ((joy & BUTTON_A) && !(prevJoy & BUTTON_A))
                ending("You offered mercy.", "Flowey looks confused.");

            if ((joy & BUTTON_B) && !(prevJoy & BUTTON_B))
                ending("You strike at Flowey!", "Petals fly everywhere.");

            frame++;

            if ((frame % 8) == 0 && state == 2)
            {
                for (i = 0; i < 4; i++)
                {
                    bullets[i][0]++;

                    if (bullets[i][0] >= BW - 1)
                        bullets[i][0] = 1;
                }

                for (i = 0; i < 4; i++)
                {
                    if (bullets[i][0] == hx &&
                        bullets[i][1] == hy &&
                        hp > 0)
                        hp--;
                }

                if (hp == 0)
                    ending("Your soul needs a rest.", "Try again, human.");
            }

            if (state == 2)
                drawBattle();
        }
        else if (state == 3)
        {
            if ((joy & BUTTON_START) &&
                !(prevJoy & BUTTON_START))
            {
                state = 0;
                drawTitle();
            }
        }

        prevJoy = joy;
        SYS_doVBlankProcess();
    }

    return 0;
}
