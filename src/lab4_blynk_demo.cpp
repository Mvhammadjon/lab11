
#include <Arduino.h>


/* Fill-in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID "TMPL6LsMnDk70"
#define BLYNK_TEMPLATE_NAME "lab11"
#define BLYNK_AUTH_TOKEN "R833hD1tRj0bqGXUCplEVbRAGpfyedf4"

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial

#include <WiFi.h>
// #include <WiFiClient.h>
#include <WiFiClientSecure.h>
// #include <BlynkSimpleEsp32.h>
#include <BlynkSimpleEsp32_SSL.h>

#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <ESP32Servo.h>

Servo myServo;
BlynkTimer timer;
//----------------------------------------------
// GLOBAL VARIABLES and CONSTANTS
// your code here
const int RED_PIN = 26;
const int GREEN_PIN = 27;
const int BLUE_PIN = 14;
const int YELLOW_PIN = 12;
const int BUTTON_PIN = 25;
const int buzzerPin = 32;
const int servoPin = 5;
// LCD Configuration
hd44780_I2Cexp lcd;  // Auto-detect I2C address
const int LCD_COLS = 16;
const int LCD_ROWS = 2;
const int lightSensorPin = 33; // GPIO pin for light sensor

// Your WiFi credentials.
// Set password to "" for open networks.
char ssid[] = "Wokwi-GUEST";
char pass[] = "";
// char ssid[] = "MaxPC";
// char pass[] = "polito2025";


int prevState = 0;
int currState = 0;
long lastChangeTime = 0;

//----------------------------------------------
// FUNCTIONS
BLYNK_WRITE(V1)
{   
  int value = param.asInt(); // Get value as integer
  digitalWrite(RED_PIN, value);
}


BLYNK_WRITE(V2)
{   
  int value = param.asInt(); // Get value as integer
  digitalWrite(GREEN_PIN, value);
}

BLYNK_WRITE(V3)

{   
  int value = param.asInt(); // Get value as integer
  if (value == 1) {
    tone(buzzerPin, 1000); // Play tone at 1000 Hz
  } else {
    noTone(buzzerPin); // Stop the tone
  }
}

BLYNK_WRITE(V5)
{   
  int value = param.asInt(); // Get value as integer
  digitalWrite(BLUE_PIN, value);
}

BLYNK_WRITE(V6)
{   
  int value = param.asInt(); // Get value as integer
  digitalWrite(YELLOW_PIN, value);
}

BLYNK_WRITE(V8) {
  int angle = constrain(param.asInt(), 0, 180);
  myServo.write(angle);
}

// Light sensor: read GPIO 33 and push raw ADC (0–4095) to V9
void sendLightSensorData() {
  int rawAdc = analogRead(lightSensorPin);
  Blynk.virtualWrite(V9, rawAdc);
  Serial.print("Light Sensor Raw ADC: ");
  Serial.println(rawAdc);
}



void checkPin()
{
  // Invert state, since button is "Active LOW"
  int state = digitalRead(BUTTON_PIN);

  // Debounce mechanism
  long t = millis();

  if (t - lastChangeTime > 50) {
    if (state != prevState) {

      Blynk.virtualWrite(V4, state);
      lastChangeTime = t;

      Serial.print("Button state changed to: ");
      Serial.println(state);
    }
  }
  prevState = state;
}


//----------------------------------------------
// SETUP FUNCTION
void setup(void) 
{
    // Serial setup
    Serial.begin(115200);
    delay(1000);
    Serial.println("Starting setup...");

    // led setup
    pinMode(RED_PIN, OUTPUT);
    pinMode(GREEN_PIN, OUTPUT);
    pinMode(BLUE_PIN, OUTPUT);
    pinMode(YELLOW_PIN, OUTPUT);

    pinMode(25, INPUT); // Button pin
    pinMode(BUTTON_PIN, INPUT); // Button pin with pull-up resistor
    pinMode(buzzerPin, OUTPUT); // Buzzer pin

    // Initialize LCD
    int status = lcd.begin(LCD_COLS, LCD_ROWS);
    if (status) {
        Serial.println("LCD initialization failed!");
        Serial.print("Status code: ");
        Serial.println(status);
        hd44780::fatalError(status);
    }
  
    Serial.println("LCD initialized successfully!");

    // Clear LCD and display initial message
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Initializing...");
    delay(1000);

    ESP32PWM::allocateTimer(0);
    myServo.setPeriodHertz(50);
    myServo.attach(servoPin, 500, 2400);

    timer.setInterval(5000L, sendLightSensorData);

    // Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);  
    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass, "sgp1.blynk.cloud", 443);
}


//----------------------------------------------
// LOOP FUNCTION
void loop(void) 
{
    Blynk.run();

    checkPin();

    timer.run(); // Run the timer to send light sensor data every 5 seconds 

    
}



