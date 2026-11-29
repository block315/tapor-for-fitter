/*********
  Based on Rui Santos & Sara Santos - Random Nerd Tutorials
*********/

#include <WiFi.h>
#include <WebServer.h> 

// WIFI Settings : using local network by default - 10.49.95.225 for last test
// BE SURE TO DELETE BEFORE COMMIT !!!
const char* ssid = ""; // Wifi Name
const char* password = ""; // Wifi Password

// Pin Settings 
const int output = 8; // for ESP32 C3 Debug LED
const int linear_pot = 4; // for main linear potentiometer
const int second_sensor = 4;

// Server Settings
const int port = 80;
String html_header = "<!DOCTYPE html><html><head></head><body>";
String html_footer = "</body></html>";


String outputState = "OFF";

// Create a web server object
WebServer server(port);

// Function to handle turning GPIO on
void handleGPIOOn() {
  outputState = "ON";
  digitalWrite(output, LOW);
  handleRoot();
}

// Function to handle turning GPIO off
void handleGPIOOff() {
  outputState = "OFF";
  digitalWrite(output, HIGH);
  handleRoot();
}

void handleDataCSV(int data_size, int interval_ms) {
  String csv_data = "";
  for (int i=0;i<data_size;i++){
    csv_data += String(millis());
    csv_data += ",";
    csv_data += String(analogRead(linear_pot));
    //csv_data += ",";
    //csv_data += String(analogRead(second_sensor));
    csv_data += "\n";
    delay(interval_ms);
  }
  server.send(200, "text/csv", csv_data);
}

void handleDataCSV1(){
  handleDataCSV(30,1000);
}

void handleDataCSV2(){
  handleDataCSV(300,100);
}

void handleDataCSV3(){
  handleDataCSV(8000,2);
}

// Function to handle the root URL and show the current state
void handleRoot() {
  String html = "<!DOCTYPE html><html><head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">";
  html += "<link rel=\"icon\" href=\"data:,\">";
  html += "<style>";
  html += "html { font-family: Helvetica; text-align: center; background: #f5f7fa; margin: 0; padding: 20px; }";
  html += "body { max-width: 600px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.1); }";
  html += "h1 { color: #333; font-size: 28px; margin-bottom: 20px; }";
  html += "p { color: #555; font-size: 18px; margin: 10px 0; }";
  html += ".button { background: #4CAF50; border: none; color: white; padding: 12px 24px; text-decoration: none; font-size: 20px; border-radius: 8px; cursor: pointer; transition: background 0.2s ease; display: inline-block; width: 120px; box-sizing: border-box; }";
  html += ".button:hover { background: #45a049; }";
  html += ".button2 { background: #555555; }";
  html += ".button2:hover { background: #666666; }";
  html += "</style></head>";
  html += "<body><h1>ESP32 Web Server</h1>";

  // Display GPIO controls
  html += "<p>GPIO - State " + outputState + "</p>";
  if (outputState == "ON") {
    html += "<p><a href=\"/off\"><button class=\"button button2\">OFF</button></a></p>";
  } else {
    html += "<p><a href=\"/on\"><button class=\"button\">ON</button></a></p>";
  }

  html += "</body></html>";
  server.send(200, "text/html", html);
}

void setup() {
  Serial.begin(115200);

  // Initialize the output variable as output
  pinMode(output, OUTPUT);
  // Set the onboard LED to LOW (inverted logic)
  digitalWrite(output, HIGH);

  // Connect to Wi-Fi network
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected.");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // Set up the web server to handle different routes
  server.on("/", handleRoot);
  server.on("/on", handleGPIOOn);
  server.on("/off", handleGPIOOff);
  server.on("/csv30", handleDataCSV1);
  server.on("/csv300", handleDataCSV2);
  server.on("/csv", handleDataCSV3);

  // Start the web server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  // Handle incoming client requests
  server.handleClient();
  Serial.println(analogRead(linear_pot));
}