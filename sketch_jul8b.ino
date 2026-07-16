#include "classes.h"

#define btnUpPin 25
#define btnDownPin 21
#define btnLeftPin 17
#define btnRightPin 16
  
#define TFT_CS 5
#define TFT_DC 32
#define TFT_RST 15

unsigned long previous_millis = 0;
unsigned long interval = 250;
unsigned long current_millis = 0;


#define PIXEL_SIZE

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

Button btn_right(16);
Button btn_left(17);
Button btn_down(21);
Button btn_up(25);

Snake snake(10 , 5, tft);
Apple apple = Apple(120, 60,tft);

void setup(){
  tft.initR(INITR_BLACKTAB);
  tft.setRotation(1);
  tft.fillScreen(ST7735_BLACK);

  tft.setCursor(0, 0);
  tft.setTextColor(ST7735_WHITE);
  tft.setTextSize(1);

  snake.show();
  
  btn_down.init();
  btn_left.init();
  btn_right.init();
  btn_up.init();

  Serial.begin(9600);
}

void loop(){

  if (digitalRead(btn_right.pin) == LOW && snake.direction != "left") snake.direction = "right";
  if (digitalRead(btn_left.pin) == LOW && snake.direction != "right") snake.direction = "left";
  if (digitalRead(btn_down.pin) == LOW && snake.direction != "up") snake.direction = "down";
  if (digitalRead(btn_up.pin) == LOW && snake.direction != "down") snake.direction = "up";
  
  apple.collide(snake);

  current_millis = millis();
  if (current_millis - previous_millis >= interval ) {
    previous_millis = current_millis;

    Serial.println(snake.direction.data());
    Serial.println(snake.size);
    snake.update();
    snake.show();
    apple.show();
    
  }
}











