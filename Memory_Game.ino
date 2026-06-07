int signalRedPin = 9;
int signalYellowPin = 10;
int signalGreenPin = 11;

int ledRedPin = 4;
int ledYellowPin = 5;
int ledGreenPin = 6;
int signalArray[5];

String buttonPressed = "nonDefined";

void setup()
{
  pinMode(signalRedPin, INPUT);
  pinMode(signalYellowPin, INPUT);
  pinMode(signalGreenPin, INPUT);
  pinMode(ledRedPin, OUTPUT);
  pinMode(ledYellowPin, OUTPUT);
  pinMode(ledGreenPin, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  NextRound();
  
}
void NextRound()
{
  for(int i = 0; i < 5; i++)
  {
    signalArray[i] = random(1, 4);
    NextLightUp(signalArray[i]);
    delay(3000);
    digitalWrite(ledRedPin, LOW);
    digitalWrite(ledYellowPin, LOW);
    digitalWrite(ledGreenPin, LOW);
    delay(1500);
  }
  PlayerPlays();
}
void NextLightUp(int i)
{
  if(i == 1){
	 digitalWrite(ledRedPin, HIGH);
  }
  else{
     digitalWrite(ledRedPin, LOW);
  }
  if(i == 2){
	 digitalWrite(ledYellowPin, HIGH);
  }
  else{
     digitalWrite(ledYellowPin, LOW);
  }
  if(i == 3){
	 digitalWrite(ledGreenPin, HIGH);
  }
  else{
     digitalWrite(ledGreenPin, LOW);
  }
}
void PlayerPlays()
{
  bool hasWon = false;
  int signalRedState = digitalRead(signalRedPin);
  int signalYellowState = digitalRead(signalYellowPin);
  int signalGreenState = digitalRead(signalGreenPin);
  for(int i = 0; i < 5; i++)
  {
    String chosenColor = ButtonPressed();
 	String correctColor = "nonDefined";
    if(signalArray[i] == 1) correctColor = "red";
    if(signalArray[i] == 2) correctColor = "yellow";
    if(signalArray[i] == 3) correctColor = "green";
    buttonPressed = "nonDefined";
    digitalWrite(ledRedPin, LOW);
  	digitalWrite(ledYellowPin, LOW);
  	digitalWrite(ledGreenPin, LOW);
    if(chosenColor != correctColor) break;
    if(i == 4) hasWon = true;
    delay(2000);
  }
  if(hasWon){
  	Winning();
  }
}
String ButtonPressed()
{
  while(buttonPressed == "nonDefined"){
  	int signalRedState = digitalRead(signalRedPin);
  	int signalYellowState = digitalRead(signalYellowPin);
  	int signalGreenState = digitalRead(signalGreenPin);
  
  	if(signalRedState == HIGH){
  		buttonPressed = "red";
		digitalWrite(ledRedPin, HIGH);
  	}
  	else{
    	digitalWrite(ledRedPin, LOW);
  	}
  	if(signalYellowState == HIGH){
    	buttonPressed = "yellow";
		digitalWrite(ledYellowPin, HIGH);
  	}
  	else{
    	digitalWrite(ledYellowPin, LOW);
  	}
  	if(signalGreenState == HIGH){
    buttonPressed = "green";
		digitalWrite(ledGreenPin, HIGH);
  	}
  	else{
    	digitalWrite(ledGreenPin, LOW);
  	}
  }
  return buttonPressed;
}
void Winning()
{
  for(int i = 0; i < 100; i++){
  	digitalWrite(ledRedPin, HIGH);
    delay(50);
    digitalWrite(ledRedPin, LOW);
  	digitalWrite(ledYellowPin, HIGH);
    delay(50);
    digitalWrite(ledYellowPin, LOW);
  	digitalWrite(ledGreenPin, HIGH);
    delay(50);
    digitalWrite(ledGreenPin, LOW);
  }
  delay(100);
}