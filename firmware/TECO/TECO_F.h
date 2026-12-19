#include <Adafruit_SSD1306.h>     //for OLED ; version 2.5.7
#include <Wire.h>                 //for OLED, for RTC module
#include <RTClib.h>               //for RTC module; version 1.12.5
#include <DHT.h>                  //for temp and hum sensor
#include "TECO_I.h"
#include <SD.h>                   //for SD; version 1.2.4
#include <SPI.h>                  //for SD 
#include <IRremote.h>             //for receiving and sending IR; version 2.8.0


Adafruit_SSD1306 display(128, 64, &Wire);                 

DHT dht;
int hum;
int temp;

RTC_DS1307 rtc;

char daysOfTheWeek[7][12] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"}; 


int screen_n;         //screen number

int file_n;

File myFile;
File root;            //used to navigate trough SD
File dir;

#define f_light 4     //flashlight pin

#define Green 8       //Green led pin
#define Red 7         //Red led pin

#define back 6        //back button pin

struct device{        //used to remember device names
  char nume_dev[15];
}dev[32];

struct command{       //used to remember commands names
  char nume_com[15];  
}com[12];

char abc[39] = "_ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";         //used to get text for device names

char out_text[14];
char aux[14];
char file_name[28];                                             //used to get text for device names

                                        //send pin 9              
int IR_RECEIVE_PIN = 2;                 //ir Receiver Pin                
IRrecv IrReceiver(IR_RECEIVE_PIN);            //initialize IR receiver
IRsend IrSender;                              //initialize IR sender


int codeType = -1; // The type of code
uint32_t codeValue; // The code value if not raw
uint16_t address; // The add  ress value if not raw
unsigned int rawCodes[RAW_BUFFER_LENGTH]; // The durations if raw
uint8_t codeLen; // The length of the code
int toggle = 0; // The RC5/6 toggle state


void calibrate(){                           //used to get info for humidity and temperature
  delay(60);
  hum = dht.getHumidity();
  temp = dht.getTemperature();  
}

int joystick(){                 //used to read inputs from joystick
  int x = 0;
  int up_down;                  //joystick inputs up & down
  int left_right;               //joystick inputs left & right
  up_down = analogRead(A0);
  left_right = analogRead(A1);
  if(up_down > 920){
      x = 1;                    //up    1
  }else if(up_down < 100){
      x = 2;                    //down  2
  }
  if(left_right > 920){
      x = 3;                    //right 3
  }else if(left_right < 100){
      x = 4;                    //left  4
  }
  if(digitalRead(back)==LOW){
      x = 5;                    //back  5
  }
  return x; 
}

void caller(char Type[13]){                //used to get text
  int k=0;
  display.clearDisplay();
  display.setCursor(0,0);
  display.print(Type);
  memset(out_text,0, sizeof out_text);
  delay(500);
  for(int i = 0; i < 12; i++){  
    while(true){
      display.setCursor(7*i,30);
      if(joystick() == 1 && k < 36){
        k++;
        delay(70);
      }else if(joystick() == 2 && k > 0){
        k--;
        delay(70);
      }     
      display.print(abc[k]);
      display.display(); 
      digitalWrite(Green, LOW);
      delay(30);      
      digitalWrite(Green, HIGH);
      delay(30);
      if(joystick() == 3 || joystick() == 4 || joystick()==5){
        display.display();
        delay(200);
        break;     
      }
    }
    
    if(joystick() == 4){
        break;
    }
    if(joystick() == 5){
      memset(out_text, 0, sizeof out_text);
      break;
    }
    out_text[i] = abc[k];
  }
}

void storeCode() {
    codeType = IrReceiver.results.decode_type;
    address = IrReceiver.results.address;

    if (codeType == UNKNOWN) {
        Serial.println("Received unknown code, saving as raw");
        codeLen = IrReceiver.results.rawlen - 1;
         for (int i = 1; i <= codeLen; i++) {
            if (i % 2) {
                rawCodes[i - 1] = IrReceiver.results.rawbuf[i] * MICROS_PER_TICK - MARK_EXCESS_MICROS;
                Serial.print(" m");
            } else {
                rawCodes[i - 1] = IrReceiver.results.rawbuf[i] * MICROS_PER_TICK + MARK_EXCESS_MICROS;
                Serial.print(" s");
            }
            Serial.print(rawCodes[i - 1], DEC);
        }
        Serial.println();
    } else {
        IrReceiver.printResultShort(&Serial);
        Serial.println();
        codeValue = IrReceiver.results.value;
        codeLen = IrReceiver.results.bits;
    }
}

void sendCode() {
  display.clearDisplay();
  display.drawBitmap(40,5,Sending,48,52,1);
  display.display();
    if (codeType == NEC) {
        IrSender.sendNEC(codeValue, codeLen);
        Serial.print("Sent NEC ");
        Serial.println(codeValue, HEX);
    } else if (codeType == NEC_STANDARD) {
        IrSender.sendNECStandard(address, codeValue);
        Serial.print("Sent NEC_STANDARD address=0x");
        Serial.print(address, HEX);
        Serial.print(", command=0x");
        Serial.println(codeValue, HEX);
    } else if (codeType == SONY) {
        IrSender.sendSony(codeValue, codeLen);
        Serial.print("Sent Sony ");
        Serial.println(codeValue, HEX);
    } else if (codeType == PANASONIC) {
        IrSender.sendPanasonic(codeValue, codeLen);
        Serial.print("Sent Panasonic");
        Serial.println(codeValue, HEX);
    } else if (codeType == JVC) {
        IrSender.sendJVC(codeValue, codeLen, false);
        Serial.print("Sent JVC");
        Serial.println(codeValue, HEX);
    } else if (codeType == RC5 || codeType == RC6) {
        if (1) {
            toggle = 1 - toggle;
        }
        codeValue = codeValue & ~(1 << (codeLen - 1));
        codeValue = codeValue | (toggle << (codeLen - 1));
        if (codeType == RC5) {
            Serial.print("Sent RC5 ");
            Serial.println(codeValue, HEX);
            IrSender.sendRC5(codeValue, codeLen);
        } else {
            IrSender.sendRC6(codeValue, codeLen);
            Serial.print("Sent RC6 ");
            Serial.println(codeValue, HEX);
        }
    } else if (codeType == UNKNOWN) {
        // Assume 38 KHz
        IrSender.sendRaw(rawCodes, codeLen, 38);
        Serial.println("Sent raw");
    }
}

