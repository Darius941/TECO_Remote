#include "TECO_F.h"

void setup() { 
  pinMode(Green, OUTPUT);
  pinMode(Red, OUTPUT);
  pinMode(back,INPUT_PULLUP);
  Serial.begin(115200);
  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.setTextSize(1);
  display.clearDisplay();
  display.display();
  display.setCursor(0,0);                 
  display.setTextColor(WHITE, BLACK);

  while(!rtc.begin()) {
    display.setCursor(0,0);
    display.print("RTC not found");
    display.display();
    digitalWrite(Red,HIGH);
    delay(300);
    digitalWrite(Red,LOW);    
  }

  //  rtc.adjust(DateTime(2024, 5, 14, 20, 1, 0));      //date, time set

  if (!SD.begin(53)) {        
    display.setCursor(15,0);
    display.println("SD Initialization");
    display.setCursor(8,15);
    display.println("Failed!");
    display.setCursor(2,30);
    display.println("Please Reset Arduino");
    display.display();
    
    for (int i = 0; i < 5; i ++){
      digitalWrite(Red,HIGH);
      delay(300);
      digitalWrite(Red,LOW);
      delay(300);               
    }
  }
  dht.setup(5);
  digitalWrite(Green, HIGH);
}
  

void loop() {
  
  int x = 1, a = 1; 
  int f = 0;            //flashlight brightness level
  int p, v;             // battery % and V
  screen_n = 1; 


while(screen_n == 1){
  screen_1();
  delay(150);

  if(joystick()==1){
    screen_n = 0;
    display.clearDisplay();
    display.setCursor(0,0);
    display.setTextSize(2);
    display.print("Flashlight");
    display.setTextSize(3);
    break;
  }
  if(joystick()==4){
      sendCode();
  }

  if(joystick()== 3){
    display.clearDisplay();
    display.setCursor(0,0);
    display.setTextSize(2);
    display.print("Battery \n Life:");
    screen_n=10;
    break;
  }
  if(joystick()==2){
    screen_n = 2;
    x = 1;
    break;
  }
};

while(screen_n == 0){
  
  analogWrite(f_light, f);
  if(f < 255 && joystick() == 1){
    f=f+15;
    for(int i = 30;i <= 128;i++){
      for(int j = 30; j <= 64; j ++){
        display.drawPixel(i, j, 0);
      }
    }
    display.setCursor(30,30);
    display.print(f);
    display.display();
  }
  if(f > 0 && joystick() == 2){
    f=f-15; 
    for(int i = 30;i <= 128;i++){
      for(int j = 30; j <= 64; j ++){
       display.drawPixel(i, j, 0);
      }
    }
    display.setCursor(30,30);
    display.print(f);
    display.display();
  }
  delay(10);
  
  if(joystick() == 5){
    analogWrite(f_light, 0);
    screen_n = 1;
    break;   
  }
}

if(screen_n == 2){
  screen_2(x);
  delay(200);
}

while(screen_n == 2){            
  
  if(joystick()==1){
    x=1;
    screen_2(x); 
  }
  if(joystick()==2){
    x=2;
    screen_2(x); 
  }
  if(joystick()==5){
    screen_n = 1; 
    break;
  }
  if(joystick()==3){
    if(x==1){
      screen_n = 3; 
      delay(200);
      break;
    }
    if(x==2){
      screen_n = 4;
      delay(200);
      break;
    }
    
  }
}

if(screen_n == 3){
  codeValue = 0;
  codeType = -1;
  address = 0;
  codeLen = 0;
  screen_3();                               
  
  while(1){
    if(joystick()==3){
      sendCode();
      delay(20);
      screen_4();
    }
    if(joystick()==5 || joystick()==2){
      screen_n = 1;
      break;
    }

    if(joystick()==4){
      
      caller("Device name");                  
        
      if(SD.mkdir(out_text) && joystick() != 5){
        
        strcpy(aux, out_text);
        myFile = SD.open(out_text);
        caller("Command name");

        sprintf(file_name, "/%s/%s", aux, out_text);
        if(SD.mkdir(file_name) && joystick() != 5){
          myFile = SD.open(out_text);
          
          sprintf(file_name, "/%s/%s/%sV.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(codeValue);
          myFile.close();
            
          sprintf(file_name, "/%s/%s/%sL.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(codeLen);
          myFile.close();
          
          sprintf(file_name, "/%s/%s/%sT.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(codeType);
          myFile.close();

          sprintf(file_name, "/%s/%s/%sA.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(address);
          myFile.close();
          
          myFile.close();
          myFile.close();
        }
        else{
          Error("Can't open");
        }
        
      }else{
        Error("Can t open");
      }
     
      break;
    }
  }
  
}
/*
Dosar device1:
               Dosar comanda1:
                             Fisier pentru codeValue
                             Fisier pentru codeLen
                             Fisier pentru address
                             Fisier pentru codeType
               Dosar comanda2:
                             Fisier pentru codeValue
                             Fisier pentru codeLen
                             Fisier pentru address
                             Fisier pentru codeType
Dosar device2:
               Dosar comanda3:
                             Fisier pentru codeValue
                             Fisier pentru codeLen
                             Fisier pentru address
                             Fisier pentru codeType
*/

if (screen_n == 4){
  x = 1;
  delay(50);
  root = SD.open("/");
  printDirectory(root);
  myFile.close();
  root.close();
}

while(screen_n == 4){
  delay(30);

  if(x == 1){
    display.clearDisplay();
    display.setCursor(0, 0);
    for(int i = 0; i < 8*x; i++){
      display.println(dev[i].nume_dev);
    }
  }  
  if(x == 2){
    display.clearDisplay();
    display.setCursor(0, 0);
    for(int i = 8; i < 8*x; i++){
      display.println(dev[i].nume_dev);
    }
  }
  if(x == 3){
    display.clearDisplay();
    display.setCursor(0, 0);
    for(int i = 16; i < 8*x; i++){
      display.println(dev[i].nume_dev);
    }
  }
  switch(a){
    case 1:
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 0);
      display.print("---<");
      break;
    case 2: 
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 8);
      display.print("---<");
      break; 
    case 3: 
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 16);
      display.print("---<");
      break;
    case 4: 
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 24);
      display.print("---<");                                           
      break;
    case 5:
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 32);
      display.print("---<");
      break;
    case 6: 
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 40);
      display.print("---<");
      break; 
    case 7: 
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 48);
      display.print("---<");
      break;
    case 8: 
      for(int i = 100; i < 128; i ++){
        for(int j = 0; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 56);
      display.print("---<");
      break;
  }


  if(joystick() == 2 && a < 8 && (x-1)*8+a < file_n){
    a++;
    delay(200);
  }else if(joystick() == 2 && a == 8 && (x-1)*8+a < file_n){
    x++;
    a=1;
    delay(200);
  }
  if(joystick() == 1 && a > 1 && (x-1)*8+a > 1){
    a--;
    delay(200);
  }else if(joystick()==1 && a == 1 && (x-1)*8+a > 1){
    x--;
    delay(200);
    a=8;
  };


  if(joystick() == 5){         
    digitalWrite(Green,LOW);
    delay(1000);
    if(joystick() == 4){
      Error("Deleted");
      SD.rmdir(dev[(x-1)*8+a-1].nume_dev);
    }
    digitalWrite(Green,HIGH);
    myFile.close();
    screen_n = 1;
    break;
  }
  delay(40);
  display.display();
  if(joystick()==3){
   screen_n = 5;
   break;
  }
  
  
}           
             
