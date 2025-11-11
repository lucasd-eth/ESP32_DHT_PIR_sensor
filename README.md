# ESP32 DHT22 + PIR (ngắn)

Firmware ngắn cho ESP32 đọc DHT22 (nhiệt độ, độ ẩm) và PIR (phát hiện chuyển động). Kết quả hiển thị trên LCD 16x2 (I2C) và ghi log ra Serial. LED báo hiệu bật khi có chuyển động.



Nội dung chính:
- Đọc DHT22 định kỳ (mặc định ~2.5s) → hiển thị Temp (°C) và Humidity (%) trên LCD.
- PIR phát hiện chuyển động → bật LED (GPIO 2) và ghi: `[PIR] Motion detected! LED ON`.
- Ghi log nhiệt/độ ẩm: `[DHT] Temperature: 23.4*C | Humidity: 55.2%`.

Kết nối (theo project):
- DHT22 data → GPIO 13
- PIR signal → GPIO 15
- LED → GPIO 2 (kèm điện trở)
- LCD I2C → SDA/SCL, địa chỉ 0x27

Build & chạy (VSCode + PlatformIO+ Wokwi):
```cmd
cd /d "e:\FILEMANAGEMENT_PC\_WORKSPACE\PROGRESS\iot_workspace\IOT20251\ESP32_DHT_PIR_sensor"
pio run
```

![Khi không phát hiện chuyển động.](image.png)
![Khi phát hiện chuyển động.](image-1.png)

