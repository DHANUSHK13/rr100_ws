/*
 * Ros node on arduino.
 * This node subscribe to four topic. Three for each level of lead, one for brightness
 */
#define USE_TEENSY_HW_Serial1

#include <Adafruit_NeoPixel.h>

#define ROBOPAD_PIN 12 //robopad HALL connected to pin 12
#define RELAYCHARGE_PIN 3 //RELAY TO CHARGE FROM ROBOPAD connected to pin 3

#define LED_R_PIN 2 //mosfets
#define LED_G_PIN 3 
#define LED_B_PIN 4 

#define BRAKE_PIN 9 //Brakes connected to pin 9

#define HUMIDITY_PIN A6
#define TEMP_PIN A5

#define HUMIDITY_EXT_PIN A4
#define TEMP_EXT_PIN A3

#define COLOR_BLACK 0,0,0
#define COLOR_RED 255,0,0




//Exit robopad
bool exit_robopad_;
bool pin_robopad_high_ = false;
const unsigned long exit_interval_ = 60000;
unsigned long exit_time_ = 0;


struct ColorRGBA {
  uint16_t r; // Composante rouge
  uint16_t g; // Composante verte
  uint16_t b; // Composante bleue
  uint16_t a; // Composante alpha (opacité)
};

enum MsgType{
  BK,
  RB,
 // LM, 
 // LF,
 // LB,
  LD,
  BR,
  EX,
  RQ
};

MsgType msg_type;

//Color stockage, The A value is the blinking time in milliseconde
ColorRGBA color_state_;

//Brightness stockage
uint16_t brightness_;

//zero ring
int8_t ring_zero_ = 0;

//Init cpt_
int position_ = 0;
int cpt_ = 0;

//ros connection
bool msg_received = true;
bool was_connected_ = true;
const unsigned long connection_lost_duration_ = 600000;
unsigned long last_heartbeat_loss_time_ = 0;
unsigned long last_connection_time_ = 0;

//docking status
bool is_docked_;
const unsigned long docking_interval_ = 18000000;
unsigned long previous_time_ = 0;

//brake status
bool brake_;
const unsigned long braking_max_duration_ = 2000;
unsigned long brake_time_ = 0;

// member value
int cpt_sensor_pub_;
bool heartbeat_ = false;

int index;

int8_t temperature_;
int8_t humidity_;
int8_t temperature_ext_;
int8_t humidity_ext_;

char output_buffer_[32];

String buf;
char data_rq_[9];


//#define DEBUG_ECHO // Comment to deactivate

// Force inline functions (otherwise compiler not necessarily inlining)
inline void debug_echo(const char * message) __attribute__((always_inline));
inline void set_dome_color(const int r,const int g,const int b) __attribute__((always_inline));

void debug_echo(const char * message){
  #ifdef DEBUG_ECHO
  Serial1.write(message);
  Serial1.write("\n");
  #endif // DEBUG_ECHO
}

void set_dome_color(const int r,const int g,const int b){
  digitalWrite(LED_R_PIN, r); 
  digitalWrite(LED_G_PIN, g); 
  digitalWrite(LED_B_PIN, b); 
  }

void setup() {
    
  pinMode(LED_BUILTIN, OUTPUT);

  pinMode(LED_R_PIN, OUTPUT);  // led dome 
  pinMode(LED_G_PIN, OUTPUT);  // 
  pinMode(LED_B_PIN, OUTPUT);  // 

  pinMode(BRAKE_PIN, OUTPUT);  //brake 
  pinMode(RELAYCHARGE_PIN, OUTPUT);           // RELAY CHARGEMENT to OUTPUT
  pinMode(ROBOPAD_PIN, INPUT);           // HALL ROBOPAD to input

  digitalWrite(ROBOPAD_PIN, HIGH);       // turn on pullup resistors
  
  brightness_ = 100; //Initialize brightness
  set_dome_color(255,80,0);

  Serial1.begin(9600);
  Serial1.setTimeout(100);


  is_docked_ = false;
  Serial1.write("DK:0\n");
  
  //init brakes
  brake_ = false; 
  digitalWrite(BRAKE_PIN, HIGH); //release brake by default

  exit_robopad_ = false;
}

