/*
 * Ros node on arduino.
 * This node subscribe to four topic. Three for each level of lead, one for brightness
 */

#include <ros.h>
#include <std_msgs/ColorRGBA.h> //Leds
#include <std_msgs/UInt8.h> //Brightness
#include <Adafruit_NeoPixel.h>

#define LED_PIN 6 //LEDs connected to pin 6
#define LED_COUNT 18 //Number of LED
#define ROW 3 //Number rows
#define LED_COUNT_PER_ROW (LED_COUNT/ROW) //Number of LED set per rows
#define BRAKE_PIN 9 //Brakes connected to pin 9

//Initialaze strip LED
Adafruit_NeoPixel strip(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);
//   NEO_KHZ800  800 KHz bitstream (most NeoPixel products w/WS2812 LEDs)
//   NEO_KHZ400  400 KHz (classic 'v1' (not v2) FLORA pixels, WS2811 drivers)
//   NEO_GRB     Pixels are wired for GRB bitstream (most NeoPixel products)
//   NEO_RGB     Pixels are wired for RGB bitstream (v1 FLORA pixels, not v2)
//   NEO_RGBW    Pixels are wired for RGBW bitstream (NeoPixel RGBW products)

ros::NodeHandle lednode;

//Color stockage, The A value is the blinking time in milliseconde
std_msgs::ColorRGBA color_middle;
std_msgs::ColorRGBA color_bottom;
std_msgs::ColorRGBA color_top;

//Brightness stockage
std_msgs::UInt8 brightness;

//brake
std_msgs::UInt8 brake;

//Calbacks
void ledMiddleCallback( const std_msgs::ColorRGBA& color_msg){
    color_middle = color_msg;
}


void ledBottomCallback( const std_msgs::ColorRGBA& color_msg){
    color_bottom = color_msg;
}


void ledTopCallback( const std_msgs::ColorRGBA& color_msg){
    color_top = color_msg;
}

void brightCallback( const std_msgs::UInt8& bright_msg){
    brightness = bright_msg;
}

//Subscriber
ros::Subscriber<std_msgs::ColorRGBA> sub_middle_led("set_middle_led", ledMiddleCallback);
ros::Subscriber<std_msgs::ColorRGBA> sub_bottom_led("set_bottom_led", ledBottomCallback);
ros::Subscriber<std_msgs::ColorRGBA> sub_top_led("set_top_led", ledTopCallback);
ros::Subscriber<std_msgs::UInt8> sub_brightness("set_brightness", brightCallback);


void setup() {
  pinMode(LED_PIN, OUTPUT);  //Led 
  pinMode(BRAKE_PIN, OUTPUT);  //brake 

  lednode.initNode(); //Initialize ROS node
  lednode.subscribe(sub_middle_led);
  lednode.subscribe(sub_bottom_led);
  lednode.subscribe(sub_top_led);
  lednode.subscribe(sub_brightness);

  strip.begin(); //Initialize led strip
  strip.show();
  brightness.data = 100; //Initialize brightness
  color_middle.r = 255; //Initialize color to booting
  color_middle.g = 80; //Initialize color to booting
  color_middle.b = 0; //Initialize color to booting
  color_middle.a = 0; //Initialize color to booting

  //init brakes
  brake.data = 1;
  digitalWrite(BRAKE_PIN, HIGH); //release brake by default
}

void loop() {
  /*
   * check if a period of blinking (value A in milliseconde) has passed and check the led state
   * If the LED is LOW we put it HIGH and if the led is HIGHT we put it LOW only if the blinkig
   * time is upper than 0 (If it's 0 the LEDs are always on).
   */
  unsigned long current_time = millis();

  // first row
  if(color_bottom.a == 0.0){ // Color all led
    for(int i = 0; i < LED_COUNT_PER_ROW; i++){
      strip.setPixelColor(i, color_bottom.r, color_bottom.g, color_bottom.b);
    }
  }
  else { // Blinking led
    if(((int)(millis() / color_bottom.a)) % 2){
      for(int i = 0; i < LED_COUNT_PER_ROW ; i++){
        strip.setPixelColor(i, color_bottom.r, color_bottom.g, color_bottom.b);
      }
    }
    else {
      for(int i = 0; i < LED_COUNT_PER_ROW ; i++){
        strip.setPixelColor(i,0, 0, 0);
      }
    }
  }

  // second row
  if(color_middle.a == 0.0){ // Color all led
    for(int i = LED_COUNT_PER_ROW; i < LED_COUNT_PER_ROW*2; i++){
      strip.setPixelColor(i, color_middle.r, color_middle.g, color_middle.b);
    }
  }
  else { // Blinking led
    if(((int)(millis() / color_middle.a)) % 2){
      for(int i = LED_COUNT_PER_ROW; i < LED_COUNT_PER_ROW*2 ; i++){
        strip.setPixelColor(i, color_middle.r, color_middle.g, color_middle.b);
      }
    }
    else {
      for(int i = LED_COUNT_PER_ROW; i < LED_COUNT_PER_ROW*2 ; i++){
        strip.setPixelColor(i,0, 0, 0);
      }
    }
  }

  // third row
  if(color_top.a == 0.0){ // Color all led
    for(int i = LED_COUNT_PER_ROW*2; i < LED_COUNT_PER_ROW*3; i++){
      strip.setPixelColor(i, color_top.r, color_top.g, color_top.b);
    }
  }
  else { // Blinking led
    if(((int)(millis() / color_top.a)) % 2){
      for(int i = LED_COUNT_PER_ROW*2; i < LED_COUNT_PER_ROW*3 ; i++){
        strip.setPixelColor(i, color_top.r, color_top.g, color_top.b);
      }
    }
    else {
      for(int i = LED_COUNT_PER_ROW*2; i < LED_COUNT_PER_ROW*3 ; i++){
        strip.setPixelColor(i,0, 0, 0);
      }
    }
  }

  //brakes
  if(brake.data == 0 )
    digitalWrite(BRAKE_PIN, LOW); //put brakes
  else
    digitalWrite(BRAKE_PIN, HIGH); //release brake

  strip.setBrightness(brightness.data);
  strip.show();
  lednode.spinOnce();
  delay(10);
}
