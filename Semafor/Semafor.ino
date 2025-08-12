#include <ESP8266WiFi.h>

const char* ssid     = "nesto";
const char* password = "nesto";

WiFiServer server(80);

String header;

String redState = "off";
String yellowState = "off";
String greenState = "off";
String trafficLightState = "off"; 

const int redPin = D2;
const int yellowPin = D1;
const int greenPin = D0;


unsigned long currentTime = millis();
unsigned long previousTime = 0; 
const long timeoutTime = 2000;

void setup() {
  Serial.begin(115200);
  pinMode(redPin, OUTPUT);
  pinMode(yellowPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
 
  digitalWrite(redPin, LOW);
  digitalWrite(yellowPin, LOW);
  digitalWrite(greenPin, LOW);

 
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
  server.begin();
}

void loop() {
  WiFiClient client = server.available();   

  if (client) {                             
    Serial.println("New Client.");          
    String currentLine = "";                
    currentTime = millis();
    previousTime = currentTime;
    while (client.connected() && currentTime - previousTime <= timeoutTime) { 
      currentTime = millis();         
      if (client.available()) {             
        char c = client.read();            
        Serial.write(c);                    
        header += c;
        if (c == '\n') {                    
          if (currentLine.length() == 0) {
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();
            
            if (header.indexOf("GET /red/on") >= 0) {
              Serial.println("GPIO Red on");
              redState = "on";
              digitalWrite(redPin, HIGH);
            } else if (header.indexOf("GET /red/off") >= 0) {
              Serial.println("GPIO Red off");
              redState = "off";
              digitalWrite(redPin, LOW);
            } else if (header.indexOf("GET /yellow/on") >= 0) {
              Serial.println("GPIO Yellow on");
              yellowState = "on";
              digitalWrite(yellowPin, HIGH);
            } else if (header.indexOf("GET /yellow/off") >= 0) {
              Serial.println("GPIO Yellow off");
              yellowState = "off";
              digitalWrite(yellowPin, LOW);
            } else if (header.indexOf("GET /green/on") >= 0) {
              Serial.println("GPIO Green on");
              greenState = "on";
              digitalWrite(greenPin, HIGH);
            } else if (header.indexOf("GET /green/off") >= 0) {
              Serial.println("GPIO Green off");
              greenState = "off";
              digitalWrite(greenPin, LOW);
            } else if (header.indexOf("GET /trafficLight/start") >= 0) { // New traffic light demo
              Serial.println("Starting Traffic Light Demo");
              trafficLightState = "on";
              startTrafficLightDemo();
            }
            
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;} ");
            client.println(".button { background-color: #195B6A; border: none; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;} .button2 {background-color: #77878A;}</style></head>");
            
          
            client.println("<body><h1>ESP8266 Web Server</h1>");
            
             
            client.println("<p>Red LED - State " + redState + "</p>");
            if (redState=="off") {
              client.println("<p><a href=\"/red/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/red/off\"><button class=\"button button2\">OFF</button></a></p>");
            }
            
           
            client.println("<p>Yellow LED - State " + yellowState + "</p>");
            if (yellowState=="off") {
              client.println("<p><a href=\"/yellow/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/yellow/off\"><button class=\"button button2\">OFF</button></a></p>");
            }

            
            client.println("<p>Green LED - State " + greenState + "</p>");
            if (greenState=="off") {
              client.println("<p><a href=\"/green/on\"><button class=\"button\">ON</button></a></p>");
            } else {
              client.println("<p><a href=\"/green/off\"><button class=\"button button2\">OFF</button></a></p>");
            }

          
            client.println("<p><a href=\"/trafficLight/start\"><button class=\"button\">Start Traffic Light Demo</button></a></p>");

            client.println("</body></html>");
            client.println();
            break;
          } else {
            currentLine = "";
          }
        } else if (c != '\r') {
          currentLine += c;
        }
      }
    }
    header = "";
    client.stop();
    Serial.println("Client disconnected.");
  }
}


void startTrafficLightDemo() {
  // Simulate the traffic light sequence:
  // Red -> Yellow -> Green
  digitalWrite(redPin, HIGH);    // Red light on
  delay(5000);                   // Keep red light on for 5 seconds
  digitalWrite(redPin, LOW);     // Red light off
  
  // Blink Yellow light
  for (int i = 0; i < 5; i++) {
    digitalWrite(yellowPin, HIGH);   // Yellow light on
    delay(500);                      // Wait for 500ms
    digitalWrite(yellowPin, LOW);    // Yellow light off
    delay(500);                      // Wait for 500ms
  }

  // Green light on
  digitalWrite(greenPin, HIGH);    // Green light on
  delay(5000);                     // Keep green light on for 5 seconds
  digitalWrite(greenPin, LOW);     // Green light off
}
