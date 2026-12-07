//// ============================================================
////  PF Game Project
////  RUNG RUCKUS
////  MEMBERS :MANIHA  26l0596
////           MUNEEBA 26l0562
////           MAHEEN  26l0623
////
////  Controls For Reference:
//// 
////    LEFT / RIGHT  = run
////    UP / DOWN     = climb ladders
////    SPACE         = jump
////    ESC           = quit the game
////   
////  For Phase 3 we will show this on the menu screen
////    
////  Get from the bottom of each level to the EXIT door at the top.
////  Avoid the rolling barrels and the fire.
////  Collect coins for points and the green ball for an extra life.
////  Score 300 or more to become the MASTER COLLECTOR!
//// ============================================================
//
//#include <iostream>
//#include <windows.h>
//#include "myconsole.h"
//#include "mygraphics.h"
//using namespace std;
//
//
////------------------ window scale ------------------
////This is the window size you can adjust it
//const int SCALE = 4;
//
//
//void sRect(int x1, int y1, int x2, int y2, COLORREF lineColor, COLORREF fillColor)   //scaling the rectangle
//{
//    myRect(x1 * SCALE, y1 * SCALE, x2 * SCALE, y2 * SCALE, lineColor, fillColor);
//}
//
//void sLine(int x1, int y1, int x2, int y2, COLORREF lineColor)    //scaling the line
//{
//    myLine(x1 * SCALE, y1 * SCALE, x2 * SCALE, y2 * SCALE, lineColor);
//}
//
//void sEllipse(int x1, int y1, int x2, int y2, COLORREF lineColor, COLORREF fillColor)   //scaling the ellipse
//{
//    myEllipse(x1 * SCALE, y1 * SCALE, x2 * SCALE, y2 * SCALE, lineColor, fillColor);
//}
//
////normal text (ht 20 = about the size of the old text), uses the scaled font
//void sText(int x, int y, int ht, char str[], COLORREF color, COLORREF back)
//{
//    myDrawTextWithFont(x * SCALE, y * SCALE, ht * SCALE * 4 / 5, str, color, back);
//}
//
//// Announcement text
//void sTitle(int x, int y, int ht, char str[], COLORREF color, COLORREF back)
//{
//    myDrawTextWithFont(x * SCALE, y * SCALE, ht * SCALE, str, color, back);
//}
//
//const int SPACEKEY = 32;    //ASCII Value
//const int ENTERKEY = 13;
//
////------------------ floors ------------------
////floor 0 is the bottom, floor 4 is the top (where the exit is)
//const int FLOORS = 5;
//int floorY[FLOORS] = { 450, 360, 270, 180,  90 };
//int floorLeft[FLOORS] = { 20,  80,  20,  80,  20 };
//int floorRight[FLOORS] = { 620, 620, 560, 620, 560 };
//
////------------------ ladders ------------------
////each ladder goes from ladderFloor up to (ladderFloor + 1)
//const int LADDERS = 5;    //Number of ladders at each level
//int ladderX[3][LADDERS] = {
//    { 520, 140, 460, 180, 330 },   //level 1
//    { 300, 500, 120, 380, 200 },   //level 2      //These are the x coordinates of the ladders
//    { 100, 520, 360, 300, 160 }    //level 3
//};
//int ladderFloor[3][LADDERS] = {
//    { 0, 1, 2, 3, 0 },
//    { 0, 1, 2, 3, 2 },     //Tells which floor ladder is placed on
//    { 0, 1, 2, 3, 1 }
//};
//
////------------------ theme (colours) for each level ------------------
//COLORREF bgColor[3] = { RGB(0, 0, 0),       RGB(0, 0, 60),     RGB(40, 0, 40) };
//COLORREF floorColor[3] = { RGB(220, 40, 60),   RGB(0, 180, 80),   RGB(255, 140, 0) };
//COLORREF ladderColor[3] = { RGB(0, 220, 220),   RGB(255, 255, 0),  RGB(255, 255, 255) };
//COLORREF barrelColor[3] = { RGB(170, 90, 30),   RGB(160, 60, 200), RGB(150, 150, 150) };
//COLORREF textColor[3] = { RGB(255, 255, 255), RGB(255, 255, 0),  RGB(0, 255, 255) };
//
////------------------ difficulty for each level ------------------
//int barrelSpeed[3] = { 1, 1, 1 };    // pixels per frame (slowed down)
//int barrelDelay[3] = { 250, 250, 250 };
//int levelScore[3] = { 50, 75, 100 };    // points for finishing each level
//
////------------------ player ------------------
//const int PLAYER_W = 16;      //Hit Box
//const int PLAYER_H = 30;
//int px, py;          
//int pvy;             //vertical speed (for jumping)
//bool onLadder;
//bool walking;
//int walkFrame;       //used for the walking animation
//
////------------------ barrels (moving hazard) ------------------
//const int MAX_BARRELS = 10;                   //Number of barrels will be same for each level,active barrels
//const int BARREL = 14;                        //Size of barrels
//int bx[MAX_BARRELS], by[MAX_BARRELS];         //Barrel sizing array
//int bdir[MAX_BARRELS], bfloor[MAX_BARRELS];
//bool bactive[MAX_BARRELS], bfalling[MAX_BARRELS];
//
////------------------ fire (only in later levels 2 3) ------------------
////-1 means no fire
//const int FIRES = 3;            //The number of fire hazards per level
//int fireX[3][FIRES] = { { -1, -1, -1 },{ 400, 280, -1 },{ 300, 440, 420 } }; //x coordinates for each fire hazard
//int fireFloor[3][FIRES] = { { 0,  0,  0 },{ 1,   3,  0 },{ 0,   2,   4 } };  //the floor at which the fire hazard is at
//
////------------------ coins (treasure) ------------------
//const int COINS = 4;            //The number of coins per level
//int coinX[3][COINS] = { { 60, 600, 300, 400 },{ 100, 150, 450, 560 },{ 40, 600, 60, 200 } };   //x coordinates for each coins
//int coinFloor[3][COINS] = { { 0,   1,   3,   4 },{ 0,   1,   2,   3 },{ 0,   1,  2,   4 } };   //the floor at which the coins is at
//bool coinTaken[COINS];
//
////------------------ extra life ------------------
////ALWAYS in the same place on every level
//const int LIFE_X = 300;
//const int LIFE_FLOOR = 2;
//bool lifeTaken;
//
////------------------ exit door ------------------
//const int DOOR_X = 525;
//
//int level = 0;   
//int lives = 3;
//int score = 0;
//int frame = 0;           
//
//
////============================================================
////                      HELPER FUNCTIONS
////============================================================
//
////makes text like "LIVES: 3" from a label and a number
//void makeText(const char label[], int num, char out[])     
//{
//    int i = 0;
//    while (label[i] != '\0')
//    {
//        out[i] = label[i];
//        i++;
//    }
//
//    char digits[10];
//    int d = 0;
//    if (num == 0)
//    {
//        digits[d] = '0';
//        d++;
//    }
//    while (num > 0)
//    {
//        digits[d] = '0' + num % 10;
//        num = num / 10;
//        d++;
//    }
//    while (d > 0)
//    {
//        d--;
//        out[i] = digits[d];
//        i++;
//    }
//    out[i] = ' ';
//    out[i + 1] = ' ';
//    out[i + 2] = '\0';
//}
//
////copies words into a char array and draws them (max 19 letters)           
//void drawWords(int x, int y, const char words[], COLORREF color, COLORREF back)
//{
//    char buf[20];
//    int i = 0;
//    while (words[i] != '\0' && i < 19)
//    {
//        buf[i] = words[i];
//        i++;
//    }
//    buf[i] = '\0';
//    sText(x, y, 20, buf, color, back);
//}
//
//void eraseBox(int x1, int y1, int x2, int y2)
//{
//    sRect(x1, y1, x2, y2, bgColor[level], bgColor[level]);
//}
//
//void clearScreen(COLORREF color)
//{
//    sRect(0, 0, 700, 560, color, color);
//}
//
//bool keyDown(int key)
//{
//    if (GetAsyncKeyState(key) & 0x8000)
//        return true;
//    return false;
//}
//
////waits until ENTER or ESC is pressed and returns which one
//int waitForKey()
//{
//    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
//    int key = 0;
//    while (key != ENTERKEY && key != ESCKEY)
//        key = CheckKeyPressed(50);
//    return key;
//}
//
////does the box (x1,y1)-(x2,y2) touch the player?
//bool touchPlayer(int x1, int y1, int x2, int y2)
//{
//    if (px + 2 < x2 && px + PLAYER_W - 2 > x1 && py - PLAYER_H + 2 < y2 && py - 2 > y1)
//        return true;
//    return false;
//}
//
////============================================================
////                      DRAWING FUNCTIONS
////============================================================
//
//void drawHUD()
//{
//    char text[20];
//    makeText("LEVEL: ", level + 1, text);
//    sText(20, 5, 20, text, textColor[level], bgColor[level]);
//    makeText("LIVES: ", lives, text);
//    sText(220, 5, 20, text, textColor[level], bgColor[level]);
//    makeText("SCORE: ", score, text);
//    sText(420, 5, 20, text, textColor[level], bgColor[level]);
//}
//
//
//
//void drawStage()
//{
//    //floors
//    for (int i = 0; i < FLOORS; i++)
//        sRect(floorLeft[i], floorY[i], floorRight[i], floorY[i] + 10, floorColor[level], floorColor[level]);
//
//    //ladders: two rails with evenly spaced rungs
//    for (int i = 0; i < LADDERS; i++)
//    {
//        int x = ladderX[level][i];
//        int bottom = floorY[ladderFloor[level][i]];
//        int top = floorY[ladderFloor[level][i] + 1] + 10;
//        sLine(x, top, x, bottom, ladderColor[level]);           //left side of the ladder
//        sLine(x + 20, top, x + 20, bottom, ladderColor[level]); //right side of the ladder
//        for (int y = top + 10; y < bottom; y = y + 15)
//            sLine(x, y, x + 20, y, ladderColor[level]);   //Rungs of the ladder
//    }
//
//    //barrel thrower (brown box) at top left
//    sRect(30, 50, 85, 89, RGB(120, 60, 20), RGB(120, 60, 20));
//
//    //exit door at top right
//    sRect(DOOR_X, 50, DOOR_X + 25, 89, RGB(255, 255, 255), RGB(90, 50, 0));
//
//    //fire (flickers between red and orange)
//    COLORREF fireColor = RGB(255, 0, 0);
//    if ((frame / 5) % 2 == 0)
//        fireColor = RGB(255, 160, 0);
//    for (int i = 0; i < FIRES; i++)
//    {
//        if (fireX[level][i] != -1)
//        {
//            int y = floorY[fireFloor[level][i]];
//            sRect(fireX[level][i], y - 10, fireX[level][i] + 20, y, fireColor, fireColor);
//        }
//    }
//
//    //coins
//    for (int i = 0; i < COINS; i++)
//    {
//        if (coinTaken[i] == false)
//        {
//            int x = coinX[level][i];
//            int y = floorY[coinFloor[level][i]];
//            sEllipse(x, y - 22, x + 12, y - 10, RGB(255, 215, 0), RGB(255, 215, 0));
//        }
//    }
//
//    //extra life (green ball)
//    if (lifeTaken == false)
//        sEllipse(LIFE_X, floorY[LIFE_FLOOR] - 16, LIFE_X + 16, floorY[LIFE_FLOOR], RGB(0, 255, 0), RGB(0, 255, 0));
//}
//
////simple player: a head, a body and two legs.
////the legs spread apart every few frames while walking.
//void drawPlayer()
//{
//    COLORREF skin = RGB(255, 200, 150);
//    COLORREF shirt = RGB(230, 0, 0);
//    COLORREF pants = RGB(0, 120, 255);
//
//    sRect(px + 4, py - 30, px + 12, py - 22, skin, skin);      //head 
//    sRect(px + 3, py - 22, px + 13, py - 12, shirt, shirt);    //body
//
//    if (walking && (walkFrame / 4) % 2 == 1)
//    {
//        sLine(px + 8, py - 12, px + 2, py - 1, pants);         //legs apart
//        sLine(px + 8, py - 12, px + 14, py - 1, pants);
//    }
//    else
//    {
//        sLine(px + 5, py - 12, px + 5, py - 1, pants);         // legs straight
//        sLine(px + 11, py - 12, px + 11, py - 1, pants);
//    }
//}
//
//void drawHazards()
//{
//    //barrels
//    for (int i = 0; i < MAX_BARRELS; i++)
//        if (bactive[i])
//            sEllipse(bx[i], by[i] - BARREL, bx[i] + BARREL, by[i], barrelColor[level], barrelColor[level]);
//}
//
//
////============================================================
////                      PLAYER FUNCTIONS
////============================================================
//
//bool onGround()
//{
//    int center = px + PLAYER_W / 2;
//    for (int i = 0; i < FLOORS; i++)
//    {
//        if (py == floorY[i] && center >= floorLeft[i] && center <= floorRight[i])
//            return true;
//    }
//
//    
//    return false;
//}
//
////returns the ladder number the player can climb, or -1 if none
//int findLadder(bool goingUp)
//{
//    int center = px + PLAYER_W / 2;
//    for (int i = 0; i < LADDERS; i++)
//    {
//        int lx = ladderX[level][i];
//        int bottom = floorY[ladderFloor[level][i]];
//        int top = floorY[ladderFloor[level][i] + 1];
//
//        if (center >= lx && center <= lx + 20)
//        {
//            if (goingUp == true && py > top && py <= bottom)
//                return i;
//            if (goingUp == false && py >= top && py < bottom)
//                return i;
//        }
//    }
//    return -1;
//}
//
//void movePlayer()
//{
//    bool ground = onGround();
//    walking = false;
//
//    //---------- climbing ----------
//    if (keyDown(UPKEY) && (ground || onLadder))
//    {
//        int l = findLadder(true);
//        if (l != -1)
//        {
//            onLadder = true;
//            px = ladderX[level][l] + 2;
//            py = py - 3;
//            int top = floorY[ladderFloor[level][l] + 1];
//            if (py <= top)
//            {
//                py = top;
//                onLadder = false;
//            }
//        }
//    }
//    else if (keyDown(DOWNKEY) && (ground || onLadder))
//    {
//        int l = findLadder(false);
//        if (l != -1)
//        {
//            onLadder = true;
//            px = ladderX[level][l] + 2;
//            py = py + 3;
//            int bottom = floorY[ladderFloor[level][l]];
//            if (py >= bottom)
//            {
//                py = bottom;
//                onLadder = false;
//            }
//        }
//    }
//
//    if (onLadder)
//        return;
//
//    //---------- running ----------
//    if (keyDown(LEFTKEY))
//    {
//        px = px - 3;
//        walking = true;
//    }
//    if (keyDown(RIGHTKEY))
//    {
//        px = px + 3;
//        walking = true;
//    }
//    if (px < 20)
//        px = 20;
//    if (px > 620 - PLAYER_W)
//        px = 620 - PLAYER_W;
//    if (walking)
//        walkFrame++;
//
//    //---------- jumping ----------
//    if (keyDown(SPACEKEY) && ground)
//        pvy = -8;
//
//    //---------- gravity ----------
//    if (pvy < 0 || !onGround())
//    {
//        pvy = pvy + 1;
//        if (pvy > 8)
//            pvy = 8;
//
//        int newY = py + pvy;
//        int center = px + PLAYER_W / 2;
//
//        if (pvy > 0)   //falling, check if we land on a floor
//        {
//            for (int i = 0; i < FLOORS; i++)
//            {
//                if (py <= floorY[i] && newY >= floorY[i] &&
//                    center >= floorLeft[i] && center <= floorRight[i])
//                {
//                    newY = floorY[i];
//                    pvy = 0;
//                }
//            }
//        }
//        py = newY;
//    }
//}
//
//
////============================================================
////                      HAZARD FUNCTIONS
////============================================================
//
//void resetHazards()
//{
//    for (int i = 0; i < MAX_BARRELS; i++)
//        bactive[i] = false;
//}
//
//void throwBarrel()
//{
//    for (int i = 0; i < MAX_BARRELS; i++)
//    {
//        if (bactive[i] == false)
//        {
//            bactive[i] = true;
//            bfalling[i] = false;
//            bx[i] = 95;
//            by[i] = floorY[4];
//            bfloor[i] = 4;
//            bdir[i] = 1;
//            return;
//        }
//    }
//}
//
//void moveHazards()
//{
//    //---------- barrels ----------
//    for (int i = 0; i < MAX_BARRELS; i++)
//    {
//        if (bactive[i] == false)
//            continue;
//
//        if (bfalling[i] == false)
//        {
//            bx[i] = bx[i] + bdir[i] * barrelSpeed[level];
//            int center = bx[i] + BARREL / 2;
//            int f = bfloor[i];
//
//            if (center < floorLeft[f] || center > floorRight[f])
//            {
//                if (f == 0)
//                    bactive[i] = false;     //rolled off the screen
//                else
//                    bfalling[i] = true;     //falls to next floor
//            }
//        }
//        else
//        {
//            by[i] = by[i] + 3;     //falling speed (slowed down)
//            int below = bfloor[i] - 1;
//            if (by[i] >= floorY[below])
//            {
//                by[i] = floorY[below];
//                bfloor[i] = below;
//                bfalling[i] = false;
//
//                //floor 2 rolls right, floors 0, 1, 3 roll left
//                if (below == 2)
//                    bdir[i] = 1;
//                else
//                    bdir[i] = -1;
//            }
//        }
//    }
//}
//
//bool hazardHit()
//{
//    for (int i = 0; i < MAX_BARRELS; i++)
//        if (bactive[i] && touchPlayer(bx[i], by[i] - BARREL, bx[i] + BARREL, by[i]))
//            return true;
//
//    for (int i = 0; i < FIRES; i++)
//    {
//        if (fireX[level][i] != -1)
//        {
//            int y = floorY[fireFloor[level][i]];
//            if (touchPlayer(fireX[level][i], y - 10, fireX[level][i] + 20, y))
//                return true;
//        }
//    }
//    return false;
//}
//
//void collectItems()
//{
//    //coins = +10 points
//    for (int i = 0; i < COINS; i++)
//    {
//        int x = coinX[level][i];
//        int y = floorY[coinFloor[level][i]];
//        if (coinTaken[i] == false && touchPlayer(x, y - 22, x + 12, y - 10))
//        {
//            coinTaken[i] = true;
//            score = score + 10;
//            eraseBox(x - 2, y - 24, x + 14, y - 8);
//            Beep(1200, 40);
//        }
//    }
//
//   
//
//    //green ball = +1 life
//    int y = floorY[LIFE_FLOOR];
//    if (lifeTaken == false && touchPlayer(LIFE_X, y - 16, LIFE_X + 16, y))
//    {
//        lives++;
//        lifeTaken = true;
//        eraseBox(LIFE_X - 2, y - 18, LIFE_X + 18, y);
//        Beep(1500, 80);
//    }
//}
//
//
////============================================================
////                      PLAYING A LEVEL
////============================================================
//
//void resetPlayer()
//{
//    px = 580;
//    py = floorY[0];
//    pvy = 0;
//    onLadder = false;
//    walking = false;
//}
//
////returns true if the level is finished, false if the game is over
//bool playLevel()
//{
//    lifeTaken = false;
//    for (int i = 0; i < COINS; i++)
//        coinTaken[i] = false;
//   
//
//    frame = 0;      //platforms always start their cycle from the beginning
//    resetPlayer();
//    resetHazards();
//    clearScreen(bgColor[level]);
//
//    char text[20];
//    makeText("LEVEL ", level + 1, text);
//    sText(280, 220, 20, text, textColor[level], bgColor[level]);
//    Sleep(1500);
//    clearScreen(bgColor[level]);
//
//    int timer = barrelDelay[level] - 20;
//
//    while (true)
//    {
//        if (keyDown(ESCKEY))
//            return false;
//
//        frame++;
//
//        //1. erase things that move
//        eraseBox(px - 2, py - PLAYER_H - 2, px + PLAYER_W + 2, py + 1);
//        for (int i = 0; i < MAX_BARRELS; i++)
//            if (bactive[i])
//                eraseBox(bx[i] - 2, by[i] - BARREL - 2, bx[i] + BARREL + 2, by[i] + 1);
//
//        //2. move things
//        movePlayer();
//        moveHazards();
//        timer++;
//        if (timer >= barrelDelay[level])
//        {
//            throwBarrel();
//            timer = 0;
//        }
//
//        collectItems();
//
//        //3. draw everything
//        drawStage();
//        drawHazards();
//        drawPlayer();
//        drawHUD();
//
//        //4. touched a hazard?
//        if (hazardHit())
//        {
//            lives--;
//            drawHUD();
//            Beep(200, 400);
//            Sleep(600);
//
//            if (lives == 0)
//                return false;
//
//            resetPlayer();
//            resetHazards();
//            clearScreen(bgColor[level]);
//            timer = barrelDelay[level] - 20;
//        }
//
//        //5. reached the exit?
//        if (py == floorY[4] && onLadder == false && px + PLAYER_W >= DOOR_X + 5)
//        {
//            score = score + levelScore[level];
//            drawHUD();
//            Beep(800, 150);
//            Beep(1000, 150);
//            Beep(1300, 250);
//            Sleep(500);
//            return true;
//        }
//
//        Sleep(30);
//    }
//}
//
//
////============================================================
////                      SCREENS
////============================================================
//
//void endScreen(bool won)
//{
//    COLORREF black = RGB(0, 0, 0);
//    clearScreen(black);
//
//    char winText[] = "YOU WIN!";
//    char loseText[] = "GAME OVER";
//    if (won)
//        sTitle(200, 120, 70, winText, RGB(0, 255, 0), black);
//    else
//        sTitle(180, 120, 70, loseText, RGB(255, 0, 0), black);
//
//    char text[20];
//    makeText("FINAL SCORE: ", score, text);
//    sText(240, 250, 20, text, RGB(255, 255, 255), black);
//    drawWords(220, 330, "PRESS ENTER", RGB(255, 255, 0), black);
//    waitForKey();
//}
//
////shown if the player scores 300 or more  (The interesting thing in our program)
//void masterCollectorScreen()
//{
//    COLORREF black = RGB(0, 0, 0);
//    COLORREF gold = RGB(255, 200, 0);
//    clearScreen(black);
//
//    //trophy made of rectangles and lines
//    sRect(280, 80, 360, 160, gold, gold);     //cup
//    sLine(280, 95, 260, 95, gold);            //left handle
//    sLine(260, 95, 260, 130, gold);
//    sLine(260, 130, 280, 130, gold);
//    sLine(360, 95, 380, 95, gold);            //right handle
//    sLine(380, 95, 380, 130, gold);
//    sLine(380, 130, 360, 130, gold);
//    sRect(312, 160, 328, 190, gold, gold);    //stem
//    sRect(290, 190, 350, 205, gold, gold);    //base
//
//    drawWords(240, 240, "CONGRATULATIONS!", gold, black);
//    drawWords(240, 270, "MASTER COLLECTOR!", gold, black);
//    drawWords(240, 340, "PRESS ENTER", RGB(255, 255, 0), black);
//    Beep(1000, 150);
//    Beep(1300, 150);
//    Beep(1600, 300);
//    waitForKey();
//}
//
//
////============================================================
////                           MAIN
////============================================================
//int main()
//{
//    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
//    COORD bufferSize;
//    bufferSize.X = 400;
//    bufferSize.Y = 200;
//    SetConsoleScreenBufferSize(out, bufferSize);
//    MoveWindow(GetConsoleWindow(), 20, 20, 700 * SCALE, 560 * SCALE, TRUE);
//    ClearScreen();
//    Sleep(500);
//
//    //the game starts right away (no menu),we will add it later
//    lives = 3;
//    score = 0;
//    bool won = true;
//
//    //levels must be finished in order
//    for (level = 0; level < 3; level++)
//    {
//        if (playLevel() == false)
//        {
//            won = false;
//            break;
//        }
//    }
//
//    endScreen(won);
//    if (score >= 300)
//        masterCollectorScreen();
//
//    return 0;
//}