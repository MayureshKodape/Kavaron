#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESP32Servo.h>

// ================= WIFI =================
const char* ssid = "kavaron";
const char* password = "12345678";

WebServer server(80);
DNSServer dnsServer;
const byte DNS_PORT = 53;

// ================= SERVOS =================
Servo servo32, servo33, servo26;
Servo servo27, servo14, servo12;
Servo servo23, servo19, servo21;
Servo servo13, servo4,  servo18;

int allPins[] = {32,33,26,27,14,12,23,19,21,13,4,18};

// ================= SERVO HELPERS =================
void moveServo(int pin, int angle) {
  angle = constrain(angle, 0, 180);

  switch(pin) {
    case 32: servo32.write(angle); break;
    case 33: servo33.write(angle); break;
    case 26: servo26.write(angle); break;
    case 27: servo27.write(angle); break;
    case 14: servo14.write(angle); break;
    case 12: servo12.write(angle); break;
    case 23: servo23.write(angle); break;
    case 19: servo19.write(angle); break;
    case 21: servo21.write(angle); break;
    case 13: servo13.write(angle); break;
    case 4:  servo4.write(angle);  break;
    case 18: servo18.write(angle); break;
  }
}

void moveAll(int angle) {
  for (int i = 0; i < 12; i++) {
    moveServo(allPins[i], angle);
    delay(20);
  }
}

// ================= ACTIONS =================
void standDog() {
  Serial.println("STANDING");

  // knees first (stability)
  moveServo(18, 90);
  moveServo(21, 90);
  moveServo(12, 90);
  moveServo(26, 90);
  delay(400);

  // shoulders
  moveServo(33, 90);
  moveServo(14, 90);
  moveServo(19, 90);
  moveServo(4,  90);
  delay(300);

  // hips
  moveServo(32, 90);
  moveServo(27, 90);
  moveServo(23, 90);
  moveServo(13, 90);
}

void sitDog() {
  Serial.println("SITTING");

  moveServo(26, 0);
  moveServo(12, 180);
  moveServo(21, 0);
  moveServo(18, 180);

  moveServo(4, 40);
  moveServo(19, 140);

  moveServo(32, 90);
  moveServo(33, 90);
  moveServo(27, 90);
  moveServo(14, 90);
  moveServo(23, 90);
  moveServo(13, 90);
}

// ================= WEB PAGE =================
void handleRoot() {
  String page =
    "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<title>Nova SM3</title>"
    "<style>"
    "body{background:#111;color:white;font-family:Arial;text-align:center;}"
    "h1{margin-top:30px;}"
    "button{width:220px;height:70px;font-size:26px;margin:20px;border:none;border-radius:10px;}"
    ".stand{background:#2ecc71;}"
    ".sit{background:#e67e22;}"
    "</style>"
    "<script>"
    "function sendCmd(cmd){"
    " fetch('/'+cmd).then(()=>console.log(cmd));"
    "}"
    "</script>"
    "</head><body>"
    "<h1>Nova SM3 Controller</h1>"
    "<button class='stand' onclick=\"sendCmd('stand')\">STAND</button><br>"
    "<button class='sit' onclick=\"sendCmd('sit')\">SIT</button>"
    "</body></html>";

  server.send(200, "text/html", page);
}

void handleStand() {
  standDog();
  server.send(200, "text/plain", "OK");
}

void handleSit() {
  sitDog();
  server.send(200, "text/plain", "OK");
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);
   
  // Attach servos
  servo32.attach(32); servo33.attach(33); servo26.attach(26);
  servo27.attach(27); servo14.attach(14); servo12.attach(12);
  servo23.attach(23); servo19.attach(19); servo21.attach(21);
  servo13.attach(13); servo4.attach(4);  servo18.attach(18);

  moveAll(90); // safe start

  // Start WiFi AP
  WiFi.softAP(ssid, password);
  delay(100);

  IPAddress ip = WiFi.softAPIP();
  Serial.print("AP IP: ");
  Serial.println(ip);

  // Captive portal DNS
  dnsServer.start(DNS_PORT, "*", ip);

  // Web routes
  server.on("/", handleRoot);
  server.on("/stand", handleStand);
  server.on("/sit", handleSit);

  // Redirect everything to main page
  server.onNotFound([]() {
    server.sendHeader("Location", "/", true);
    server.send(302, "text/plain", "");
  });

  server.begin();
  Serial.println("Web server started");
}

// ================= LOOP =================
void loop() {
  dnsServer.processNextRequest();   // captive portal
  server.handleClient();
}



