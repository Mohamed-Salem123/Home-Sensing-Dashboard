#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

//========================
// WiFi Access Point
//========================
const char* ssid = "Weather_ESP";
const char* password = "12345678";

//========================
// Pins
//========================
#define DHTPIN      4
#define DHTTYPE     DHT11

#define LED1        16
#define LED2        17
#define BUZZER      5

#define SDA_PIN     25
#define SCL_PIN     26

//========================
// Objects
//========================
DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27,16,2);

WebServer server(80);

//========================
// Variables
//========================
float temperature = 0;
float humidity = 0;

bool led1State = false;
bool led2State = false;
bool buzzerState = false;

unsigned long lcdTimer = 0;
bool lcdPage = false;

String webpage = R"=====(

<!DOCTYPE html>

<html>

<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>ESP32 Dashboard</title>

<style>

body{

font-family:Arial;
background:#0f172a;
color:white;
text-align:center;
margin:0;
}

.card{

background:#1e293b;

margin:15px;

padding:20px;

border-radius:15px;

}

button{

width:120px;

height:45px;

font-size:18px;

border:none;

border-radius:10px;

margin:5px;

cursor:pointer;

}

.on{

background:#16a34a;

color:white;

}

.off{

background:#dc2626;

color:white;

}

.value{

font-size:30px;

font-weight:bold;

}

</style>

</head>

<body>

<h1>ESP32 Weather Station</h1>

<div class="card">

Temperature

<div class="value" id="temp">--</div>

</div>

<div class="card">

Humidity

<div class="value" id="hum">--</div>

</div>

<div class="card">

LED 1

<br><br>

<button class="on" onclick="fetch('/led1/on')">ON</button>

<button class="off" onclick="fetch('/led1/off')">OFF</button>

</div>

<div class="card">

LED 2

<br><br>

<button class="on" onclick="fetch('/led2/on')">ON</button>

<button class="off" onclick="fetch('/led2/off')">OFF</button>

</div>

<div class="card">

Buzzer

<br><br>

<button class="on" onclick="fetch('/buzz/on')">ON</button>

<button class="off" onclick="fetch('/buzz/off')">OFF</button>

</div>

<script>

setInterval(()=>{

fetch("/data")

.then(r=>r.json())

.then(data=>{

document.getElementById("temp").innerHTML=data.temp+" °C";

document.getElementById("hum").innerHTML=data.hum+" %";

});

},1000);

</script>

</body>

</html>

)=====";

//==========================
//==========================
void handleRoot() {
  server.send(200, "text/html", webpage);
}

//==========================
//==========================
void handleData() {

  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  String json = "{";
  json += "\"temp\":" + String(temperature,1) + ",";
  json += "\"hum\":" + String(humidity,1);
  json += "}";

  server.send(200,"application/json",json);
}

//==========================
// LED1
//==========================
void led1ON(){
  digitalWrite(LED1,HIGH);
  led1State=true;
  server.send(200,"text/plain","OK");
}

void led1OFF(){
  digitalWrite(LED1,LOW);
  led1State=false;
  server.send(200,"text/plain","OK");
}

//==========================
// LED2
//==========================
void led2ON(){
  digitalWrite(LED2,HIGH);
  led2State=true;
  server.send(200,"text/plain","OK");
}

void led2OFF(){
  digitalWrite(LED2,LOW);
  led2State=false;
  server.send(200,"text/plain","OK");
}

//==========================
// Buzzer
//==========================
void buzzON(){
  digitalWrite(BUZZER,HIGH);
  buzzerState=true;
  server.send(200,"text/plain","OK");
}

void buzzOFF(){
  digitalWrite(BUZZER,LOW);
  buzzerState=false;
  server.send(200,"text/plain","OK");
}

//==========================
// Setup
//==========================
void setup() {

  Serial.begin(115200);

  pinMode(LED1,OUTPUT);
  pinMode(LED2,OUTPUT);
  pinMode(BUZZER,OUTPUT);

  digitalWrite(LED1,LOW);
  digitalWrite(LED2,LOW);
  digitalWrite(BUZZER,LOW);

  dht.begin();

  Wire.begin(SDA_PIN,SCL_PIN);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Welcome");

  delay(2000);

  WiFi.softAP(ssid,password);

  Serial.println(WiFi.softAPIP());

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Weather_ESP");

  lcd.setCursor(0,1);
  lcd.print(WiFi.softAPIP());

  server.on("/",handleRoot);
  server.on("/data",handleData);

  server.on("/led1/on",led1ON);
  server.on("/led1/off",led1OFF);

  server.on("/led2/on",led2ON);
  server.on("/led2/off",led2OFF);

  server.on("/buzz/on",buzzON);
  server.on("/buzz/off",buzzOFF);

  server.begin();

}

//==========================
// Loop
//==========================
void loop() {

  server.handleClient();

  // قراءة الحساس كل ثانيتين
  if (millis() - lcdTimer > 2000) {

    lcdTimer = millis();

    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    // لو القراءة فشلت
    if (isnan(temperature) || isnan(humidity))
      return;

    // تبديل شاشة الـLCD
    lcd.clear();

    if (lcdPage == false) {

      lcd.setCursor(0,0);
      lcd.print("Temp:");
      lcd.print(temperature,1);
      lcd.print((char)223);
      lcd.print("C");

      lcd.setCursor(0,1);
      lcd.print("Hum :");
      lcd.print(humidity,0);
      lcd.print("%");

      lcdPage = true;

    } else {

      lcd.setCursor(0,0);

      lcd.print("L1:");
      lcd.print(led1State ? "ON " : "OFF");

      lcd.print(" L2:");
      lcd.print(led2State ? "ON" : "OFF");

      lcd.setCursor(0,1);

      lcd.print("Buzz:");
      lcd.print(buzzerState ? "ON " : "OFF");

      lcdPage = false;
    }

    // ==========================
    // Auto Alarm
    // ==========================

    if (temperature >= 35) {

      digitalWrite(LED2, HIGH);
      digitalWrite(BUZZER, HIGH);

      led2State = true;
      buzzerState = true;

    }
    else {

      // لو مش مشغلهم يدوي يطفيهم
      if (!led2State)
        digitalWrite(LED2, LOW);

      if (!buzzerState)
        digitalWrite(BUZZER, LOW);

    }

  }

}