const int triggeredLED = 7;//pin for first triggered led
const int triggeredLED2 = 8;//pin for second triggered led
const int RedLED = 4;        //pin or red led(armed indicator)
const int GreenLED = 5;      //pin for green led
const int inputPin = A0;     //analog pin connected to ldr
const int speakerPin = 12;  //pin for the speaker
const int armButton = 6;     // pin for the arm/disarm button
//armed = actively monitoring for any triggers.if sys reading goes below the 
// threshold sys will set off the alarm and led . disarmed is opposite of this

//state and threshold variables
boolean isArmed = true;   // system starts in armed state   
boolean isTriggered = false;//initally not triggered
int buttonVal = 0; //variable to store button state . button stae indicates if the button is currently pressed or not         
int prev_buttonVal = 0; //var to store previous button state    
int reading = 0;//var to store ldr reading              
int threshold = 0;   // threshold value for ldr/sensor

//range constants
const int lowrange = 2000;   
const int highrange = 4000; 

void setup(){
  
  pinMode(triggeredLED, OUTPUT);
  pinMode(triggeredLED2, OUTPUT);
  pinMode(RedLED, OUTPUT);
  pinMode(GreenLED, OUTPUT);
  pinMode(armButton, INPUT);
  digitalWrite(triggeredLED, HIGH);//make led glow for 500 milisec
  delay(500);
  digitalWrite(triggeredLED, LOW);  
// it determine the baseline value and set a threshold value over a period of time 
   calibrate();//Calls the calibrate() function to set up the initial threshold 
   //for the sensor. This function reads the sensor values and determines the baseline threshold to detect triggers effectively.
   setArmedState(); //to set initial state of the sys(armed or disarmed)
}

void loop(){

 
  reading = analogRead(inputPin);//reads the current value from the sensor
  // connected to inputpin 

  int buttonVal = digitalRead(armButton);//current state of button connected to armbutton
 
 //this block check if the button was just pressed and if cond is met , it calls the setarmed state to 
 //to toggle the sys btw armed and disarmed states
  if ((buttonVal == HIGH) && (prev_buttonVal == LOW)){
    setArmedState();
    delay(500);//for debouncing the button press
  }

//check if sys is triggered and sensoe reading < threshold , it means sys has been triggered

  if ((isArmed) && (reading < threshold)){
    isTriggered = true;}

 // This block is executed if isTriggered is true. It performs two tasks:

//Sound Alarm: It generates a sweeping tone on the speaker, ranging from lowrange to highrange and back down.

//Flash LEDs: It flashes the LEDs connected to triggeredLED and triggeredLED2 on and off with a 50ms delay in between each flash.
  
  
  if (isTriggered){

     for (int i = lowrange; i <= highrange; i++)
    {
      tone (speakerPin, i, 250);
    }
   
    for (int i = highrange; i >= lowrange; i--)
    {
      tone (speakerPin, i, 250);
    }

 
    digitalWrite(triggeredLED, HIGH);
    delay(50);
    digitalWrite(triggeredLED, LOW);
    delay (50);
    digitalWrite(triggeredLED2, HIGH);
    delay (50);
    digitalWrite(triggeredLED2, LOW);
    delay (50);
    }

  delay(20);//This introduces a short 20ms delay at 
  //the end of the loop to avoid running the loop too quickly.
}


void setArmedState(){//The setArmedState() function does not get called after the system is triggered. It only changes the system's state in response to the button press.

  if (isArmed){//sys id monitoring the input values
    
    digitalWrite(GreenLED, HIGH);//Turns on the green LED to
    // indicate the system is now disarmed.

    digitalWrite(RedLED, LOW);//Turns off the red LED.
    
    isTriggered = false;//Resets the isTriggered flag because the system is now disarmed.

    isArmed = false;//Sets isArmed to false to indicate the system is disarmed.
  } else {//but if system is founded disarmed
    digitalWrite(GreenLED, LOW);
    digitalWrite(RedLED, HIGH);
    tone(speakerPin, 220, 125);//plays a tone of 220hz for 125 millisecond and then
    delay(200);//wait for 200 millisecond
    tone(speakerPin, 196, 250);//plays another tone at 196 hz for 250 milliseconds
    isArmed = true;
  } 
}

void calibrate(){//The calibrate() function in your Arduino code is designed to set a threshold value for the sensor.

  int sample = 0;//stores the sensor reading             
  int baseline = 0;//initial value for comparison(unused)            
  const int min_diff = 200; //minimum difference required to consider a sample valid and significant
  const int sensitivity = 50;//an adjustment factor to fine tune the threshold and prevent false positivites
  int success_count = 0;//count the number of consecutive valid reading that meet the criteria
  
  //Turns off both the red and green LEDs initially to start the calibration with a known state.
  digitalWrite(RedLED, LOW);
  digitalWrite(GreenLED, LOW);

  //Takes 10 readings from the sensor and accumulates them in sample.
  //Provides visual feedback by flashing the green LED on and off with each reading
  for (int i=0; i<10; i++){
    sample += analogRead(inputPin);
    digitalWrite(GreenLED, HIGH);
    delay (50);
    digitalWrite(GreenLED, LOW);
    delay (50); 
  }

  do//loop do while starts and run until the condition succes count<3 is no longer true ie atleast 4 values
  {
    sample = analogRead(inputPin); //readind sensor value   

   //his is to ensure that the sample is significantly different from the baseline,
   // indicating a valid sensor reading.
    if (sample > baseline + min_diff){
      //and if cond is true(valid reading get)
      success_count++;// increament in succes readings
      threshold += sample;// adds the current sample to the threshold sum, which will later be averaged.

      digitalWrite(GreenLED, HIGH);//The green LED is turned on and off to indicate a successful reading.
      delay (100);                    
      digitalWrite(GreenLED, LOW);
      delay (100);                    
    
//if cond is false(invalid reading)
    } else {
      success_count = 0;    // reset succes count         
      threshold = 0;//clear the accumulated threshold if reading are not consecutive valid readings
    }

  } while (success_count < 3);// loop chlta rahega jab tak success count 4  na ho jaye

  threshold = (threshold/3) - sensitivity;//threshold variable

  tone(speakerPin, 196, 250);
  delay(200);
  tone(speakerPin, 220, 125);
}
