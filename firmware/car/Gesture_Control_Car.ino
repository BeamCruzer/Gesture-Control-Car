#include <ESP8266WiFi.h>
#include <espnow.h>

#define frontRight1 D5
#define frontRight2 D4
#define frontLeft1 D6
#define frontLeft2 D7
#define backRight1 D0
#define backRight2 D1
#define backLeft1 D2
#define backLeft2 D3

#define FORWARD 1
#define BACKWARD 2
#define LEFT 3
#define RIGHT 4
#define FORWARD_LEFT 5
#define FORWARD_RIGHT 6
#define BACKWARD_LEFT 7
#define BACKWARD_RIGHT 8
#define STOP 0

#define SIGNAL_TIMEOUT 50  // This is signal timeout in milli seconds. We will reset the data if no signal
unsigned long lastRecvTime = 0;

typedef struct PacketData
{
  int16_t xAxisValue;
  int16_t yAxisValue;
} PacketData;
PacketData receiverData;

// callback function that will be executed when data is received
void OnDataRecv(uint8_t * mac, uint8_t *incomingData, uint8_t len) 
{
  if (len != sizeof(receiverData))
  {
    return;
  }
  memcpy(&receiverData, incomingData, sizeof(receiverData));
  String inputData;
  inputData = inputData + "values " + receiverData.xAxisValue + "  " + receiverData.yAxisValue;
  Serial.println(inputData);
  
  if (receiverData.xAxisValue < -10000 && receiverData.yAxisValue > 10000)
  {
    Serial.println("FORWARD_RIGHT");
    processCarMovement(FORWARD_RIGHT);    
  }

  else if (receiverData.xAxisValue < -10000 && receiverData.yAxisValue < -10000)
  {
    Serial.println("FORWARD_LEFT");
    processCarMovement(FORWARD_LEFT);    
  }

  else if (receiverData.xAxisValue > 10000 && receiverData.yAxisValue > 10000)
  {
    Serial.println("BACKWARD_RIGHT");
    processCarMovement(BACKWARD_RIGHT);    
  }

  else if (receiverData.xAxisValue > 10000 && receiverData.yAxisValue < -10000)
  {
    Serial.println("BACKWARD_LEFT");
    processCarMovement(BACKWARD_LEFT);    
  }

  else if (receiverData.xAxisValue < -10000 && receiverData.yAxisValue > -10000 && receiverData.yAxisValue < 10000)
  {
    Serial.println("FORWARD");
    processCarMovement(FORWARD);
  }
  
  else if (receiverData.xAxisValue > 10000 && receiverData.yAxisValue > -10000 && receiverData.yAxisValue < 10000)
  {
    Serial.println("BACKWARD");
    processCarMovement(BACKWARD);     
  }
  
  else if (receiverData.yAxisValue > 10000 && receiverData.xAxisValue > -10000 && receiverData.xAxisValue < 10000)
  {
    Serial.println("RIGHT");
    processCarMovement(RIGHT);   
  }

  else if (receiverData.yAxisValue < -10000 && receiverData.xAxisValue > -10000 && receiverData.xAxisValue < 10000)
  {
    Serial.println("LEFT");
    processCarMovement(LEFT);    
  }

  else
  {
    Serial.println("STOP"); 
    processCarMovement(STOP);     
  }

  lastRecvTime = millis();   
}

void setup()
{
  pinMode(frontRight1, OUTPUT);
  pinMode(frontRight2, OUTPUT);
  pinMode(frontLeft1, OUTPUT);
  pinMode(frontLeft2, OUTPUT);
  pinMode(backRight1, OUTPUT);
  pinMode(backRight2, OUTPUT);
  pinMode(backLeft1, OUTPUT);
  pinMode(backLeft2, OUTPUT);

  //Stop position during boot
  digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, LOW);
  digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, LOW);
  digitalWrite(backRight1, LOW);      digitalWrite(backRight2, LOW); 
  digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, LOW);

  Serial.begin(115200);
  WiFi.mode(WIFI_STA);

  // Init ESP-NOW
  if (esp_now_init() != 0) 
  {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Once ESPNow is successfully Init, we will register for recv CB to
  // get recv packer info
  esp_now_set_self_role(ESP_NOW_ROLE_SLAVE);
  esp_now_register_recv_cb(OnDataRecv);
}

void loop()
{
  //Check Signal lost.
  if (millis() - lastRecvTime > SIGNAL_TIMEOUT ) 
  {
    processCarMovement(STOP); 
  }
}

void processCarMovement(int inputValue)
{
  switch(inputValue)
  {
    case FORWARD:
    digitalWrite(frontRight1, HIGH);    digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, HIGH);
    digitalWrite(backRight1, HIGH);     digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, HIGH);                  
    break;
  
    case BACKWARD:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, HIGH); 
    digitalWrite(frontLeft1, HIGH);     digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, HIGH); 
    digitalWrite(backLeft1, HIGH);      digitalWrite(backLeft2, LOW);
    break;
  
    case LEFT:
    digitalWrite(frontRight1, HIGH);    digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, HIGH);     digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, HIGH);     digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, HIGH);      digitalWrite(backLeft2, LOW);  
    break;
  
    case RIGHT:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, HIGH); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, HIGH);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, HIGH); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, HIGH);  
    break;
  
    case FORWARD_LEFT:
    digitalWrite(frontRight1, HIGH);    digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, HIGH);     digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, LOW);
    break;
  
    case FORWARD_RIGHT:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, HIGH);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, HIGH); 
    break;
  
    case BACKWARD_LEFT:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, HIGH); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, HIGH); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, LOW);  
    break;
  
    case BACKWARD_RIGHT:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, HIGH);     digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, HIGH);      digitalWrite(backLeft2, LOW);  
    break;

    case STOP:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, LOW); 
    break;
  
    default:
    digitalWrite(frontRight1, LOW);     digitalWrite(frontRight2, LOW); 
    digitalWrite(frontLeft1, LOW);      digitalWrite(frontLeft2, LOW);
    digitalWrite(backRight1, LOW);      digitalWrite(backRight2, LOW); 
    digitalWrite(backLeft1, LOW);       digitalWrite(backLeft2, LOW); 
    break;
  }
}
