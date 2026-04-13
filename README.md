# SmartHome ESP32 + ThingSpeak

Hệ thống giám sát và điều khiển thiết bị trong nhà qua Internet sử dụng ESP32 và ThingSpeak.

---

## Mục tiêu

- Giám sát dữ liệu cảm biến (nhiệt độ, độ ẩm, ánh sáng, chuyển động) theo thời gian thực
- Lưu trữ và visualize dữ liệu trên ThingSpeak Cloud
- Điều khiển thiết bị từ xa (relay → đèn, quạt) qua Web/App
- Tự động hóa theo rule (nếu nhiệt độ > X → bật quạt, v.v.)

---

## Kiến trúc hệ thống

```
[DHT22] ──┐
[PIR]  ──┤
[LDR]  ──┤──→ ESP32 ──WiFi──→ ThingSpeak Cloud ──→ Dashboard (Web/App)
[Relay]──┘         ↑
                   └─────────── User Control (HTTP/MQTT)
```

### Thành phần

| Thành phần | Chi tiết |
|---|---|
| MCU | ESP32 (WiFi built-in) |
| Cảm biến nhiệt độ/độ ẩm | DHT22 (hoặc DHT11) |
| Cảm biến chuyển động | PIR HC-SR501 |
| Cảm biến ánh sáng | LDR + điện trở phân áp |
| Điều khiển thiết bị | Module Relay 1/2/4 kênh |
| Cloud | ThingSpeak |
| Giao thức | HTTP REST + MQTT |
| Ngôn ngữ | C++ (Arduino framework) |

---

## Sơ đồ chân (Pin Mapping)

| Thiết bị | ESP32 GPIO |
|---|---|
| DHT22 DATA | GPIO 4 |
| PIR OUT | GPIO 14 |
| LDR (ADC) | GPIO 34 |
| Relay 1 (Đèn) | GPIO 26 |
| Relay 2 (Quạt) | GPIO 27 |
| LED trạng thái | GPIO 2 (built-in) |

---

## Cấu trúc thư mục

```
smarthome/
├── firmware/                    # Code cho ESP32
│   ├── smarthome/
│   │   ├── smarthome.ino        # File chính Arduino
│   │   ├── config.h             # WiFi credentials, ThingSpeak API keys
│   │   ├── sensors.h / .cpp     # Đọc DHT22, PIR, LDR
│   │   ├── actuators.h / .cpp   # Điều khiển relay
│   │   ├── thingspeak.h / .cpp  # Gửi/nhận dữ liệu ThingSpeak
│   │   ├── automation.h / .cpp  # Logic tự động hóa
│   │   └── webserver.h / .cpp   # Web server nội bộ (optional)
│   └── libraries.txt            # Danh sách thư viện cần cài
├── dashboard/                   # Web dashboard (optional, nếu không dùng ThingSpeak UI)
│   ├── index.html
│   ├── style.css
│   └── app.js
├── docs/
│   ├── wiring_diagram.md        # Sơ đồ đấu dây
│   └── thingspeak_setup.md      # Hướng dẫn cấu hình ThingSpeak
└── README.md
```

---

## Kế hoạch thực hiện

### Phase 1 — Hardware & Môi trường (Ngày 1–2)

- [ ] Chuẩn bị linh kiện: ESP32, DHT22, PIR, LDR, Relay module, breadboard, dây nối
- [ ] Cài đặt Arduino IDE + ESP32 board support
- [ ] Cài thư viện cần thiết:
  - `DHT sensor library` (Adafruit)
  - `Adafruit Unified Sensor`
  - `ThingSpeak` (MathWorks)
  - `PubSubClient` (MQTT, nếu dùng)
- [ ] Đấu dây theo sơ đồ pin mapping
- [ ] Test từng cảm biến riêng lẻ (sketch đơn giản)

### Phase 2 — ThingSpeak Setup (Ngày 2–3)

