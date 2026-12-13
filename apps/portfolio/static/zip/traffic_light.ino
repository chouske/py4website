const int red = 2;
const int green = 3;
const int blue = 4;
const int rgb[] = {red, green, blue};
const int pos1 = 5; //pin
const int pos2 = 6;
const int pos3 = 7;
const int spots[] = {pos3, pos2, pos1};
const int buttonpin = 11;
const uint8_t lightcolors[3][3] = {{HIGH, LOW, LOW}, {HIGH, HIGH, LOW}, {LOW, HIGH, LOW}};//red, yellow, green
int curpos = pos3;
int lightstate = 2; //0 = red, 1 = yellow, 2 = green
int thedelay = 500;
bool pressing = false;
unsigned long lastupdate = 0;
void updatelight(){
  for(int i = 0; i < 3; i++){
    digitalWrite(rgb[i], lightcolors[lightstate][i]);
  }
}
void setup() {
  for(int i = 0; i < 3; i++){
    pinMode(rgb[i], OUTPUT);
    pinMode(spots[i], OUTPUT);
  }
  pinMode(buttonpin, INPUT);
  digitalWrite(curpos, HIGH);
  updatelight();
  Serial.begin(9600);
}

void loop() {
    if(!pressing && (digitalRead(buttonpin) == HIGH)){
      pressing = true;
      Serial.println("Button press");
      if(--lightstate == -1){
        lightstate = 2;
      }
      updatelight();
      if(lightstate == 2){
        thedelay = 500;
      }
      else if(lightstate == 1){
        thedelay = 1000;
      }
      else{
        thedelay = 99999999;
      }
    }
    else if(digitalRead(buttonpin) == LOW){
      pressing = false;
    }
    unsigned long curtime = millis();
    if((curtime - lastupdate) > thedelay){
      lastupdate = curtime;
      digitalWrite(curpos, LOW);
      if(--curpos == (pos1 - 1)){
        curpos = pos3;
      }
      digitalWrite(curpos, HIGH);
    }
}
