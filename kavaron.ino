
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <ESP32Servo.h>

// ================= WIFI =================
const char* ssid = "Kavaron";
const char* password = "12345678";

int hipBase = 90;
int kneeDown = 90;
int kneeUp = 60;   // lifting angle
int stepForward = 20;
int stepBackward = 20;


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

// void stepLeg(int hipPin, int kneePin) {

//   // 1️⃣ Lift leg
//   smoothMove(kneePin, kneeDown, kneeUp);

//   // 2️⃣ Move forward
//   smoothMove(hipPin, hipBase, hipBase + stepForward);

//   // 3️⃣ Put leg down
//   smoothMove(kneePin, kneeUp, kneeDown);

//   // 4️⃣ Push body (move hip slightly back)
//   smoothMove(hipPin, hipBase + stepForward, hipBase - stepBackward);

//   // Return to base
//   smoothMove(hipPin, hipBase - stepBackward, hipBase);
// }


// // Smooth movement
// void smoothMove(int pin, int startAngle, int endAngle, int stepDelay = 10) {
//   if(startAngle < endAngle) {
//     for(int a = startAngle; a <= endAngle; a++) {
//       moveServo(pin, a);
//       delay(stepDelay);
//     }
//   } else {
//     for(int a = startAngle; a >= endAngle; a--) {
//       moveServo(pin, a);
//       delay(stepDelay);
//     }
//   }
// }



void moveAll(int angle) {
  for (int i = 0; i < 12; i++) {
    moveServo(allPins[i], angle);
    delay(20);
  }
}

// ================= ACTIONS =================
void walkPosition() {

  // Knees
  moveServo(21, 0);
  moveServo(26, 0);

  moveServo(18, 180);
  moveServo(12, 180);

  // Shoulders
  moveServo(19, 140);
  moveServo(33, 140);

  moveServo(4, 40);
  moveServo(14, 40);

  // Hips
  moveServo(23, 90);
  moveServo(32, 90);
  moveServo(13, 90);
  moveServo(27, 90);

}

void walkMove() {

  int s19_base = 140;
  int s33_base = 140;
  int s4_base  = 40;
  int s14_base = 40;

  // for(int step = 0; step < 5; step++) {   // 5 walking cycles

  //   // Forward 20 degrees
  //   moveServo(19, s19_base + 20);
  //   moveServo(33, s33_base + 20);
  //   moveServo(4,  s4_base  - 20);
  //   moveServo(14, s14_base - 20);
  //   delay(300);

  //   // Back to base
  //   moveServo(19, s19_base);
  //   moveServo(33, s33_base);
  //   moveServo(4,  s4_base);
  //   moveServo(14, s14_base);
  //   delay(300);
  // }


  // secound part in this
  for(int step = 0; step < 5; step++) {

  

  moveServo(14, s14_base - 20);  // FL forward
  moveServo(19, s19_base + 20);  // RR forward

  moveServo(33, s33_base - 20);  // FR slight push back
  moveServo(4,  s4_base  + 20);  // RL slight push back

  delay(300);

  // Back to base
  moveServo(14, s14_base);
  moveServo(19, s19_base);
  moveServo(33, s33_base);
  moveServo(4,  s4_base);

  delay(200);



  moveServo(33, s33_base + 20);  // FR forward
  moveServo(4,  s4_base  - 20);  // RL forward

  moveServo(14, s14_base + 20);  // FL slight push back
  moveServo(19, s19_base - 20);  // RR slight push back

  delay(300);

  // Back to base
  moveServo(14, s14_base);
  moveServo(19, s19_base);
  moveServo(33, s33_base);
  moveServo(4,  s4_base);

  delay(200);
}

}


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
    ".walk{background:#3498db;}"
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
    "<button class='walk' onclick=\"sendCmd('walk')\">walk</button>"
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

void handleWalk() {
  walkPosition();   // bring to walk pose
  delay(500);       // small settle time
  walkMove();       // start motion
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
  server.on("/walk", handleWalk);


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



// // this above code is working ok 

