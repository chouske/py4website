const int photopin = A5; 
const int ledpin = 6; //Must be a ~ one
const int buttonpin = 11;
const int buzzerpin = 12;
int brightness = 0;
unsigned long lastpress;
unsigned long lastupdate;
int firstdigit;
int seconddigit;
bool playing = false;
int firstctr = 0;
int secondctr = 0;
void setup() {
  pinMode(ledpin, OUTPUT);
  pinMode(buttonpin, INPUT);
  Serial.begin(9600);
}

void loop() {
    int currentReading = analogRead(A5);
    if(!playing && (digitalRead(11) == HIGH)){
      lastpress = millis();
      lastupdate = lastpress;
      firstdigit = lastpress/10000;//How many "tens" of seconds
      seconddigit = (lastpress%10000)/1000;//"How many "ones" of seconds
      Serial.println("First digit:");
      Serial.println(firstdigit);
      Serial.println("Second digit:");
      Serial.println(seconddigit);
      firstctr = 0;
      secondctr = 0;
      playing = true;
    }
    if(currentReading <= 10){
      if(brightness < 255){
        brightness++;
      }
    }
    else{
      if(brightness > 0){
        brightness--;
      }
    }
    if(playing){
      unsigned long elapsed = millis() - lastupdate;
      if((firstctr == firstdigit) && (secondctr == seconddigit)){
        playing = false;
      }
      else if(elapsed > 1000){
        if(firstctr < firstdigit){
          tone(buzzerpin, 750, 500);
          firstctr++;
        }
        else{
          tone(buzzerpin, 1500, 500);
          secondctr++;
        }
        lastupdate = millis();
      }
    }
    analogWrite(ledpin, brightness);
    delay(20);
}
