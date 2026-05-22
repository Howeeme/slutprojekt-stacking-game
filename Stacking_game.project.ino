#include <U8glib.h>

int dir = 1;
int pos = 1;
int life = 40;
int level = 0;
int thickness = 4;
const int buttonPin = 3;
unsigned long lastPress = 0;
const int cooldown = 300;
const int vertical = 128 / thickness;
int save_pos[32] = { 0 };
int save_life[32] = { 0 };
int i = 0;
int speed = 1;
int status = 1;

// animating the win/lose screens
int wo = 30;
int wd = 40;
int woDir = 3;

int lx = 10;
int lxDir = 3;
int lp = 35;


U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);


void setup() {
  // put your setup code here, to run once:

  u8g.setFont(u8g_font_unifont);
  Serial.begin(9600);

  // start sidan
  while (digitalRead(buttonPin) == LOW) {
    drawStartscreen();
  }
  delay(500);
}

void loop() {
  // put your main code here, to run repeatedly:
  int buttonState = digitalRead(buttonPin);

  // farten samt vilket håll blocket går
  if (pos <= 0) {
    dir = 1 * speed;
  }
  if ((pos + life) >= 63) {
    dir = -1 * speed;
  }

  pos += dir;

  // if game status 1 - the game plays, if game status 2 - you win screen, if game status 3 - loose screen

  if (status == 1){
    draw();
    Serial.println(pos);
    if (buttonState == HIGH && millis() - lastPress > cooldown) {
      lastPress = millis();

      if ((level % 10) == 0) speed++;

      if (level > 0) {
        // Compare current position to the one BELOW it
        int prev_start = save_pos[level - 1];
        int prev_end = save_pos[level - 1] + save_life[level - 1];
        int curr_start = pos;
        int curr_end = pos + life;

        // Calculate intersection
        int final_start = max(curr_start, prev_start);
        int final_end = min(curr_end, prev_end);

        life = final_end - final_start;
        pos = final_start;  // Snap the moving block to the overlap
      }


      if (life <= 0) {
        // Game Over: Reset
        level = 0;
        life = 40;
        speed = 1;
        pos = 1;
        status = 3;

      } else {
        // Save the successful overlap and move up
        save_pos[level] = pos;
        save_life[level] = life;
        level++;

        // Safety check for array size and check if you've won
        if (level >= 32) status = 2;
      }
    }

  } else if (status == 2) {  // if you win
    drawWin();
    delay(200);

    // resets everything
    level = 0;
    life = 40;
    speed = 1;
    pos = 1;

    if (buttonState == HIGH) status = 1; // return to main code

  } else if (status == 3) { // if you lose
    drawLose();
    delay(200);

    if (buttonState == HIGH) status = 1; // Return to main code
  }
}

void draw() {
  u8g.undoRotation();
  u8g.firstPage();
  do {
    // 1. Draw the "Tower" (all previously placed blocks)
    for (int i = 0; i < level; i++) {
      u8g.drawBox(i * thickness, save_pos[i], thickness, save_life[i]);
    }
    // 2. Draw the "Active Block" (the one currently moving)
    // We use (level * thickness) to place it exactly one step ahead of the tower
    u8g.drawBox(level * thickness, pos, thickness, life);  // (x, y, w, h)

  } while (u8g.nextPage());
}


void drawStartscreen() {
  u8g.firstPage();
  do {
    u8g.setRot90();
    u8g.drawCircle(32, 32, 31);  // x, y, rad
    u8g.drawStr(1, 90, "Press to");
    u8g.drawStr(14, 105, "Start");



  } while (u8g.nextPage());
}




void drawWin() { // animating the eyes and mouth
  wo += woDir;
  wd += woDir;
  if (wo >= 36) woDir = -2;
  if (wo <= 24) woDir = 2;
  
  
  u8g.firstPage();
  do {
    u8g.setRot90();
    u8g.drawCircle(32, 32, 31);  // x, y, rad
    u8g.setFont(u8g_font_unifont);
    u8g.drawStr(0, 90, "You Win!");

    u8g.setFont(u8g_font_5x7);
    u8g.drawStr(14, 115, "Press to");
    u8g.drawStr(6, 125, "Start again");


    u8g.setFont(u8g_font_10x20);
    u8g.drawStr(13, wo, "O");
    u8g.drawStr(43, wo, "O"); // x, y, rad

    u8g.setFont(u8g_font_fur17);
    u8g.setRot180();
    u8g.drawStr(wd, 40, "D");
  } while (u8g.nextPage());
}


void drawLose() { // animating the eyes and mouth
  lx += lxDir;
  lp -= lxDir;
  if (lx >= 17) lxDir = -2;
  if (lx <= 3) lxDir = 2;
  
  u8g.firstPage();
  do {
    u8g.setRot90();
    u8g.drawCircle(32, 32, 31);  
    u8g.setFont(u8g_font_unifont);
    u8g.drawStr(0, 90, "You Lose");

    u8g.setFont(u8g_font_5x7);
    u8g.drawStr(14, 115, "Press to");
    u8g.drawStr(6, 125, "Start again");


    u8g.setFont(u8g_font_10x20);
    u8g.drawStr(lx, 33, "X");
    u8g.drawStr(lx + 35, 33, "X"); // x, y, rad

    u8g.setFont(u8g_font_fur17);
    u8g.setRot180();
    u8g.drawStr(42, lp, "P");
  } while (u8g.nextPage());
}