void loop() {
  /*
   * check if a period of blinking (value A in milliseconde) has passed and check the led state
   * If the LED is LOW we put it HIGH and if the led is HIGHT we put it LOW only if the blinkig
   * time is upper than 0 (If it's 0 the LEDs are always on).
   */
  unsigned long current_time = millis();

  if (current_time < last_connection_time_) {
    last_connection_time_ = current_time;
  }
  if (current_time < previous_time_) {
    previous_time_ = current_time;
  }
  if (current_time < brake_time_) {
    brake_time_ = current_time;
  }
  if (current_time < exit_time_) {
    exit_time_ = current_time;
  }
  if (current_time < last_heartbeat_loss_time_) {
    last_heartbeat_loss_time_ = current_time;
  }
  
  //read Serial1 and decode messages
  if (Serial1.available() > 0) {
    //char inChar = Serial1.read();
    heartbeat_ = true;
    last_heartbeat_loss_time_ = current_time;
    buf = Serial1.readStringUntil('\n');
    if (buf != NULL){
      decodeMessage(buf);
      msg_received = true;
    }
  }else{
    msg_received = false;
  }

  if(msg_received){
    //Serial1.println("action");
    switch(msg_type){
      
      case BK:   
       //brakes
        if(brake_ == true && digitalRead(BRAKE_PIN) == 1){
          digitalWrite(BRAKE_PIN, LOW); //put brakes
          brake_time_ = current_time;
        }
        else if(brake_ == false && digitalRead(BRAKE_PIN) == 0){
          digitalWrite(BRAKE_PIN, HIGH); //release brake
          brake_ == false;
        }
        break;

      case RQ:
        if (strcmp(data_rq_, "DK") == 0) {
          if(digitalRead(ROBOPAD_PIN) == 0 ){ 
            Serial1.write("DK:1\n");
          }
          else
          {
            Serial1.write("DK:0\n");
          }
        }
        break;
     default:
        break;
    }    
    msg_received = false;
  }

  //Brake OFF - safety mesure
  if (digitalRead(BRAKE_PIN) == 0 && current_time - brake_time_ > braking_max_duration_){
    digitalWrite(BRAKE_PIN, HIGH); //release brake
    brake_ == false;
  }
  
  //ROBOPAD
  if(digitalRead(ROBOPAD_PIN) == 0 ){    
    if (exit_robopad_ && pin_robopad_high_){
      digitalWrite(RELAYCHARGE_PIN, LOW);
      pin_robopad_high_ = false;
      exit_time_ = current_time;
    }
    else if (exit_robopad_ && current_time - exit_time_ >= exit_interval_){
      exit_time_ = current_time;
      exit_robopad_ = false;
    }
    else if (!exit_robopad_){
      digitalWrite(RELAYCHARGE_PIN, HIGH); //PERMIT CHARGE
      pin_robopad_high_ = true;
    }
    if(!is_docked_){ // status changed
      is_docked_ = true; // update and publish status
      Serial1.write("DK:1\n");
      previous_time_ = current_time;
    }
    if (current_time - previous_time_ >= docking_interval_){
      digitalWrite(RELAYCHARGE_PIN, LOW);
      pin_robopad_high_ = false;
      delay(10000);
      previous_time_ = current_time;
    }
  }
  else{
    digitalWrite(RELAYCHARGE_PIN, LOW); //CUT CHARGE
    pin_robopad_high_ = false;
    exit_robopad_ = false;
    if(is_docked_){ // status changed (supposed to be at false)
      is_docked_ = false; // update and publish status
      Serial1.write("DK:0\n");
    }
  }



  if (cpt_sensor_pub_ < 100){
    cpt_sensor_pub_ += 1;
  }
  else {
    temperature_ = getTempPCB(TEMP_PIN);  
    sprintf(output_buffer_, "TP:%d\n", temperature_);
    Serial1.write(output_buffer_);

    humidity_ = getHumidityPCB(HUMIDITY_PIN, temperature_);
    if (humidity_ != 0.0){
      sprintf(output_buffer_, "HM:%d\n", humidity_);
      Serial1.write(output_buffer_);
    }

    temperature_ext_ = getTemp(TEMP_EXT_PIN);
    sprintf(output_buffer_, "TX:%d\n", temperature_ext_);
    Serial1.write(output_buffer_);

    humidity_ext_ = getHumidity(HUMIDITY_EXT_PIN, temperature_ext_);
    if (humidity_ext_ != 0.0){
      sprintf(output_buffer_, "HX:%d\n", humidity_ext_);
      Serial1.write(output_buffer_);

    }
    cpt_sensor_pub_ = 0;
  }

  if (!heartbeat_){
    if (was_connected_ && (current_time - last_heartbeat_loss_time_> 2500)){      
      was_connected_ = false;
      last_connection_time_ = current_time;
      digitalWrite(LED_BUILTIN, HIGH);
    }
    else if (!was_connected_ && current_time - last_connection_time_> connection_lost_duration_ ){     
      digitalWrite(LED_BUILTIN, LOW);
    }
  }
  else if (!was_connected_){
    was_connected_ = true;
    digitalWrite(LED_BUILTIN, LOW);
    
    if(digitalRead(ROBOPAD_PIN) == 0 ){ 
      Serial1.write("DK:1\n");
    }
    else
    {
      Serial1.write("DK:0\n");
    }
  }
  heartbeat_ =  false;

  
  set_dome_color(color_state_.r,color_state_.g,color_state_.b);
  delay(10);
}