void printDirectory(File dir) {
  int a = -1;
  file_n = -1;
  for(int i = 0; i < 32; i++){
    memset(dev[i].nume_dev,0, sizeof dev[i].nume_dev);
  }
  dir.openNextFile();
  while (true) {
    a++;
    file_n++;
    File entry =  dir.openNextFile();
    if (! entry) {
      break;
    }
    strcpy(dev[a].nume_dev, entry.name());
    entry.close();
  }
}

void directory(File dir) {
  int a = -1;
  file_n = 0;
  for(int i = 0; i < 12; i++){
    memset(com[i].nume_com,0, sizeof com[i].nume_com);
  }
  while (true) {
    a++;
    file_n++;
    File entry =  dir.openNextFile();
    if (! entry) {
      break;
    }
    strcpy(com[a].nume_com, entry.name());
    entry.close();
  }
}

void delDir(File dir){
  while (true) {
    File entry =  dir.openNextFile();
    if (! entry) {
      // no more files
      sprintf(file_name,"%s/%s", aux, out_text); 
      SD.rmdir(file_name);
      Serial.println(file_name);
      dir.close();
      break;
    }  
    sprintf(file_name,"%s/%s/%s", aux, out_text, entry.name());
    SD.remove(file_name);
    entry.close();
  } 
}

void screen_1(){
    int c;
    DateTime now = rtc.now();
    calibrate();
    display.clearDisplay();
    display.setTextSize(1);
    display.drawFastHLine(0, 19, 55, 1);
    display.drawFastVLine(55, 0, 19,1);
    display.setCursor(0,0);
    display.print(F("Temp: "));
    display.print(temp);
    display.print("C"); 
    display.setCursor(0,10);
    display.print(F("Umid: "));
    display.print(hum);
    display.print(F("%"));

    display.setCursor(60, 0);
    display.print(F("Buna"));
    display.setCursor(60, 10);
    c = now.hour();
    if(c >= 19 || c < 4){
      display.print(F("seara!"));
    }else if(c >= 4 && c < 9 ){
      display.print(F("dimineata!"));
    }else{
      display.print(F("ziua!"));
    }
    display.setCursor(20,25);
    display.print(now.day(), DEC);
    display.print('/');
    display.print(now.month(), DEC);
    display.print('/');
    display.print(now.year(), DEC);
    display.print(" (");
    display.print(daysOfTheWeek[now.dayOfTheWeek()]);
    display.print(") ");
    display.setCursor(35,40);
    display.setTextSize(2);
    display.print(now.hour(), DEC);
    display.print(':');
    display.print(now.minute(), DEC);
    display.setTextSize(2);
    display.display();
}

void screen_2(int s){
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(0,0);
  display.print(F("IR Remote"));
  display.drawFastHLine(0,18,128,1);
  display.setTextSize(1);
  if(s == 1){
    display.setCursor(10,25);
    display.print(F("-> Read"));
    display.setCursor(0,50);
    display.print(F("Transmit"));
  }else if(s == 2){
    display.setCursor(0,25);
    display.print(F("Read"));
    display.setCursor(10,50);
    display.print(F("-> Transmit"));
  }
  display.display();
}
void screen_4(){
  if(codeValue != 0){
    display.clearDisplay();
    display.setCursor(0,0);
    display.print(F("IR Signal:"));
    display.drawFastHLine(0,10,128,1);
    display.setCursor(0,12);
    display.print(F("V:"));
    display.println(codeValue);
    display.print(F("L:"));
    display.println(codeLen);
    display.print(F("T:"));    
    display.println(codeType);
    display.print(F("A:"));
    display.println(address);
    display.drawBitmap(58,40,Sqre,12,12,1);
    display.setCursor(7,44);
    display.print("Save");
    display.setCursor(47,55);
    display.print("Cancel");
    display.setCursor(87,44);
    display.print("Play");
    display.display();
  }
}
void screen_3(){
  display.clearDisplay();
  IrReceiver.enableIRIn();
  display.drawBitmap(40,5,Receiving,48,52,1);
  display.setCursor(0,0);
  display.print(F("Reading"));
  display.display();
  IrReceiver.resume(); 
  do{
    if (IrReceiver.decode()) {
      storeCode();
      
    }
    if(joystick() == 5){
      break;
    }
    delay(2);
  }while(codeValue == 0);
  screen_4();
}

void Error(char M[10]){
  display.clearDisplay();
  display.setCursor(0,0);
  display.println(F("Error message:"));
  display.print(M);
  display.display();
  digitalWrite(Red, HIGH);
  delay(300);
  digitalWrite(Red, LOW);
  delay(300);
}


