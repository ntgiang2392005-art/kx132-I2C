#include <Wire.h>
#include <SparkFun_KX13X.h>
#include <Arduino.h>

SparkFun_KX132 kxAccel;
outputData myData;

// --- KHAI BÁO CÁC CHÂN TÙY CHỈNH ---
const int I2C_SDA = 17;
const int I2C_SCL = 16;
const int ADDR_PIN = 18;

void setup()
{
  Serial.begin(115200);

  // 1. Thiết lập chân ADDR
  pinMode(ADDR_PIN, OUTPUT);
  digitalWrite(ADDR_PIN, LOW); // Kéo xuống LOW để chốt địa chỉ 0x1E
  delay(10); // Đợi một chút để điện áp ổn định

  // 2. Khởi tạo I2C với chân 17 và 16
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000); // Ép xung bus I2C lên 400kHz để chạy tốc độ cao

  while (!Serial)
    delay(50);

  // 3. Khởi tạo cảm biến (Đã sửa thứ tự tham số: Wire trước, Địa chỉ sau)
  if (!kxAccel.begin(Wire, 0x1E)) 
  {
    Serial.println("Could not communicate with the KX13X");
    while (1);
  }

  Serial.println("Ready.");

  if (kxAccel.softwareReset())
    Serial.println("Reset.");

  delay(10); // Đợi chip ổn định sau khi reset

  // --- THAY ĐỔI CẤU HÌNH TỐC ĐỘ PHẦN CỨNG LÊN 800 HZ ---
  kxAccel.enableAccel(false); // Tắt cảm biến để ghi cấu hình mới

  kxAccel.setRange(SFE_KX132_RANGE16G);
  
  // Đã sửa lỗi: Thư viện SparkFun dùng số 8 làm tham số đại diện cho 800 Hz
  // (Số 6 = 50Hz mặc định, số 7 = 400Hz, số 8 = 800Hz, số 9 = 1600Hz)
  kxAccel.setOutputDataRate(8); 

  kxAccel.enableDataEngine();
  kxAccel.enableAccel(); // Bật lại cảm biến để bắt đầu đo
}

void loop()
{
  if (kxAccel.dataReady())
  {
    kxAccel.getAccelData(&myData);
    Serial.print("X: ");
    Serial.print(myData.xData, 4);
    Serial.print(" Y: ");
    Serial.print(myData.yData, 4);
    Serial.print(" Z: ");
    Serial.print(myData.zData, 4);
    Serial.println();
  }
}