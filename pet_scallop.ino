#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64 
#define OLED_RESET    -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DHTPIN 15       
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

int left_eye_y = 32;
int right_eye_y = 32;
int eye_width = 30, eye_height = 18;
int corner_radius = 8;

int left_eye_x_min = 30, left_eye_x_max = 50;
int right_eye_x_min = 78, right_eye_x_max = 98;

float lastTemp = 25; 

void draw_eyes(int left_eye_x, int right_eye_x, bool blink=false, float temperature=25) {
  display.clearDisplay();
  
  int eye_h = eye_height;
  if(blink) eye_h = 2;
  
  display.fillRoundRect(left_eye_x - eye_width/2, left_eye_y - eye_h/2,
                        eye_width, eye_h, corner_radius, SSD1306_WHITE);
  display.fillRoundRect(right_eye_x - eye_width/2, right_eye_y - eye_h/2,
                        eye_width, eye_h, corner_radius, SSD1306_WHITE);

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(40, 50);
  display.print("Temp: ");
  display.print(temperature);
  display.print((char)247);
  display.print("C");

  display.display();
}

void setup() {
  Wire.begin(21, 22);
  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  dht.begin();
}

void loop() {
  float temperature = dht.readTemperature();
  if (isnan(temperature)) temperature = lastTemp;

  int left_x, right_x;
  
  if(temperature > lastTemp){
    left_x = left_eye_x_max;
    right_x = right_eye_x_max;
    
    draw_eyes(left_x, right_x, true, temperature); // kedip
    delay(150);
    draw_eyes(left_x, right_x, false, temperature);
    delay(150);
  } else if(temperature < lastTemp){
    left_x = left_eye_x_min;
    right_x = right_eye_x_min;
    draw_eyes(left_x, right_x, false, temperature);
    delay(500);
  } else {
    left_x = map(temperature, 20, 35, left_eye_x_min, left_eye_x_max);
    right_x = map(temperature, 20, 35, right_eye_x_min, right_eye_x_max);
    draw_eyes(left_x, right_x, false, temperature);
    delay(500);
  }

  lastTemp = temperature;
}
