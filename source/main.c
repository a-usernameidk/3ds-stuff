#include <3ds.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* 3DS Stuff - 3D Alignment (prototype)
 * Draws a simple stereoscopic target with adjustable eye disparity.
 * The physical 3D slider still controls the console's actual 3D strength.
 */

/* Only start the services this app needs. libctru's default startup also
 * mounts the SD card, which this CIA has no permission to do. */
void __appInit(void) {
    srvInit();
    aptInit();
    hidInit();
}

void __appExit(void) {
    hidExit();
    aptExit();
    srvExit();
}

#define TOP_W 400
#define TOP_H 240
#define BOT_W 320
#define BOT_H 240

static int disparity = 12;
static bool show_grid = true;
static bool show_cross = true;

static inline void pixel(u8 *fb, int x, int y, u8 r, u8 g, u8 b) {
    if (x < 0 || x >= TOP_W || y < 0 || y >= TOP_H) return;
    /* GSP_BGR8 framebuffer is stored rotated: 240 rows x 400 columns. */
    unsigned int i = ((unsigned int)(TOP_H - 1 - y) + (unsigned int)x * TOP_H) * 3;
    fb[i + 0] = b;
    fb[i + 1] = g;
    fb[i + 2] = r;
}

static void clear_fb(u8 *fb, u8 r, u8 g, u8 b) {
    for (int y = 0; y < TOP_H; y++)
        for (int x = 0; x < TOP_W; x++)
            pixel(fb, x, y, r, g, b);
}

static void rect(u8 *fb, int x, int y, int w, int h, u8 r, u8 g, u8 b) {
    for (int yy = y; yy < y + h; yy++)
        for (int xx = x; xx < x + w; xx++)
            pixel(fb, xx, yy, r, g, b);
}

static void line(u8 *fb, int x1, int y1, int x2, int y2, u8 r, u8 g, u8 b) {
    int dx = abs(x2-x1), sx = x1 < x2 ? 1 : -1;
    int dy = -abs(y2-y1), sy = y1 < y2 ? 1 : -1;
    int err = dx + dy;
    for (;;) {
        pixel(fb, x1, y1, r, g, b);
        if (x1 == x2 && y1 == y2) break;
        int e2 = 2 * err;
        if (e2 >= dy) { err += dy; x1 += sx; }
        if (e2 <= dx) { err += dx; y1 += sy; }
    }
}

static void draw_eye(u8 *fb, int center_x, bool right_eye) {
    clear_fb(fb, 8, 12, 20);
    if (show_grid) {
        for (int x = 20; x < TOP_W; x += 20)
            line(fb, x, 0, x, TOP_H-1, 25, 35, 48);
        for (int y = 20; y < TOP_H; y += 20)
            line(fb, 0, y, TOP_W-1, y, 25, 35, 48);
    }
    /* Fixed outer frame gives the eyes a common reference. */
    line(fb, 18, 18, 381, 18, 100, 120, 140);
    line(fb, 381, 18, 381, 221, 100, 120, 140);
    line(fb, 381, 221, 18, 221, 100, 120, 140);
    line(fb, 18, 221, 18, 18, 100, 120, 140);

    /* The two eye targets are offset in opposite directions.
     * Left image shifted left, right image shifted right = the target
     * appears BEHIND the screen plane (uncrossed disparity). */
    int cy = 120;
    rect(fb, center_x-3, cy-3, 7, 7, 255, 255, 255);
    line(fb, center_x-24, cy, center_x+24, cy, 40, 210, 255);
    line(fb, center_x, cy-24, center_x, cy+24, 40, 210, 255);
    rect(fb, center_x-1, cy-1, 3, 3, 255, 255, 255);

    /* Small eye marker: cyan for left, orange for right. */
    if (right_eye) rect(fb, 188, 205, 24, 5, 255, 145, 55);
    else           rect(fb, 188, 205, 24, 5, 55, 220, 255);

    if (show_cross) {
        line(fb, 196, 36, 204, 36, 255, 255, 255);
        line(fb, 200, 32, 200, 40, 255, 255, 255);
    }
}

static void draw_bottom(void) {
    consoleClear();
    printf("3DS STUFF  |  3D ALIGNMENT\n");
    printf("------------------------------\n\n");
    printf("Adjust the physical 3D slider, then\n");
    printf("look for one crisp, stable target.\n\n");
    printf("D-Pad LEFT/RIGHT : depth offset\n");
    printf("A                : toggle grid\n");
    printf("B                : toggle center mark\n");
    printf("X                : reset offset\n");
    printf("START            : exit\n\n");
    printf("Offset: %d px\n", disparity);
    printf("3D slider: %s\n", osGet3DSliderState() > 0.02f ? "ON" : "OFF");
    printf("\nTip: start with a small offset.\n");
    printf("If the image feels uncomfortable,\n");
    printf("turn the 3D slider down or off.\n");
}

int main(void) {
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    gfxSet3D(true);

    while (aptMainLoop()) {
        hidScanInput();
        u32 down = hidKeysDown();
        if (down & KEY_START) break;
        if ((down & KEY_DLEFT) && disparity > 0) disparity--;
        if ((down & KEY_DRIGHT) && disparity < 40) disparity++;
        if (down & KEY_A) show_grid = !show_grid;
        if (down & KEY_B) show_cross = !show_cross;
        if (down & KEY_X) disparity = 12;

        int left_x = 200 - disparity / 2;
        int right_x = 200 + disparity / 2;
        u8 *left = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, NULL, NULL);
        u8 *right = gfxGetFramebuffer(GFX_TOP, GFX_RIGHT, NULL, NULL);
        draw_eye(left, left_x, false);
        draw_eye(right, right_x, true);
        draw_bottom();

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxSet3D(false);
    gfxExit();
    return 0;
}
