const int rpin = 3;
const int ypin = 5;
const int gpin = 10;
const int bpin = 13;
const int editingled = 6;
const int modeport = 7;
const int buttonpins[] = {rpin, ypin, gpin, bpin, modeport};
const int buzzerpin = 8;
int pass[4] = {0, 1, 2, 3};
int ans[4] = {};
int pos = 0;
bool pressing = false;
bool editing = false;
void setup() {
  // put your setup code here, to run once:
  for(int i = 0; i < 4; i++){
    pinMode(buttonpins[i], OUTPUT);
    digitalWrite(buttonpins[i], HIGH);
    pinMode(buttonpins[i] - 1, INPUT);
  }
  pinMode(modeport, INPUT);
  pinMode(editingled, OUTPUT);
  pinMode(buzzerpin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  bool onedown = false;
  for(int i = 0; i < 5; i++){
    int theport = buttonpins[i];
    if(i != 4) theport--;
    if(digitalRead(theport) == HIGH){//Corresponding sensor pin notices button is pressed? 
      if(pressing == false){
        Serial.println("Press");   
        if(i != 4){//Logic for the 4 rgb buttons
          if(editing == true){
            pass[pos] = i;
          }
          else{
            ans[pos] = i;
          }
          pos++;
          if(pos == 4){
            pos = 0;
            if(!editing){
              bool correct = true;
              for(int x = 0; x < 4; x++){
                if(ans[x] != pass[x]){
                  correct = false;
                  break;
                }
              }
              if(correct){
                Serial.println("Correct");
                tone(buzzerpin, 1000, 1000);
              }
              else{
                Serial.println("Incorrect");
                tone(buzzerpin, 200, 1000);
              }
            }
          }
        }
        else{
          pos = 0;
          if(editing == true){
            Serial.println("Editing off");
            editing = false;
            digitalWrite(editingled, LOW);
          }
          else{
            Serial.println("Editing on");
            editing = true;
            digitalWrite(editingled, HIGH);
          }
        }   
      }
      onedown = true;
      pressing = true;
    }
  }
  if(onedown == false){
    if(pressing == true){
      Serial.println("Release");
    }
    pressing = false;
  }
}
