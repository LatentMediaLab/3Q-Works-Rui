#include <M5Unified.h>

// センサー送信：50Hz（20ms間隔）
constexpr uint32_t SENSOR_INTERVAL_MS = 20;

// 本体画面：5Hz（200ms間隔）
constexpr uint32_t DISPLAY_INTERVAL_MS = 200;

uint32_t lastSensorTime = 0;
uint32_t lastDisplayTime = 0;

void setup()
{
  // StickS3と内蔵IMUを初期化
  auto cfg = M5.config();
  M5.begin(cfg);

  // USBシリアル通信を開始
  Serial.begin(115200);

  // 画面を初期化
  M5.Display.setRotation(1);
  M5.Display.setTextSize(1);
  M5.Display.setTextColor(WHITE, BLACK);
  M5.Display.clear();
  M5.Display.setCursor(0, 0);
  M5.Display.println("IMU USB Serial");
  M5.Display.println("115200 baud / 50Hz");
}

void loop()
{
  M5.update();

  const uint32_t now = millis();

  // 20ms経過するまで待つ
  if (now - lastSensorTime < SENSOR_INTERVAL_MS) {
    delay(1);
    return;
  }

  lastSensorTime = now;

  // IMUのデータを更新
  if (!M5.Imu.update()) {
    return;
  }

  // 加速度とジャイロの値を取得
  const auto imuData = M5.Imu.getImuData();

  const float ax = imuData.accel.x;
  const float ay = imuData.accel.y;
  const float az = imuData.accel.z;

  const float gx = imuData.gyro.x;
  const float gy = imuData.gyro.y;
  const float gz = imuData.gyro.z;

  // TouchDesigner向けにタブ区切りで送信
  // 順序：ax, ay, az, gx, gy, gz
 Serial.printf(
  "%.4f,%.4f,%.4f,%.4f,%.4f,%.4f\n",
  ax, ay, az, gx, gy, gz
);

  // 本体画面は5Hzで更新
//   if (now - lastDisplayTime >= DISPLAY_INTERVAL_MS) {
//     lastDisplayTime = now;

//     M5.Display.clear();
//     M5.Display.setCursor(0, 0);

//     M5.Display.println("Acceleration");
//     M5.Display.printf("X:%7.3f\n", ax);
//     M5.Display.printf("Y:%7.3f\n", ay);
//     M5.Display.printf("Z:%7.3f\n", az);

//     M5.Display.println("Gyroscope");
//     M5.Display.printf("X:%7.2f\n", gx);
//     M5.Display.printf("Y:%7.2f\n", gy);
//     M5.Display.printf("Z:%7.2f\n", gz);
//   }
}
