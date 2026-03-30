#include <WiFi.h>
#include <WebServer.h>

// ================= WIFI =================
const char* ssid = "Robot-ESP32";
const char* password = "12345678";
WebServer server(80);

// ================= MOTOR PIN =================
#define ENA 25
#define IN1 26
#define IN2 27
#define ENB 13
#define IN3 14
#define IN4 12

// ================= PWM =================
#define PWM_FREQ 1000
#define PWM_RES 8   // 0 - 255

int speedValue = 150;

// ================= HTML =================
const char MAIN_page[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>RCBOT</title>
<style>
body{margin:0;font-family:Arial;background:#0f172a;color:white;display:flex;justify-content:center;align-items:center;height:100vh}
.controller{width:320px;background:#020617;padding:20px;border-radius:16px;text-align:center}
button{padding:15px;border:none;border-radius:12px;background:#1e293b;color:white;font-size:16px}
.stop{background:#dc2626}
.grid{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:15px 0}
input{width:100%}
</style>
</head>
<body>
<div class="controller">
<h2>RCBOT</h2>
<div class="grid">
<div></div><button onclick="send('forward')">⬆️</button><div></div>
<button onclick="send('left')">⬅️</button>
<button class="stop" onclick="send('stop')">⏹</button>
<button onclick="send('right')">➡️</button>
<div></div><button onclick="send('backward')">⬇️</button><div></div>
</div>
<label>Speed</label>
<input type="range" min="0" max="255" value="150" id="spd">
<div id="val">150</div>
</div>
<script>
let speed=150;
const s=document.getElementById("spd");
const v=document.getElementById("val");
s.oninput=()=>{speed=s.value;v.innerHTML=speed;fetch(`/speed?value=${speed}`);}
function send(c){fetch(`/${c}?speed=${speed}`);}
</script>
</body>
</html>
)rawliteral";

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  ledcAttach(ENA, PWM_FREQ, PWM_RES);
  ledcAttach(ENB, PWM_FREQ, PWM_RES);

  WiFi.softAP(ssid, password);
  Serial.println(WiFi.softAPIP());

  server.on("/", [](){ server.send_P(200, "text/html", MAIN_page); });
  server.on("/forward", moveForward);
  server.on("/backward", moveBackward);
  server.on("/left", turnLeft);
  server.on("/right", turnRight);
  server.on("/stop", stopMotor);
  server.on("/speed", setSpeed);

  server.begin();
}

// ================= LOOP =================
void loop() {
  server.handleClient();
}

// ================= MOTOR =================
void applySpeed(){
  ledcWrite(ENA, speedValue);
  ledcWrite(ENB, speedValue);
}

void moveForward(){
  updateSpeed();
  digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);
  digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);
  applySpeed();
  server.send(200,"text/plain","FORWARD");
}

void moveBackward(){
  updateSpeed();
  digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH);
  digitalWrite(IN3,LOW); digitalWrite(IN4,HIGH);
  applySpeed();
  server.send(200,"text/plain","BACKWARD");
}

void turnLeft(){
  updateSpeed();
  digitalWrite(IN1,LOW); digitalWrite(IN2,HIGH);
  digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);
  applySpeed();
  server.send(200,"text/plain","LEFT");
}

void turnRight(){
  updateSpeed();
  digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);
  digitalWrite(IN3,LOW); digitalWrite(IN4,HIGH);
  applySpeed();
  server.send(200,"text/plain","RIGHT");
}

void stopMotor(){
  ledcWrite(ENA,0);
  ledcWrite(ENB,0);
  server.send(200,"text/plain","STOP");
}

// ================= SPEED =================
void setSpeed(){
  if(server.hasArg("value")){
    speedValue=server.arg("value").toInt();
    speedValue=constrain(speedValue,0,255);
  }
  server.send(200,"text/plain","SPEED SET");
}

void updateSpeed(){
  if(server.hasArg("speed")){
    speedValue=server.arg("speed").toInt();
    speedValue=constrain(speedValue,0,255);
  }
}
