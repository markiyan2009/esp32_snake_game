#include "classes.h"
#define PIXEL_SIZE 5
#define MAX_SNAKE_SIZE 50 
#define SCREEN_WIDTH 160
#define SCREEN_HEIGHT 128

Button::Button(unsigned int pN){
  pin = pN;
};

void Button::init(){
  pinMode(pin, INPUT_PULLUP);
};

Snake::Snake(unsigned int snake_size, unsigned int px_size, Adafruit_ST7735& display) 
    : size(snake_size), pixel_size(px_size), tft(display) {}

void Snake::update(){

  next_pos[0][0] = pos[0][0];
  next_pos[1][0] = pos[1][0];

  if (direction == "right") next_pos[0][0] += PIXEL_SIZE;
  else if (direction == "left") next_pos[0][0] -= PIXEL_SIZE;
  else if (direction == "down") next_pos[1][0] += PIXEL_SIZE;
  else if (direction == "up") next_pos[1][0] -= PIXEL_SIZE;

  if (next_pos[0][0] >= SCREEN_WIDTH)  next_pos[0][0] = 0;
  if (next_pos[0][0] < 0) next_pos[0][0] = SCREEN_WIDTH - PIXEL_SIZE;
  if (next_pos[1][0] >= SCREEN_HEIGHT) next_pos[1][0] = 0;
  if (next_pos[1][0] < 0) next_pos[1][0] = SCREEN_HEIGHT;

  for (int i = size - 1; i > 0; i--) {
    pos[0][i] = pos[0][i - 1];
    pos[1][i] = pos[1][i - 1];
  }

  pos[0][0] = next_pos[0][0];
  pos[1][0] = next_pos[1][0];

  for (int i = 1; i < size; i++) {
    if (pos[0][0] == pos[0][i] && pos[1][0] == pos[1][i]) {
      for (int j = size - 1; j >= i; j--){
        tft.fillRect(pos[0][j],pos[1][j], PIXEL_SIZE, PIXEL_SIZE, ST7735_BLACK);
      }
      size = i; 
      break; 
      
  }
}
  
};

void Snake::show(){

  for (int i = 0; i < size; i++){

    tft.fillRect(pos[0][i], pos[1][i], pixel_size, pixel_size, ST7735_GREEN);

  }
  tft.fillRect(pos[0][size - 1], pos[1][size - 1], PIXEL_SIZE, PIXEL_SIZE, ST7735_BLACK);
  

};

Apple::Apple(int appleX, int appleY, Adafruit_ST7735& display) : x(appleX), y(appleY), tft(display){} 

void Apple:: show(){

  tft.fillRect(x, y, PIXEL_SIZE, PIXEL_SIZE, ST7735_RED);

}

void Apple :: collide(Snake& snake){

  if (x == snake.pos[0][0] && y == snake.pos[1][0]){

    snake.size++;
    x = random(0, SCREEN_WIDTH / PIXEL_SIZE) * PIXEL_SIZE;
    y = random(0, SCREEN_HEIGHT / PIXEL_SIZE) * PIXEL_SIZE;

  }

}
