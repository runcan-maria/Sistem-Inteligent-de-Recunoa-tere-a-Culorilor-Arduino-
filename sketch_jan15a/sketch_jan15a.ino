#include <Wire.h>
#include "Adafruit_TCS34725.h"
#include "Arduino.h"
#include "SoftwareSerial.h"
#include "DFRobotDFPlayerMini.h"

SoftwareSerial mySoftwareSerial(10, 11);  // RX, TX
DFRobotDFPlayerMini myDFPlayer;
void printDetail(uint8_t type, int value);

Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_614MS, TCS34725_GAIN_1X);
#include "ColorConverterLib.h"
int val = 0;
const int trigPin = 7;
const int echoPin = 8;
const int colorPin = 2;
const int lightLevelPin = A0;
void setup() {
  mySoftwareSerial.begin(9600);
  Serial.begin(115200);
  if (tcs.begin()) {
    Serial.println("Found TCS34725 sensor");
  } else {
    Serial.println("No TCS34725 found ... check your connections");
    while (1)
      ; 
  }
  pinMode(colorPin, INPUT);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println();
  Serial.println(F("DFRobot DFPlayer Mini Demo"));
  Serial.println(F("Initializing DFPlayer ... (May take 3~5 seconds)"));

  if (!myDFPlayer.begin(mySoftwareSerial)) {  
    Serial.println(F("Unable to begin:"));
    Serial.println(F("1.Please recheck the connection!"));
    Serial.println(F("2.Please insert the SD card!"));
    while (true)
      ;
  }
  Serial.println(F("DFPlayer Mini online."));

  myDFPlayer.volume(15);  //From 0 to 30
  myDFPlayer.play(2);     
}

long microsecondsToCentimeters(long microseconds) {
  return microseconds / 29 / 2;
}

String getColorFromHSV(int hue, int saturation, int brightness, uint16_t lux, int c) {
  String color;

  if ((brightness < 15) || (brightness < 33 && saturation < 10) || lux < 10 || c < 30) {
    color = "Black";
  }
  else if ((brightness > 90 && saturation < 20) ) {
    color = "White";
  } else if (brightness < 58 && ((saturation < 15 && brightness > 20) || (brightness < 58 && saturation < 12))) {
    color = "Gray";
  }
  else {
    switch (hue) {
      case 0 ... 9:
        color = "Red";
        break;
      case 10 ... 30:
        color = "Orange";
        break;
      case 31 ... 66:
        color = "Yellow";
        break;
      case 67 ... 139:
        color = "Green";
        break;
      case 140 ... 166:
        color = "Cyan";
        break;
      case 167 ... 239:
        color = "Blue";
        break;
      case 240 ... 339:
        color = "Purple";
        break;
      case 340 ... 359:
        color = "Red";
      default:
        color = "Unknown";
        break;
    }
  }

  return color;
}
String getPlay(String color, int cm, int light){
  String play;
  if(cm<2){
    play = "TooClose";
  }
  else if(cm>13){
    play = "TooFar";
  }
  else if(light>300){
    play = "StrongLight";
  }
  else if(light<10){
    play = "DimLight";
  }
  else play = color;
  return play;
}

void playSound(String play) {
    if (play == "Black") {
        myDFPlayer.play(12);
        delay(3000);
    } else if (play == "White") {
        myDFPlayer.play(13);
        delay(3000);
    } else if (play == "Gray") {
        myDFPlayer.play(14);
        delay(3000);
    } else if (play == "Red") {
        myDFPlayer.play(7);
        delay(3000);
    } else if (play == "Orange") {
        myDFPlayer.play(8);
        delay(3000);
    } else if (play == "Yellow") {
        myDFPlayer.play(16);
        delay(3000);
    } else if (play == "Green") {
        myDFPlayer.play(9);
        delay(3000);
    } else if (play == "Cyan") {
        myDFPlayer.play(10);
        delay(3000);
    } else if (play == "Blue") {
        myDFPlayer.play(15);
        delay(3000);
    } else if (play == "Purple") {
        myDFPlayer.play(11);
        delay(3000);
    } else if (play == "Unknown") {
        myDFPlayer.play(3);
        delay(3000);
    }
    else if (play == "TooFar") {
        myDFPlayer.play(5);
        delay(3000);
    } else if (play == "TooClose") {
        myDFPlayer.play(4);
        delay(3000);
    } else if (play == "DimLight") {
        myDFPlayer.play(1);
        delay(3000);
    } else if (play == "StrongLight") {
        myDFPlayer.play(6);
        delay(3000);
    }
}

String currentPlay;
String play;
int iterations = 0;
String color;
void loop() {

  uint16_t r, g, b, c;
  long duration, cm;
  int light = analogRead(lightLevelPin);
  tcs.getRawData(&r, &g, &b, &c);
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  cm = microsecondsToCentimeters(duration);
  float sum = c;
  float red = r / sum;
  float green = g / sum;
  float blue = b / sum;
  red = red * 256;
  green = green * 256;
  blue = blue * 256;
  uint16_t colorTemp = tcs.calculateColorTemperature(r, g, b);
  uint16_t lux = tcs.calculateLux(r, g, b);
  double hue, saturation, lighting, value;

  ColorConverter::RgbToHsl(red, green, blue, hue, saturation, lighting);

  hue = hue * 360;
  saturation = saturation * 100;
  lighting = lighting * 100;

  if (lux && cm >= 2 && cm <= 15 && light >= 30) { 
    color = getColorFromHSV(hue, saturation, lighting, lux, c);
  } else {
    if (cm < 2 || cm > 13) Serial.println("Distance error");
    if (light < 0) Serial.println("Light error");
    if (c < 50) Serial.println("c error");
  }
      Serial.print("R: ");
      Serial.print(red);
      Serial.print(" ");
      Serial.print("G: ");
      Serial.print(green);
      Serial.print(" ");
      Serial.print("B: ");
      Serial.print(blue);
      Serial.print(" ");
      Serial.print("C: ");
      Serial.print(c);
      Serial.println(" ");
      Serial.print("Color Temp: ");
      Serial.print(colorTemp, DEC);
      Serial.print(" K - ");
      Serial.print("Lux: ");
      Serial.println(lux, DEC);
      Serial.print("Hue: ");
      Serial.print(hue, DEC);
      Serial.print("Color: " + color);
      Serial.print(" Saturation: ");
      Serial.print(saturation, DEC);
      Serial.print(" Lighting: ");
      Serial.print(lighting, DEC);
      Serial.print("\n");
  String currentPlay = getPlay(color,cm,light);
  if(currentPlay == play){
    iterations ++;
  }
  else {
    play = currentPlay;
    iterations = 0;
  }
  if(iterations == 2){
      playSound(play);
  }
  
  delay(500);
}