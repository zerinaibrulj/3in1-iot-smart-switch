#include <ESP8266WiFi.h>

const char* ssid     = "nesto";
const char* password = "nesto";

WiFiServer server(80);

String header;

String output5State = "off";
String output4State = "off";

const int output5 = 5;
const int output4 = 4;

unsigned long currentTime = millis();
unsigned long previousTime = 0; 
const long timeoutTime = 2000;

void blinkLED(int pin) {
  for (int i = 0; i < 3; i++) {
    digitalWrite(pin, HIGH);
    delay(500); 
    digitalWrite(pin, LOW);
    delay(500);
  }
}

void policeRotation(int pin1, int pin2) {
  for (int i = 0; i < 10; i++) { // Rotate 10 times 
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, LOW);
    delay(300); // 300 ms delay
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, HIGH);
    delay(300); // 300 ms delay
  }
  digitalWrite(pin1, LOW);    // gasi se na kraju 
  digitalWrite(pin2, LOW);    //gasi se na kraju 
}

void setup() {
  Serial.begin(115200);
  pinMode(output5, OUTPUT);
  pinMode(output4, OUTPUT);
  digitalWrite(output5, LOW);
  digitalWrite(output4, LOW);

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
  server.begin();  //dodati jos jedan dio koji se moze generisati automatski red po red  dio koji se automatski generise i ide red po red dodati u zaseban loop
}

void loop(){
  WiFiClient client = server.available();   // provjera da li je server dostupan   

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
            
            
            if (header.indexOf("GET /5/blink") >= 0) {
              Serial.println("Blink GPIO 5");
              blinkLED(output5);
            } else if (header.indexOf("GET /4/blink") >= 0) {
              Serial.println("Blink GPIO 4");
              blinkLED(output4);
            } else if (header.indexOf("GET /police") >= 0) { 
              Serial.println("Police rotation activated");   
              policeRotation(output5, output4);             
            }
            
            
            client.println("<!DOCTYPE html><html>");
            client.println("<head><meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">");
            client.println("<link rel=\"icon\" href=\"data:,\">");
            client.println("<style>html { font-family: Helvetica; text-align: center;}</style></head>");
            client.println("<body><h1>ESP8266 LED Blink</h1>");
            client.println("<p><a href=\"/5/blink\"><button>Blink GPIO 5</button></a></p>");
            client.println("<p><a href=\"/4/blink\"><button>Blink GPIO 4</button></a></p>");
            client.println("<p><a href=\"/police\"><button>Police Rotation</button></a></p>"); 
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
    Serial.println("");
  }
}
