// Include the WiFi library, to connect the ESP32 to the Internet
#include <WiFi.h>
// Include the library that sends HTTP requests
#include <HTTPClient.h>
// Include the library for secure (HTTPS) connections
#include <WiFiClientSecure.h>

// Name of the WiFi network given by the Wokwi simulator
const char* ssid = "Wokwi-GUEST";
// Password of this netw
ork (empty, there is none)
const char* password = "";
// The address to call: PUT YOUR OWN NGROK URL HERE
String serverUrl = "https://smooth-islands-juggle.loca.lt/alert?device=esp32";

// The pin where the PIR sensor is connected
const int PIR_PIN = 13;
// Remember the previous state of the sensor
int previousState = LOW;
// Remember the time of the last alert sent
unsigned long lastAlert = 0;
// Minimum time between two alerts: 5000 milliseconds (5 seconds)
const unsigned long COOLDOWN = 5000;

// Function that sends one alert to the server
void sendAlert() {
  // Create a secure connection object
  WiFiClientSecure client;
  // Accept the server certificate without checking it (OK for a simulation)
  client.setInsecure();
  // Create the object that makes the HTTP request
  HTTPClient http;
  // Prepare the request: which connection and which address
  http.begin(client, serverUrl);
  // Add a header so Ngrok does not show its warning page
  http.addHeader("ngrok-skip-browser-warning", "1");
  // Send the GET request and keep the status code (200, 404...)
  int code = http.GET();
  // If the code is positive, the server answered
  if (code > 0) {
    // Print the label
    Serial.print("Reponse HTTP : ");
    // Print the status code
    Serial.println(code);
    // Print the text that the server sent back
    Serial.println(http.getString());
  } else {
    // Otherwise, the request failed: print the label
    Serial.print("Erreur : ");
    // Print the explanation of the error
    Serial.println(http.errorToString(code));
  }
  // Close the connection
  http.end();
}

// Function that runs once, when the ESP32 starts
void setup() {
  serverUrl.trim();
  // Start the serial monitor at speed 115200
  Serial.begin(115200);
  // Say that the PIR pin is an input (we read it)
  pinMode(PIR_PIN, INPUT);
  // Start the WiFi connection (the 6 is the channel, it speeds things up)
  WiFi.begin(ssid, password, 6);
  // Repeat while the WiFi is not connected
  while (WiFi.status() != WL_CONNECTED) {
    // Wait half a second
    delay(500);
    // Print a dot to show that we are waiting
    Serial.print(".");
  }
  // Say that the WiFi is connected
  Serial.println("WiFi connecte");
}

// Function that runs again and again, forever
void loop() {
  // Read the sensor: HIGH (motion) or LOW (nothing)
  int state = digitalRead(PIR_PIN);
  // If the sensor just became HIGH, and 5 seconds passed since the last alert
  if (state == HIGH && previousState == LOW && millis() - lastAlert > COOLDOWN) {
    // Print the message in the serial monitor
    Serial.println("Motion detected");
    // Send the alert to the server
    sendAlert();
    // Remember the time of this alert
    lastAlert = millis();
  }
  // Remember the current state for the next loop
  previousState = state;
  // Wait 100 milliseconds
  delay(100);
}