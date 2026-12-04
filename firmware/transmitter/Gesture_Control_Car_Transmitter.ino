#include <ESP8266WiFi.h>
#include <espnow.h>

#include "MPU6050.h"
#include "Wire.h"

#define trigger D5      // Used to trigger and send the values

// MPU control/status vars
MPU6050 accelgyro;
uint8_t devStatus;      // Return status after each device operation (0 = success, !0 = error)
int16_t ax, ay, az;     // x-axis and y-axis values, for this application z-axis is not needed
int16_t gx, gy, gz;     // These values are not used, just declaring to pass in the function

// Replace with the car receiver's ESP8266 station MAC before uploading.
uint8_t receiverMacAddress[] = {0x00,0x00,0x00,0x00,0x00,0x00};

typedef struct PacketData 
{
  int16_t xAxisValue;
  int16_t yAxisValue;  
} PacketData;
PacketData data;

// callback when data is sent
void OnDataSent(uint8_t *mac_addr, uint8_t sendStatus)
{
  Serial.print("Last Packet Send Status: ");

  if (sendStatus == 0)
    Serial.println("Delivery success");
  else
    Serial.println("Delivery fail");
}

void setup()
{
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  pinMode(trigger, INPUT);
  
  // Init ESP-NOW
  if (esp_now_init() != 0) 
  {
    Serial.println("Error initializing ESP-NOW");
    return;
  }
  else
  {
    Serial.println("Succes: Initialized ESP-NOW");
  }

  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(OnDataSent);
  
  // Register peer
  esp_now_add_peer(receiverMacAddress, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);

  //This is to set up MPU6050 sensor
  Wire.begin();
  Serial.println("Initializing I2C devices...");
  accelgyro.initialize();

  // verify connection
  Serial.println("Testing device connections...");
  Serial.println(accelgyro.testConnection() ? "MPU6050 connection successful" : "MPU6050 connection failed");
}

void loop() 
{
  accelgyro.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);
  data.xAxisValue = ax;
  data.yAxisValue = ay;

  if (digitalRead(trigger) == HIGH)
  {
    esp_now_send(receiverMacAddress, (uint8_t *) &data, sizeof(data));
  }
  String inputData = "Values " + String(ax) + "  " + String(ay);
  Serial.println(inputData);
  delay(50);            
}
