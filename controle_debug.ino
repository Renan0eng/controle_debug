#include <PS4Controller.h>

QueueHandle_t logQueue;

struct SensorData {
  int lx, ly, rx, ry, l2, r2;     // sticks e gatilhos
  int gx, gy, gz;                 // giroscópio
  int ax, ay, az;                 // acelerômetro
  uint16_t buttons;               // bits para botões
};

uint16_t readButtons() {
  uint16_t b = 0;              // Inicializa variável de bits dos botões

  // Direcionais do D-pad
  if (PS4.Right()) b |= 1 << 0;    // Bit 0 (valor 1) - botão Right (direita)
  if (PS4.Down()) b |= 1 << 1;     // Bit 1 (valor 2) - botão Down (baixo)
  if (PS4.Up()) b |= 1 << 2;       // Bit 2 (valor 4) - botão Up (cima)
  if (PS4.Left()) b |= 1 << 3;     // Bit 3 (valor 8) - botão Left (esquerda)

  // Botões frontais
  if (PS4.Square()) b |= 1 << 4;   // Bit 4 (valor 16) - botão Square (quadrado)
  if (PS4.Cross()) b |= 1 << 5;    // Bit 5 (valor 32) - botão Cross (X)
  if (PS4.Circle()) b |= 1 << 6;   // Bit 6 (valor 64) - botão Circle (círculo)
  if (PS4.Triangle()) b |= 1 << 7; // Bit 7 (valor 128) - botão Triangle (triângulo)

  // Botões superiores (bumpers)
  if (PS4.L1()) b |= 1 << 8;       // Bit 8 (valor 256) - botão L1 (bump esquerdo)
  if (PS4.R1()) b |= 1 << 9;       // Bit 9 (valor 512) - botão R1 (bump direito)

  // Botões centrais
  if (PS4.Share()) b |= 1 << 10;   // Bit 10 (valor 1024) - botão Share
  if (PS4.Options()) b |= 1 << 11; // Bit 11 (valor 2048) - botão Options

  // Pressionar os sticks analógicos
  if (PS4.L3()) b |= 1 << 12;      // Bit 12 (valor 4096) - botão L3 (pressionar stick esquerdo)
  if (PS4.R3()) b |= 1 << 13;      // Bit 13 (valor 8192) - botão R3 (pressionar stick direito)

  // Botão PS e touchpad
  if (PS4.PSButton()) b |= 1 << 14; // Bit 14 (valor 16384) - botão PS (central)
  if (PS4.Touchpad()) b |= 1 << 15; // Bit 15 (valor 32768) - botão Touchpad

  return b;  // Retorna inteiro com bits setados conforme botões pressionados
}

void logTask(void *pvParameters) {
  SensorData data;
  while (true) {
    if (xQueueReceive(logQueue, &data, portMAX_DELAY) == pdTRUE) {
      // Enviar todos os valores separados por espaço
      Serial.printf("%d %d %d %d %d %d %d %d %d %d %d %d,%u\n",
                    data.lx, data.ly, data.rx, data.ry, data.l2, data.r2,
                    data.gx, data.gy, data.gz,
                    data.ax, data.ay, data.az,
                    data.buttons);
    }
  }
}

void setup() {
  Serial.begin(115200);
  logQueue = xQueueCreate(20, sizeof(SensorData));
  xTaskCreatePinnedToCore(logTask, "LogTask", 4096, NULL, 1, NULL, 0);

  PS4.begin();
}

void loop() {
  if (PS4.isConnected()) {
    SensorData data;
    // Sticks e gatilhos
    data.lx = PS4.LStickX();
    data.ly = PS4.LStickY();
    data.rx = PS4.RStickX();
    data.ry = PS4.RStickY();
    data.l2 = PS4.L2Value();
    data.r2 = PS4.R2Value();

    // Giroscópio
    data.gx = PS4.GyrX();
    data.gy = PS4.GyrY();
    data.gz = PS4.GyrZ();

    // Acelerômetro
    data.ax = PS4.AccX();
    data.ay = PS4.AccY();
    data.az = PS4.AccZ();

    // Botões
    data.buttons = readButtons();

    xQueueSend(logQueue, &data, 0);
  }
  delay(10); // ~100 Hz
}
