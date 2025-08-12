#include <ESP8266WiFi.h>

const char* ssid     = "nesto";
const char* password = "nesto";

WiFiServer server(80);

String header;

String outputStates[4] = {"off", "off", "off", "off"};

const int outputs[4] = {4, 5, 16, 0};

unsigned long currentTime = millis();
unsigned long previousTime = 0; 
const long timeoutTime = 2000;

void blinkLed(int pin, int times, int interval) {
  for (int i = 0; i < times; i++) {
    digitalWrite(pin, HIGH);
    delay(interval);
    digitalWrite(pin, LOW);
    delay(interval);
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) {
    pinMode(outputs[i], OUTPUT);
    digitalWrite(outputs[i], LOW);
  }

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
            
            for (int i = 0; i < 4; i++) {
              if (header.indexOf("GET /" + String(i) + "/on") >= 0) {
                Serial.println("GPIO " + String(outputs[i]) + " on");
                outputStates[i] = "on";
                blinkLed(outputs[i], 3, 200);     // 3 puta blinka
                digitalWrite(outputs[i], HIGH);
              } else if (header.indexOf("GET /" + String(i) + "/off") >= 0) {
                Serial.println("GPIO " + String(outputs[i]) + " off");
                outputStates[i] = "off";
                digitalWrite(outputs[i], LOW);
              }
            }

            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>html { font-family: Helvetica; display: inline-block; margin: 0px auto; text-align: center;}");
            client.println(".button { background-color: #195B6A; border: none; color: white; padding: 16px 40px;");
            client.println("text-decoration: none; font-size: 30px; margin: 2px; cursor: pointer;}");
            client.println(".button2 {background-color: #77878A;}</style></head>");
            client.println("<body><h1>ESP8266 LED Control</h1>");
            
            const char* colors[4] = {"Crvena", "Zuta", "Zelena", "Bijela"};
            for (int i = 0; i < 4; i++) {
              client.println("<p>" + String(colors[i]) + " LED - State " + outputStates[i] + "</p>");
              if (outputStates[i] == "off") {
                client.println("<p><a href=\"/" + String(i) + "/on\"><button class=\"button\">ON</button></a></p>");
              } else {
                client.println("<p><a href=\"/" + String(i) + "/off\"><button class=\"button button2\">OFF</button></a></p>");
              }
            }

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
