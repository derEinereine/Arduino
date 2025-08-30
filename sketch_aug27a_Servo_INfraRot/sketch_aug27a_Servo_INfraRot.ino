
#include <Servo.h>
#include <IRremote.h>

#define IR_RECEIVE_PIN 11   // Signalpin vom VS1838B
#define KEY_RIGHT 0xBC43FF00
#define KEY_LEFT 0xBF40FF00
#define KEY_QUITER 0xEA15FF00
#define KEY_LOUDER 0xF609FF00
Servo myservo;  // create servo object to control a servo
// twelve servo objects can be created on most boards

int pos = 0;    // variable to store the servo position

void setup() {
   Serial.begin(9600);
  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK); 
  Serial.println("IR Receiver bereit. Drücke eine Taste auf der Fernbedienung...");
 
  myservo.attach(24);  // attaches the servo on pin 9 to the servo object
}

void loop() {
   // Prüfen ob ein Signal empfangen wurde
  if (IrReceiver.decode()) {
    // Den empfangenen Code ausgeben
    Serial.print("Empfangenes Signal: 0x");
    Serial.println(IrReceiver.decodedIRData.decodedRawData, HEX);

    // Decoder zurücksetzen für das nächste Signal
    IrReceiver.resume();
  }
 
 if(IrReceiver.decodedIRData.decodedRawData == KEY_RIGHT){
  if(pos<170){
    pos=pos+10;
    IrReceiver.decodedIRData.decodedRawData = 0x0;
  }

  myservo.write(pos);
 }
 if(IrReceiver.decodedIRData.decodedRawData == KEY_LEFT){
   if(pos>10){
    pos=pos-10;
     IrReceiver.decodedIRData.decodedRawData = 0x0;
  }
  myservo.write(pos);
 }

  if(IrReceiver.decodedIRData.decodedRawData == KEY_LOUDER){
  if(pos<180){
    pos=pos+1;
 
  }

  myservo.write(pos);
 }
 if(IrReceiver.decodedIRData.decodedRawData == KEY_QUITER){
   if(pos>0){
    pos=pos-1;
  
  }
  myservo.write(pos);
 }
 //13:12 27.08.2025
 /*
  for (pos = 0; pos <= 180; pos += 1) { // goes from 0 degrees to 180 degrees
    // in steps of 1 degree
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(15);                       // waits 15ms for the servo to reach the position
  }
  for (pos = 180; pos >= 0; pos -= 1) { // goes from 180 degrees to 0 degrees
    myservo.write(pos);              // tell servo to go to position in variable 'pos'
    delay(15);                       // waits 15ms for the servo to reach the position
  }
  */
}