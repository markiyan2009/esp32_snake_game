#ifndef CLASSES_H
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <Arduino.h>
#include <string_view>

#define PIXEL_SIZE 5
#define MAX_SNAKE_SIZE 50

class Button{  
  public:
    unsigned int pin;
    Button(unsigned int pN);
    void init();


};

class Snake {
private:
    unsigned int pixel_size;
    Adafruit_ST7735& tft; // Посилання на дисплей
    
public:
    unsigned int size;
    int pos[2][50] = {
      {40, 35, 30, 25},
      {0,0,0,0}
    };
    std::string_view direction = "right";
    int next_pos[2][1];
    
    Snake(unsigned int snake_size, unsigned int px_size, Adafruit_ST7735& display);

    void update();
    void show();
};

class Apple{
  private:
    Adafruit_ST7735& tft;
  public:
    int x;
    int y;
  
  Apple(int appleX, int appleY, Adafruit_ST7735& display);

  void collide(Snake& snake);
  void show();

};

#endif