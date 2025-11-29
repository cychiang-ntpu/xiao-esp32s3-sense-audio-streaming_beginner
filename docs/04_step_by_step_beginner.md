
# XIAO ESP32-S3 Sense 初學者完整手把手教學

本教學適合：**第一次接觸 ESP32 / Arduino 的初學者**
目標：
- 使用 XIAO ESP32-S3 Sense 板載麥克風
- 透過 Wi-Fi 串流語音
- 可選擇：
  - 傳到電腦用 UDP 錄音
  - 或傳到手機（熱點模式）用 VLC 聽串流

---

## 一、你需要準備的東西（硬體）

1. ✅ XIAO ESP32-S3 Sense 一塊
2. ✅ USB-C 傳輸線一條（一定要是「可傳資料」的）
3. ✅ 一台電腦（Windows / macOS 都可）
4. ✅ 一支手機（要開熱點和裝 VLC）

不需要任何外接麥克風，Sense 板子已內建麥克風。

---

## 二、安裝 Arduino IDE（開發工具）

1. 開啟瀏覽器，到：
   https://www.arduino.cc/en/software
2. 下載 Arduino IDE 2.x 版本
3. 安裝並開啟

---

## 三、安裝 ESP32 與 XIAO 開發板支援

1. 開啟 Arduino IDE
2. 點選：
   檔案 → 偏好設定 → 額外開發板管理員網址
3. 加入以下網址（若已有其他網址可用逗號分隔）：

   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

4. 點選：工具 → 開發板 → 開發板管理員
5. 搜尋並安裝：ESP32 by Espressif Systems
6. 搜尋並安裝：Seeed XIAO ESP32S3

---

## 四、選擇正確開發板與序列埠

1. 插入 XIAO ESP32-S3 Sense
2. 工具 → 開發板 → 選擇：
   Seeed XIAO ESP32S3 Sense
3. 工具 → 連接埠 → 選擇出現的新 COM 埠

---

## 五、測試範例 1：UDP 傳到電腦錄音

### 1️⃣ 開啟韌體

開啟檔案：
firmware/xiao_sense_udp_pcm/xiao_sense_udp_pcm.ino

### 2️⃣ 修改 Wi-Fi 參數

```cpp
const char* ssid = "你的WiFi名稱";
const char* password = "你的WiFi密碼";
const char* udpHost = "你的電腦IP";
```

### 3️⃣ 查詢電腦 IP

Windows：
```
ipconfig
```

Mac：
```
ifconfig
```

### 4️⃣ 上傳程式

點擊 Arduino IDE 左上角：
✅ → 編譯
➡️ → 上傳

完成後開啟：工具 → 序列監控視窗（115200）
看到 IP 即成功。

### 5️⃣ 電腦端開始錄音

```bash
cd pc_tools
python udp_record.py
```

說話幾秒鐘後按 Ctrl + C 停止。
播放檔案：xiao_sense_udp_record.wav

---

## 六、測試範例 2：手機當熱點 + VLC 串流

### 1️⃣ 手機開啟個人熱點

記住：
- 熱點名稱（SSID）
- 密碼

### 2️⃣ 修改韌體

開啟：
firmware/xiao_sense_http_vlc/xiao_sense_http_vlc.ino

```cpp
const char* ssid = "你的手機熱點名稱";
const char* password = "你的手機熱點密碼";
```

### 3️⃣ 上傳後查看 IP

序列監控視窗會顯示：
```
XIAO IP address: 192.168.xxx.xxx
```

### 4️⃣ 手機開啟 VLC

1. 開啟 VLC App
2. 選擇：開啟網路串流
3. 輸入：
```
http://剛剛看到的IP:8080/audio
```
4. 按播放即可即時聽到麥克風聲音

---

## 七、常見問題（FAQ）

❓ 找不到 COM Port？
→ 換 USB 線，確認是資料線。

❓ 上傳失敗？
→ 先按下 Sense 板子上的 Reset 再上傳。

❓ VLC 沒聲音？
→ 確認手機與開發板在同一個 Wi-Fi 熱點下。

---

## 八、下一步可以學什麼？

✅ 加第二顆 I2S 麥克風 → 雙聲道
✅ 即時語音分析（RMS / VAD / MFCC）
✅ 串流到 VoiceBank 伺服器
✅ 加相機做「語音 + 嘴型辨識」

---

本教學為 NTPU VoiceBank / IoT 語音串流基礎教材版本。