float getHumidityPCB(int pin, float degreesCelsius){
  //caculate relative humidity
  //float supplyVolt = 5.0;

  // read the value from the sensor:
  int HIH4030_Value = analogRead(pin);
  //float voltage = HIH4030_Value/1023. * supplyVolt; // convert to voltage value

  // convert the voltage to a relative humidity
  // - the equation is derived from the HIH-4030/31 datasheet
  // - it is not calibrated to your individual sensor
  // Table 2 of the sheet shows the may deviate from this line
  float sensorRH = -12.5+125.0*HIH4030_Value/1023.0;
 //float tmp_compute = 1.0546 - 0.0026 * degreesCelsius;
 //float trueRH = 0.0;
 //if (tmp_compute != 0){
 //   trueRH = sensorRH / tmp_compute; //temperature adjustment
 // }
  return sensorRH;
}

float getTempPCB(int pin){
  //float supplyVolt = 5.0;
  int temp_volt = analogRead(pin);
  //float voltage = temp_volt/1023. * supplyVolt; // convert to voltage value
  float temp = -66.875+218.75*temp_volt/1023.0;
  return temp;
}



float getHumidity(int pin, float degreesCelsius){
  //caculate relative humidity
  float supplyVolt = 5.0;

  // read the value from the sensor:
  int HIH4030_Value = analogRead(pin);
  float voltage = HIH4030_Value/1023. * supplyVolt; // convert to voltage value

  // convert the voltage to a relative humidity
  // - the equation is derived from the HIH-4030/31 datasheet
  // - it is not calibrated to your individual sensor
  // Table 2 of the sheet shows the may deviate from this line
  float sensorRH = 161.0 * voltage / supplyVolt - 25.8;
  float tmp_compute = 1.0546 - 0.0026 * degreesCelsius;
  float trueRH = 0.0;
  if (tmp_compute != 0){
    trueRH = sensorRH / tmp_compute; //temperature adjustment
  }
  return trueRH;
}

float getTemp(int pin){
  float supplyVolt = 5.0;
  int temp_volt = analogRead(pin);
  float voltage = temp_volt/1023. * supplyVolt; // convert to voltage value
  float temp = (voltage - 0.5) * 100;
  return temp;
}

void decodeMessage(String & msg) {

  const char* message = msg.c_str();
  //LD = Led Dome
  if (strncmp(message, "LD:", 3) == 0) {
    sscanf(message, "LD:%u,%u,%u,%u", &color_state_.r, &color_state_.g, &color_state_.b, &color_state_.a);
    msg_type = LD;
    debug_echo(message);
  }
  //BK = Brakes
  else if (strncmp(message, "BK:", 3) == 0){
    int d;
    sscanf(message, "BK:%d", &d);
    msg_type = BK;
    brake_ = (bool)d;
  }
  //EX = ExitRobopad
  else if (strncmp(message, "EX:", 3) == 0){
    msg_type = EX;
    exit_robopad_ = true;    
  }
  //RQ = ReQuest
  else if (strncmp(message, "RQ:", 3) == 0){
    // sscanf(message, "RQ:%s", &data_rq_);
    strncpy(data_rq_, message+3, 8);
    data_rq_[8] = 0;
    msg_type = RQ;
    debug_echo(message);
  }

  else{
    //unknown message, but not much to do about it
    Serial1.write("unknown msg received\n");
  }
}