- [ ] Tạo tài khoản ThingSpeak tại [thingspeak.com](https://thingspeak.com)
- [ ] Tạo Channel với các fields:
  - Field 1: Temperature (°C)
  - Field 2: Humidity (%)
  - Field 3: Light Level (%)
  - Field 4: Motion Detected (0/1)
  - Field 5: Relay 1 Status (0/1)
  - Field 6: Relay 2 Status (0/1)
- [ ] Lưu **Write API Key** và **Read API Key**
- [ ] Tạo **ThingHTTP** hoặc **React App** để điều khiển relay qua ThingSpeak
- [ ] Test gửi dữ liệu thủ công bằng curl/Postman

### Phase 3 — Firmware cơ bản (Ngày 3–5)

- [ ] Viết `config.h` với WiFi credentials và API keys
- [ ] Kết nối WiFi, xử lý reconnect tự động
- [ ] Đọc DHT22 → gửi Temperature + Humidity lên ThingSpeak (mỗi 15–20s)
- [ ] Đọc LDR → gửi Light Level
- [ ] Đọc PIR → gửi Motion status
- [ ] Điều khiển relay thủ công qua Serial Monitor
- [ ] LED built-in nhấp nháy khi gửi data thành công

### Phase 4 — Remote Control (Ngày 5–7)

- [ ] Đọc trạng thái relay từ ThingSpeak (polling hoặc MQTT subscribe)
- [ ] Cho phép bật/tắt relay từ ThingSpeak dashboard
- [ ] Xây dựng Web server nội bộ trên ESP32 (optional — điều khiển trong LAN không cần Internet)
- [ ] API endpoints nội bộ:
  - `GET /status` → JSON trạng thái tất cả cảm biến + relay
  - `POST /relay/1/on` / `POST /relay/1/off`

### Phase 5 — Automation (Ngày 7–9)

- [ ] Viết engine rule đơn giản trong firmware:
  - Nếu `temperature > 35°C` → bật Relay 2 (quạt)
  - Nếu `lightLevel < 20%` → bật Relay 1 (đèn)
  - Nếu `motion == true` sau 10pm → gửi alert lên ThingSpeak
- [ ] Cho phép enable/disable automation qua ThingSpeak field
- [ ] ThingSpeak **ThingSpeak React** (cloud-side trigger) làm backup rule

### Phase 6 — Dashboard & Hoàn thiện (Ngày 9–12)

- [ ] Cấu hình ThingSpeak Visualizations:
  - Gauge: nhiệt độ, độ ẩm
  - Chart: lịch sử nhiệt độ 24h
  - Numeric: trạng thái relay
- [ ] (Optional) Tạo web dashboard riêng đọc ThingSpeak Read API
- [ ] Thêm OTA update (ArduinoOTA) để upload firmware không cần cắm dây
- [ ] Xử lý edge case: mất WiFi, ThingSpeak timeout, cảm biến lỗi
- [ ] Viết tài liệu hoàn chỉnh

---

## Cấu hình ThingSpeak

### Channel Fields

| Field | Tên | Đơn vị |
|---|---|---|
| Field 1 | Temperature | °C |
| Field 2 | Humidity | % |
| Field 3 | Light Level | % (0–100) |
| Field 4 | Motion | 0 = No, 1 = Detected |
| Field 5 | Relay 1 (Đèn) | 0 = OFF, 1 = ON |
| Field 6 | Relay 2 (Quạt) | 0 = OFF, 1 = ON |

### Gửi dữ liệu (HTTP GET)

```
GET https://api.thingspeak.com/update?api_key=<WRITE_KEY>&field1=25.3&field2=60
```

### Đọc dữ liệu gần nhất (HTTP GET)

```
GET https://api.thingspeak.com/channels/<CHANNEL_ID>/feeds/last.json?api_key=<READ_KEY>
```

---

## Thư viện Arduino cần cài

```
DHT sensor library       — Adafruit
Adafruit Unified Sensor  — Adafruit
ThingSpeak               — MathWorks
PubSubClient             — Nick O'Leary (nếu dùng MQTT)
ArduinoJson              — Benoit Blanchon
```

Cài qua **Arduino IDE → Tools → Manage Libraries**.

---

## Biến môi trường / Config

Tạo file `firmware/smarthome/config.h`:

```cpp
#pragma once

// WiFi
#define WIFI_SSID     "your_wifi_ssid"
#define WIFI_PASSWORD "your_wifi_password"

// ThingSpeak
#define TS_WRITE_API_KEY  "your_write_api_key"
#define TS_READ_API_KEY   "your_read_api_key"
#define TS_CHANNEL_ID     123456

// Pins
#define PIN_DHT       4
#define PIN_PIR       14
#define PIN_LDR       34
#define PIN_RELAY1    26
#define PIN_RELAY2    27

// Thresholds (Automation)
#define TEMP_THRESHOLD    35.0   // °C — bật quạt
#define LIGHT_THRESHOLD   20.0   // % — bật đèn

// Interval
#define SEND_INTERVAL_MS  15000  // 15 giây
```

> **Lưu ý:** Không commit `config.h` lên git nếu chứa credentials thật. Thêm vào `.gitignore`.

---

## Automation Rules

| Điều kiện | Hành động |
|---|---|
| `temperature > 35°C` | Bật Relay 2 (quạt) |
| `temperature < 30°C` | Tắt Relay 2 (quạt) |
| `lightLevel < 20%` | Bật Relay 1 (đèn) |
| `lightLevel > 50%` | Tắt Relay 1 (đèn) |
| `motion == true` | Ghi log lên ThingSpeak |

---

## Tài liệu tham khảo

- [ThingSpeak Documentation](https://www.mathworks.com/help/thingspeak/)
- [ESP32 Arduino Core](https://github.com/espressif/arduino-esp32)
- [DHT Library (Adafruit)](https://github.com/adafruit/DHT-sensor-library)
- [ThingSpeak Arduino Library](https://github.com/mathworks/thingspeak-arduino)
