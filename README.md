
# 基於 STM32 的自動澆水系統
## 硬體接線圖
![](/image/AutoDrop.drawio.png)

## 實作方法
使用 FreeRTOS 實現感測器採樣、啟動馬達、顯示狀態及設定濕度多種同步任務。

設計 FSM (有限狀態機) 管理濕度邏輯、導入 IWDG 看門狗確保硬體無人看管下穩定運行。

透過 I2C 協議 整合 PCF8574 擴展驅動 LCD 2004，
實作選單式 UI，支援使用者自定義濕度閾值。

硬體使用 STM32F103、PCF8574、LCD 2004A，
濕度感測器使用電阻式類比輸入，所以如果硬體有變動，
程式碼需要調整一下。

還有接上幫浦的時候，要記得給幫浦獨立電源，
否則只接燒錄器，電壓可能會太低不能驅動。


## 編譯步驟
```
## 1. 刪除舊 build
rm -rf build

## 2.  及 殺掉殘留的 OpenOCD 防止 Port 佔用
sudo killall -9 openocd || true

## 3. 產生編譯配置
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel

## 4. 呼叫 cmake 去 build 資料夾執行編譯
cmake --build build

## 5. 轉檔 (從 ELF 轉成 BIN)
arm-none-eabi-objcopy -O binary build/F103C8T6 build/F103C8T6.bin

## 6. 燒錄
cmake --build build --target flash
```