#include <Servo.h>

Servo servo;

// -------- Sensors --------
#define IR_OBJECT 7       
#define IR_METAL_BIN 6    
#define IR_NONMETAL_BIN 4 
#define IND_SENSOR 8      

// -------- LEDs --------
#define METAL_RED 11
#define NONMETAL_GREEN 12

// -------- Servo --------
#define SERVO_PIN 9

bool triggered = false;

// -------- Servo Positions --------
#define CENTER 61
#define LEFT   10
#define RIGHT  120

void setup()
{
  pinMode(IR_OBJECT, INPUT);
  pinMode(IR_METAL_BIN, INPUT);
  pinMode(IR_NONMETAL_BIN, INPUT);
  pinMode(IND_SENSOR, INPUT);

  pinMode(METAL_RED, OUTPUT);
  pinMode(NONMETAL_GREEN, OUTPUT);

  servo.attach(SERVO_PIN);
  servo.write(CENTER);

  Serial.begin(9600);
}

void loop()
{
  int objectDetect = digitalRead(IR_OBJECT);

  // -------- OBJECT DETECTED --------
  if(objectDetect == LOW && triggered == false)
  {
    triggered = true;

    delay(400); // stabilize sensor

    int metal = digitalRead(IND_SENSOR);

    Serial.print("Metal Sensor: ");
    Serial.println(metal);

    // -------- METAL DETECTION FIX --------
    if(metal == LOW)   // MOST sensors: LOW = metal
    {
      Serial.println("Metal");

      servo.write(LEFT);     
      delay(1000);
    }
    else
    {
      Serial.println("Non-Metal");

      servo.write(RIGHT);    
      delay(1000);
    }

    // Return to center
    servo.write(CENTER); 
    delay(800);
  }

  // -------- RESET ONLY WHEN OBJECT REMOVED --------
  if(objectDetect == HIGH)
  {
    triggered = false;
  }

  // -------- BIN LEVEL CHECK --------
  int metalBin = digitalRead(IR_METAL_BIN);
  int nonMetalBin = digitalRead(IR_NONMETAL_BIN);

  // Metal bin (RED)
  if(metalBin == LOW)
    digitalWrite(METAL_RED, HIGH);
  else
    digitalWrite(METAL_RED, LOW);

  // Non-metal bin (GREEN)
  if(nonMetalBin == LOW)
    digitalWrite(NONMETAL_GREEN, HIGH);
  else
    digitalWrite(NONMETAL_GREEN, LOW);

  delay(50);
}