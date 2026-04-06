# 1. 殺掉殘留的 OpenOCD 防止 Port 佔用
sudo killall -9 openocd || true

# 2. 產生編譯配置 (如果 build 資料夾不存在或需要重新掃描檔案)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=MinSizeRel

# 3. 呼叫 cmake 去 build 資料夾執行編譯 (等於你在裡面跑 ninja)
cmake --build build

# 4. 轉檔 (從 ELF 轉成 BIN)
arm-none-eabi-objcopy -O binary build/F103C8T6 build/F103C8T6.bin

# 5. 執行燒錄 (呼叫 build 裡的 flash target)
cmake --build build --target flash