if(screen_n == 5){
  myFile = SD.open(dev[(x-1)*8+a-1].nume_dev);
  strcpy(aux, dev[(x-1)*8+a-1].nume_dev);
  a = 1;
  x = 1;
  digitalWrite(Green,LOW);
  delay(200);
  digitalWrite(Green,HIGH);
  directory(myFile);
  delay(200);
}
  
while(screen_n == 5){
  
  if(x == 1){
    display.clearDisplay();
    display.setCursor(0,0);
    display.print(">Dev name: ");         
    display.println(aux);
    display.println("+Add command");
    for(int i = 0; i < 6*x; i++){
      display.println(com[i].nume_com);
    }
  }  
  if(x == 2){
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print(">Dev name: ");             
    display.println(aux);
    for(int i = 6; i < 6*x; i++){
      display.println(com[i].nume_com);
    }
  }
  switch(a){
    case 1:
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 8);
      display.print("---<");
    break;
    case 2:
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 16);
      display.print("---<");
      break;
    case 3: 
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 24);
      display.print("---<");
      break; 
    case 4: 
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 32);
      display.print("---<");
      break;
    case 5: 
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 40);
      display.print("---<");                                           
      break;
    case 6:
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 48);
      display.print("---<");
      break;
    case 7: 
      for(int i = 100; i < 128; i ++){
        for(int j = 9; j <= 64; j++){
          display.drawPixel(i,j,0);}}
      display.setCursor(100, 56);
      display.print("---<");
      break; 
  }

  if(joystick() == 2 && a < 7 && (x-1)*7+a < file_n){
    a++;
    delay(200);
  }else if(joystick() == 2 && a == 7 && (x-1)*7+a < file_n){
    x++;
    delay(200);
    a=1;
  }
  if(joystick() == 1 && a > 1 && (x-1)*7+a > 1){
    a--;
    delay(200);
  }else if(joystick()==1 && a == 1 && (x-1)*7+a > 1){
    x--;
    delay(200);
    a=7;
  };
  
  delay(40);
  display.display();
  
  if(joystick() == 3 && a == 1 && x == 1){
    codeValue = 0;
    codeType = -1;
    address = 0;
    codeLen = 0;
    screen_3();
    while(true){
      if(joystick()==3){
        sendCode();
        delay(20);
        screen_4();
      }
      if(joystick()==5){
        screen_n = 5;
        delay(200);
        break;
      }
      if(joystick()==2){
        screen_n = 1;
        break;
      }
      if(joystick()==4){
        
        myFile = SD.open(aux);
          
        caller("Command name");                  //get the command name
        sprintf(file_name, "/%s/%s", aux, out_text);
        if(SD.mkdir(file_name) && joystick() != 5){
          myFile = SD.open(out_text);
          sprintf(file_name, "/%s/%s/%sV.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(codeValue);
          myFile.close();
          Serial.println(codeValue);
          Serial.println(file_name);
          sprintf(file_name, "/%s/%s/%sL.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(codeLen);
          myFile.close();
          Serial.println(codeLen);
          Serial.println(file_name);
          sprintf(file_name, "/%s/%s/%sT.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(codeType);
          myFile.close();
          Serial.println(codeType);
          Serial.println(file_name);
          sprintf(file_name, "/%s/%s/%sA.txt", aux , out_text, out_text);
          myFile = SD.open(file_name, FILE_WRITE);
          myFile.println(address);
          Serial.println(address);
          Serial.println(file_name);

          myFile.close();
          myFile.close();
        }else{
          Error("Can't open");
        }
        screen_n = 1;
        break;
      }     
    }
  }else if(joystick()==3){
    strcpy(out_text, com[(x-1)*7+a-2].nume_com);
    display.clearDisplay();
    display.setCursor(0,0);
    myFile = SD.open(aux);
    display.drawRect(0, 50, 128, 13, 1);
    display.display();
    codeValue = 0;
    codeType = -1;
    address = 0;
    codeLen = 0;
    sprintf(file_name,"%s/%s/%sV.TXT",aux, out_text, out_text);                      
    display.println(file_name); 
    myFile = SD.open(file_name);
    if(myFile){
      while (myFile.available()) {  
        digitalWrite(Green, LOW);
        codeValue = myFile.parseInt();
        Serial.println(myFile.parseInt());
      }
      myFile.close();
    }
    display.print(F("V:"));
    display.println(codeValue);
    display.fillRect(0, 50, 32, 13, 1);
    display.display();

    sprintf(file_name,"%s/%s/%sL.TXT", aux, out_text, out_text); 
    myFile = SD.open(file_name);
    if(myFile){
      while (myFile.available()) {  
        codeLen = myFile.parseInt();
        Serial.println(myFile.parseInt());
      }
      myFile.close();
    }
    display.print(F("L:"));
    display.println(codeLen);
    display.fillRect(0, 50, 64, 13, 1);
    display.display();

    sprintf(file_name,"%s/%s/%sT.TXT", aux, out_text, out_text); 
    myFile = SD.open(file_name);
    if(myFile){
      while (myFile.available()) {                                                                 
        codeType = myFile.parseInt();
        Serial.println(myFile.parseInt());
      }
      myFile.close();
    }  
    display.print(F("T:"));
    display.println(codeType);
    display.fillRect(0, 50, 96, 13, 1);
    display.display();
    
    sprintf(file_name,"%s/%s/%sA.TXT",aux, out_text, out_text); 
    myFile = SD.open(file_name);
    if(myFile){
      while (myFile.available()) {  
        address = myFile.parseInt();
        Serial.println(myFile.parseInt());
      }
      myFile.close();
    }
    myFile.close();                   
    display.print(F("A:"));
    display.println(address);
    display.fillRect(0, 50, 128, 13 , 1);
    display.display();
    digitalWrite(Green, HIGH);
    delay(800);
  }
     

  delay(100);
  if(joystick()==4){        
      sendCode();
  }
  if(joystick() == 5){         
    digitalWrite(Green,LOW);
    delay(1000);
    if(joystick() == 4){
      Error("Deleted");
      strcpy(out_text, com[(x-1)*6+a-2].nume_com);
      sprintf(file_name, "/%s/%s/", aux, com[(x-1)*6+a-2].nume_com);
      root = SD.open(file_name);
      delDir(root);
      root.close();
    }
    digitalWrite(Green,HIGH);
    myFile.close();
    screen_n = 1;
    break;
  }
}                   

while(screen_n == 10){
  if(joystick()== 5){
    screen_n = 1; 
    break;
   
  }
  for(int i = 0; i < 50; i ++){
    for(int j = 40; j < 64; j++){
      display.drawPixel(i, j, 0);
    }
  }

  p = analogRead(A3);
  v = p;
  p = map(p, 610, 870, 0, 100);
  v = map(v, 0,1023,0,500);
  display.setCursor(0,40);
  display.print(p);
  display.print(F("%"));
  display.setCursor(60,40);
  display.print(v);
  display.print(F("V"));
  display.drawPixel(71,53,1);
  display.drawPixel(72,52,1);
  display.display();

  for(int i = 0; i < 25; i++){
    if(joystick()== 5){
      screen_n = 1;
      break;
    }
    delay(200);
  }
}




delay(30);

}
