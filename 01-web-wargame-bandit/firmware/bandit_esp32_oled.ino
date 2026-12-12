#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Configuracao da rede de laboratorio (ajuste para sua VLAN/AP) ---
const char* WIFI_SSID = "SUA_REDE_LAB";
const char* WIFI_PASS = "SUA_SENHA_LAB";

// --- Configuracao OLED 0.96" (128x64, endereco 0x3C) ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- LED opcional de feedback ---
const int LED_PIN = 2;

WebServer server(80);
int maxLevelReached = 0;
String lastEvent = "Aguardando...";

void updateOLED(const char* statusLine, const char* detailLine) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("PROJ 01: WEB WARGAME");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display.setCursor(0, 16);
  display.print("IP: ");
  display.println(WiFi.localIP());

  display.setCursor(0, 28);
  display.print("Nivel max: L");
  display.println(maxLevelReached);

  display.setCursor(0, 40);
  display.println(statusLine);

  display.setCursor(0, 52);
  display.println(detailLine);

  display.display();
}

void pulseLed(int times = 2) {
  for (int i = 0; i < times; i++) {
    digitalWrite(LED_PIN, HIGH);
    delay(120);
    digitalWrite(LED_PIN, LOW);
    delay(120);
  }
}

void handleRoot() {
  lastEvent = "GET /";
  updateOLED("Acesso inicial", "/level0 ativo");
  String html = "<html><body><h1>ESP32 Bandit Web Lab</h1>"
                "<p>Alvo educacional minimalista.</p>"
                "<p>Comece em <code>/level0</code>.</p></body></html>";
  server.send(200, "text/html", html);
}

void handleLevel0() {
  if (maxLevelReached < 0) maxLevelReached = 0;
  lastEvent = "GET /level0";
  updateOLED("Nivel 0 alcancado", "Dica no HTML");
  String html = "<html><body><h2>Level 0</h2>"
                "<p>Observe o codigo-fonte desta pagina.</p>"
                "<!-- Proxima rota: /level1 -->"
                "</body></html>";
  server.send(200, "text/html", html);
}

void handleLevel1() {
  if (maxLevelReached < 1) maxLevelReached = 1;
  lastEvent = "GET /level1";
  updateOLED("Nivel 1 alcancado", "Cheque os headers");
  server.sendHeader("X-Lab-Hint", "Procure o proximo caminho nos headers");
  server.sendHeader("X-Next-Route", "/level2");
  String html = "<html><body><h2>Level 1</h2>"
                "<p>O corpo da pagina esta limpo, mas o servidor "
                "envia cabecalhos HTTP extras.</p></body></html>";
  server.send(200, "text/html", html);
}

void handleLevel2() {
  if (maxLevelReached < 2) maxLevelReached = 2;
  lastEvent = "REQ /level2";
  updateOLED("Nivel 2 ativo", "Envie token base64");

  String token = "";
  if (server.hasArg("token")) {
    token = server.arg("token");
  }

  // "bandit-esp32-ok" em Base64 = "YmFuZGl0LWVzcDMyLW9r"
  if (token == "YmFuZGl0LWVzcDMyLW9r") {
    if (maxLevelReached < 3) maxLevelReached = 3;
    pulseLed(2);
    updateOLED("Token valido!", "Vá para /level3");
    String html = "<html><body><h2>Level 2 - Concluido!</h2>"
                  "<p>Token aceito. Acesse <code>/level3</code>.</p></body></html>";
    server.send(200, "text/html", html);
    return;
  }

  String html = "<html><body><h2>Level 2</h2>"
                "<p>Envie o parametro <code>token</code> (ex.: "
                "<code>/level2?token=...</code> ou via POST).</p>"
                "<p>Segredo em texto claro: <code>bandit-esp32-ok</code> "
                "(codifique em Base64).</p>"
                "<form method='POST' action='/level2'>"
                "<input type='text' name='token' placeholder='Base64 token'/>"
                "<button type='submit'>Enviar</button>"
                "</form></body></html>";
  server.send(200, "text/html", html);
}

void handleLevel3() {
  if (maxLevelReached < 3) {
    server.send(403, "text/plain", "Acesso negado: conclua o Level 2 primeiro.");
    return;
  }
  pulseLed(3);
  updateOLED("LAB 01 COMPLETO!", "Flag: FLAG{ESP32_BANDIT_01}");
  String html = "<html><body><h2>Parabens - Level 3</h2>"
                "<p>Voce concluiu o Projeto 01.</p>"
                "<p><b>FLAG{ESP32_BANDIT_01}</b></p></body></html>";
  server.send(200, "text/html", html);
}

void handleNotFound() {
  updateOLED("404 Not Found", server.uri().c_str());
  server.send(404, "text/plain", "Rota nao encontrada.");
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("Falha ao iniciar OLED 0x3C");
    for (;;);
  }
  updateOLED("Conectando Wi-Fi", WIFI_SSID);

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("IP do Wargame: ");
  Serial.println(WiFi.localIP());
  updateOLED("Online na Lab VLAN", "Pronto p/ ataque");

  server.on("/", handleRoot);
  server.on("/level0", handleLevel0);
  server.on("/level1", handleLevel1);
  server.on("/level2", handleLevel2);
  server.on("/level3", handleLevel3);
  server.onNotFound(handleNotFound);

  server.begin();
}

void loop() {
  server.handleClient();
}
