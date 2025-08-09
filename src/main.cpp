#include <Arduino.h>

int64_t time;
int j = 250;

// put function declarations here:
void LedAn();
void LedAus();

void setup() {
    Serial.begin(115200);
    pinMode(2, INPUT);
    pinMode(3, INPUT);
    pinMode(4, INPUT);
    pinMode(5, INPUT_PULLUP);
    pinMode(9, OUTPUT);

  // put your setup code here, to run once:

  //int result = myFunction(2, 3);
}

void loop() {
  delay(100);
  if (time > 1){
  time --;
  }
  // put your main code here, to run repeatedly:

  if (digitalRead(2)){     // Bewegungsmelder Reserve
  //  LedAn();
  //  Serial.println("In2");
  }
  if (digitalRead(3)){     // Bewegungsmelder nahe Treppe optional
    LedAn();
    if (time == 0)
      Serial.println("In3");
  }
  if (digitalRead(4)){      // Bewgungsmelder Raum mitte
    LedAn();
    if (time == 0)
      Serial.println("In4");
  }
  if (digitalRead(5) == 0){
    LedAn();
    if (time < 505 and (j>50 or j< 1)){
      time = 70000;
      Serial.println("test");
    }
    if (time > 500 and time < 69980){
      j=50;
      Serial.println("test2");
      time = 1;
    }
    if (time == 0)
      Serial.println("In5");
  }
  if (time % 10 == 0 && time !=0){
    int time_p = (int)(time / 10);
    Serial.print(time_p);
    Serial.print(" "); 
  }
    if (time == 1){
    LedAus();
    }
}

void LedAn() {
    if (time < 400){Serial.println("An");}
    
    if (time < 490){
      time = 500;
      while(j < 250){
        j++;
        delay(5);
        analogWrite(9,j);
      }
    }
    digitalWrite(9, 1);
}

void LedAus() {
    if (j == 0){
      time = 0;
      digitalWrite(9,0);
      Serial.println("Aus");
    }else{
      analogWrite(9,j);
      Serial.print(j);
      Serial.print("_");
      j--;
    }
}