int winled;
int redpin = 3;
int greenpin = 4;
int bluepin = 5;
int ledpins[] = {redpin, greenpin, bluepin};
int inputpin = 2;
int buzzerpin = 6;
int rgbr = 8;
int rgbg = 9;
int rgbb = 10;
int rgbpins[] = {rgbr, rgbg, rgbb};
int wintime = 3000;
int cycletime = 300;
void setup() {
  randomSeed(analogRead(A0));//Uses random values from air to randomly seed it
  winled = random(0, 3);
  for(int i = 0; i < 3; i++){
    pinMode(ledpins[i], OUTPUT);
    pinMode(rgbpins[i], OUTPUT);
  }
  pinMode(inputpin, INPUT);//Button is pressed
  pinMode(buzzerpin, OUTPUT);//Buzzer
  Serial.begin(9600);
  Serial.println("LED to win: ");
  Serial.println(winled);
  digitalWrite(rgbpins[winled], HIGH);
}

void loop() {
  for(int i = 0; i < 3; i++){
    digitalWrite(ledpins[i], HIGH);//Turn on the current light
    unsigned long startTime = millis();
    while((millis() - startTime) < cycletime){
      if(digitalRead(inputpin) == HIGH){//Button down
        if(i == winled){//Correct
          Serial.println("Correct");
          tone(buzzerpin, 1000, wintime);   
        }
        else{//Incorrect
          Serial.println("Incorrect");
          tone(buzzerpin, 200, wintime);
        }
        delay(wintime);//Let them see their answer
        digitalWrite(ledpins[i], LOW);
        winled = random(0, 3);//Pick a new one to try and time
        Serial.println("LED to win: ");
        Serial.println(winled);
        for(int j = 0; j < 3; j++){
          if(j == winled){
            digitalWrite(rgbpins[j], HIGH);
          }
          else{
            digitalWrite(rgbpins[i], LOW);
          }
        }
        return;
      }
    }              
    digitalWrite(ledpins[i], LOW);//Turn off the current light
  }
}
