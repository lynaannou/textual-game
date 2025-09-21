
#include <graphics.h>
#include <conio.h>
#include <stdio.h>
#include <math.h>

void drawScene() {
      
    // drawig tower
    line(45, 350, 600, 350);
    line(360, 350, 460, 350);
    line(360, 350, 360, 100);
    line(460, 350, 460, 100);
    // shadow of tower
    for (int i = 110; i <= 350; i++)
    { if (i%10==0)
        line(450, i-10, 460, i);
    }
    // top of tower
    line(360, 100, 460, 100);
    // arc of door
    arc(410, 295, 0, 180, 20);
    // door of tower
    line(390, 295, 390, 350);
    line(430, 295, 430, 350);
    // stairs of tower
    line(400, 340, 400, 350);
    line(400, 340, 430, 340);
    line(405, 340, 405, 330);
    line(405, 330, 430, 330);
    line(410, 330, 410, 320);
    line(410, 320, 430, 320);
    line(415, 320, 415, 310);
    line(415, 310, 430, 310);
    line(420, 310, 420, 300);
    line(420, 300, 430, 300);
    // open door
    arc(390, 385, 180, 0, 20);
    line(390, 350, 370, 385);
    line(430, 350, 410, 385);
    // chains
    line(390, 295, 370, 380);
    line(430, 295, 410, 380);
    // wooden deco on door 
    for (int x1 = 407; x1 <= 414; ++x1) {     
        int y1 = 385;                         
        int x2 = x1 - 20;                     
        int y2 = 350;                         
        line(x1, y1, x2, y2);
    }
        for (int x1 = 370; x1 <= 377; ++x1) {
            int y1 = 385;                         
            int x2 = x1 + 53;                     
            int y2 = 350;                         
            line(x1, y1, x2, y2);
        }
    int i = 20; 
    while (i > 0) {
        arc(390, 385, 180, 0, i);
        i--;
    }

    // window number 1
    arc(383, 240, 0, 180, 12);
    line(371, 240, 371, 260);
    line(395, 240, 395, 260);
    line(371, 260, 395, 260);
    // stairs peeking out of window 1
    line(371, 255, 390, 255);
    line(390, 255, 390, 260);
    line(371, 250, 385, 250);
    line(385, 250, 385, 255);
    line(371, 245, 380, 245);
    line(380, 245, 380, 250);

    // window number 2
    arc(430, 210, 0, 180, 12);
    line(418, 210, 418, 230);
    line(442, 210, 442, 230);
    line(418, 230, 442, 230);
    // stairs peeking out of window 2
    line(442, 225, 423, 225);
    line(423, 225, 423, 230);
    line(442, 220, 428, 220);
    line(428, 220, 428, 225);  
    line(442, 215, 432, 215);
    line(432, 215, 432, 220);

    // window number 3
    arc(383, 170, 0, 180, 12); 
    line(371, 170, 371, 190);
    line(395, 170, 395, 190);
    line(371, 190, 395, 190);
    // stairs peeking out of window 3
    line(371, 185, 390, 185);
    line(390, 185, 390, 190);
    line(371, 180, 385, 180);
    line(385, 180, 385, 185);
    line(371, 175, 380, 175);
    line(380, 175, 380, 180);

    // window number 4
    arc(430, 135, 0, 180, 12);
    line(418, 135, 418, 155); 
    line(442, 135, 442, 155);
    line(418, 155, 442, 155);
    // stairs peeking out of window 4
    line(442, 150, 423, 150);
    line(423, 150, 423, 155);  
    line(442, 145, 428, 145);
    line(428, 145, 428, 150);
    line(442, 140, 432, 140);
    line(432, 140, 432, 145);

    // toit
    line(355, 100, 410, 50);
    line(410, 50, 465, 100);
    // window on toit
    circle(410, 80, 10);
    // flag pole
    line(460, 60, 460, 99);
}
void drawFlag(double t) {
    const int bx = 460, by = 60; // pole top
    const int h  = 20,  w  = 28;

    const double A  = 10.0;   // amplitude
    const double k  = 0.45;   // spatial frequency
    const double sp = 0.30;   // speed

    const int N = 12;
    int pts[2*(N+3)], p=0;

    pts[p++] = bx; pts[p++] = by;  // top-left on pole
    for (int i=0;i<=N;++i){
        int y = by + (h*i)/N;
        double s = 0.5 + 0.5*(double)i/N; // taper motion near pole
        int x = bx + w + (int)(s*A * sin(k*(y-by) + sp*t));
        pts[p++] = x; pts[p++] = y;
    }
    pts[p++] = bx; pts[p++] = by + h; // bottom-left

    setfillstyle(SOLID_FILL, WHITE);
    fillpoly(p/2, pts);
    for (int i=0;i<p-2;i+=2)
        line(pts[i], pts[i+1], pts[i+2], pts[i+3]);
}

int main(){
    int gd = DETECT, gm;
    initgraph(&gd, &gm, "");

    // draw static once on screen
    setbkcolor(BLACK);
    setcolor(WHITE);
    cleardevice();
    drawSceneStatic();

    // capture it to an off-screen buffer
    int maxx = getmaxx(), maxy = getmaxy();
    int sz   = imagesize(0, 0, maxx, maxy);
    void* back = malloc(sz);
    getimage(0, 0, maxx, maxy, back);   // snapshot of static scene

    long frame = 0;
    while (1) {
        // blit static scene (no clear -> no flicker)
        putimage(0, 0, back, COPY_PUT);

        // draw only animated parts
        drawFlag((double)frame);

        delay(30);
        ++frame;

        if (kbhit()) { getch(); break; }
    }

    free(back);
    closegraph();
    return 0;
}