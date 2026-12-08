#define trigPinStart 9 // define TrigPin
#define echoPinStart 8 // define EchoPin.
#define trigPinEnd 4 // define TrigPin
#define echoPinEnd 3// define EchoPin.
#define lightsPin 11
#define invertedLightsPin 12 // Use this Pin for low-level trigger relay
#define MAX_DISTANCE 200 // Maximum sensor distance is rated at 400-500cm.
#define  multiCarPin 6   // To enable multiple car feature, connect this pin to GND

// define the timeOut according to the maximum range. timeOut= 2*MAX_DISTANCE /100 /340 *1000000 = MAX_DISTANCE*58.8

float timeOut = MAX_DISTANCE * 60; 
int soundVelocity = 340; // define sound speed=340m/s
int carCount = 0;

bool startSensorStatus;
bool endSensorStatus;
bool isNightTime;
bool isMultiCarEnabled;

void setup() {
  pinMode(trigPinStart,OUTPUT);// set trigPin to output mode
  pinMode(echoPinStart,INPUT); // set echoPin to input mode
  pinMode(trigPinEnd,OUTPUT);// set trigPin to output mode
  pinMode(echoPinEnd,INPUT); // set echoPin to input mode  
  pinMode( lightsPin ,OUTPUT);
  pinMode(invertedLightsPin ,OUTPUT);  
  pinMode(LED_BUILTIN, OUTPUT); // Pin 13 is the build in LED of Arduino
  pinMode(multiCarPin, INPUT_PULLUP);
    

  //Tun all lights pins off
  turnOffLights();

  startSensorStatus = false;
  endSensorStatus = false;
  isNightTime= true;
  isMultiCarEnabled = false;
  Serial.begin(9600);    // Open serial monitor at 9600 baud to see ping results.
}

void loop() { 
  int convertValue;
  float startSensorValue;
  float endSensorValue;

  delay(50); // Wait 50ms between pings (about 20 pings/sec). 29ms should be the shortest delay between pings.
 
  isMultiCarEnabled = (digitalRead( multiCarPin) == LOW);

  //Read photosensor
  convertValue = analogRead(A0); 
  if (convertValue < 500){
    isNightTime = true;
  } 
  else{
    isNightTime = false;
  }

  startSensorValue = getSonar(trigPinStart, echoPinStart);
  if(startSensorValue > 0 && startSensorValue < 20) {
     if(startSensorStatus == false) {
         startSensorStatus =  true;
         if (isNightTime == true){
           turnOnLights();
          carCount =carCount+1;
          Serial.print("Start light. Car count is: ");
          Serial.print(carCount);
          Serial.print("\n\n");
         }        
     }
  }
  else  {
     if(startSensorStatus == true)  { 
           startSensorStatus =  false;
     }     
  }

  endSensorValue = getSonar(trigPinEnd, echoPinEnd);
  if(endSensorValue > 0 && endSensorValue < 20)  {
     if(endSensorStatus == false) {
         endSensorStatus =  true;

         if (carCount >0){
             carCount =carCount-1;
         }
       
         if ( isMultiCarEnabled == true){
           if( carCount <= 0){
               Serial.print("Stop light \n");
               turnOffLights();
            }
         }
         else{
            Serial.print("Stop light \n");
            turnOffLights();
            carCount = 0;        
         }

        Serial.print("Second Sensor detected. Car count is: ");
        Serial.print(carCount);
        Serial.print("\n\n");     
     }    
  }
  else  {
     if(endSensorStatus == true)  { 
           endSensorStatus =  false;
     }     
  }
}

void turnOffLights() {
  digitalWrite(LED_BUILTIN, LOW);  // Turn the LED OFF
  digitalWrite(lightsPin ,LOW);
  digitalWrite(invertedLightsPin ,HIGH);  
}

void turnOnLights() {
  digitalWrite(LED_BUILTIN, HIGH); 
  digitalWrite(lightsPin ,HIGH);
  digitalWrite(invertedLightsPin ,LOW);  
}

float getSonar(int trig,  int echo) {
  unsigned long pingTime;
  float distance;
  digitalWrite(trig, HIGH); // make trigPin output high level lasting for 10μs to triger HC_SR04,
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  pingTime = pulseIn(echo, HIGH, timeOut); // Wait HC-SR04 returning to the high level and measure out this waitting time
  distance = (float)pingTime * soundVelocity / 2 / 10000; // calculate the distance according to the time
  return distance; // return the distance value
}
