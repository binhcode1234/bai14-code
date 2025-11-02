# FreeRTOS EventGroup LED Control – STM32F103

## 📌 Giới thiệu
Dự án sử dụng FreeRTOS và EventGroup để điều khiển 3 LED thông qua 1 nút nhấn.  
Mỗi lần nhấn nút, chế độ sẽ thay đổi và các task LED sẽ nháy theo tần số khác nhau.

### Bảng chế độ hoạt động
| Mode | Task chạy | LED | Tần số |
|------|-----------|-----|--------|
| 0 | Không task nào | Tắt hết | — |
| 1 | Task1 | PA1 | Nhanh |
| 2 | Task2 | PA2 | Vừa |
| 3 | Task3 | PA3 | Chậm |
| 4 | Task1 + Task2 + Task3 | PA1 + PA2 + PA3 | Cùng nháy |

---

## ⚙️ Phần cứng
- STM32F103C8T6
- PA1 → LED1  
- PA2 → LED2  
- PA3 → LED3  
- PA0 → Nút nhấn (kéo lên nội – Input Pull-Up)

Kết nối:
```
PA0 ---- Nút nhấn ---- GND
PA1 ---- LED1 + R
PA2 ---- LED2 + R
PA3 ---- LED3 + R
```

---

## 🧠 Nguyên lý hoạt động
- Task_Control đọc nút nhấn và thay đổi biến `mode`.
- Dựa vào mode, Task_Control **Set/Clear bit** trong EventGroup.
- Các task LED sẽ chờ bit tương ứng:
  - BIT_TASK1 → Task1  
  - BIT_TASK2 → Task2  
  - BIT_TASK3 → Task3  
- Khi bit được set → Task LED chạy  
- Khi bit clear → Task LED bị block và dừng nháy

---

---

## 🚀 Cách chạy
1. Import project STM32F1 + FreeRTOS.  
2. Thêm file `main.c` trên.  
3. Build với Keil / CubeIDE / PlatformIO.  
4. Flash vào STM32F103.  
5. Nhấn nút PA0 để đổi chế độ nháy LED.

---

## ✅ Ghi chú
- Sử dụng EventGroup giúp bật/tắt task mà **không cần delete hoặc suspend**.  
- Dễ mở rộng thêm nhiều Task LED hoặc chế độ khác.

---

## 📄 License
MIT License
# BÀI 2 
delay
# STM32F103 – Blink LED Alternating (GPIO + Delay)

## 📌 Giới thiệu
Dự án thực hiện việc nháy **2 LED luân phiên** (LED1 sáng – LED2 tắt, sau đó đảo lại) sử dụng GPIO của STM32F103 và hàm Delay tự tạo bằng vòng lặp `NOP`.

---

## ⚙️ Phần cứng sử dụng
- **MCU**: STM32F103C8T6 (Blue Pill)  
- **LED Output**:
  - PB0 → LED1  
  - PB1 → LED2  

Kết nối LED:
```
PB0 ---- LED1 ---- R ---- GND
PB1 ---- LED2 ---- R ---- GND
```

---

## 🧠 Nguyên lý hoạt động
- Cấu hình PB0 và PB1 làm **Output Push-Pull**.
- Trong vòng lặp:
  - Bật PB0 – Tắt PB1 → Delay 500ms  
  - Tắt PB0 – Bật PB1 → Delay 500ms  
- Dùng vòng lặp `__NOP()` để tạo Delay đơn giản (không phụ thuộc SysTick).



## 🚀 Cách chạy
1. Tạo project STM32F10x Standard Peripheral Library.  
2. Thêm file `main.c` vào project.  
3. Build bằng Keil / STM32CubeIDE / PlatformIO.  
4. Nạp chương trình qua ST-LINK.  
5. Quan sát 2 LED nháy luân phiên mỗi 500ms.

---

## ✅ Ghi chú
- Delay bằng vòng lặp không chính xác tuyệt đối nhưng đủ cho bài học cơ bản.  
- Khi làm dự án thực tế nên dùng SysTick hoặc Timer để tạo delay chuẩn.

---

## 📄 License
MIT License
sleep
# STM32F103 – Blink LED bằng SysTick + Low-power WFI

## 📌 Giới thiệu
Dự án thực hiện việc nháy **2 LED luân phiên** sử dụng **SysTick timer** để tạo delay chính xác 1ms và lệnh **WFI** để đưa MCU vào chế độ tiết kiệm năng lượng trong khi chờ ngắt.

Đây là ví dụ chuẩn để học cách:
- Tạo delay bằng SysTick (không dùng vòng lặp bận)
- Lập trình ISR SysTick_Handler
- Sử dụng WFI để giảm tiêu thụ điện năng

---

## ⚙️ Phần cứng sử dụng
- **MCU**: STM32F103C8T6  
- **LED Output**:
  - PB0 → LED1  
  - PB1 → LED2  

Sơ đồ kết nối LED:
```
PB0 ---- LED1 ---- R ---- GND
PB1 ---- LED2 ---- R ---- GND
```

---

## 🧠 Nguyên lý hoạt động
- **SysTick** được cấu hình tạo ngắt mỗi **1ms**.  
- Mỗi lần SysTick ngắt → biến `tick` tăng lên.  
- Trong vòng lặp chính:
  - MCU vào chế độ tiết kiệm năng lượng với `__WFI()`  
  - Cứ mỗi **500ms**, chương trình đổi trạng thái 2 LED luân phiên.  

Ưu điểm:
✅ Delay chính xác hơn so với delay bằng vòng lặp  
✅ MCU ngủ khi không cần hoạt động → tiết kiệm điện  
✅ Tự học cách xử lý ngắt cơ bản

---


## 🚀 Cách chạy
1. Tạo project STM32F1 (Standard Peripheral Library).  
2. Thay thế file `main.c` bằng mã trên.  
3. Build bằng Keil / STM32CubeIDE / PlatformIO.  
4. Nạp chương trình bằng ST-LINK.  
5. Quan sát 2 LED luân phiên sáng mỗi 500ms.

---

## ✅ Ghi chú
- `SysTick_Config(SystemCoreClock / 1000)` thiết lập ngắt 1ms.  
- `__WFI()` chỉ hoạt động khi global interrupt đang bật (`CPSIE i`).  
- Đây là cách chuẩn để tạo scheduler đơn giản không dùng RTOS.

---

## 📄 License
MIT License
# BAI 3
 - README – STM32F103 Standby Mode + RTC Alarm + UART
- Dự án này sử dụng STM32F103C8T6 để mô phỏng chu trình tiết kiệm năng lượng: MCU chạy 10 giây ở chế độ Active, sau đó vào Standby 10 giây và RTC Alarm sẽ đánh thức MCU. Khi tỉnh dậy, MCU reset và chạy lại từ đầu hàm main(). UART1 dùng để gửi log trạng thái.

1.Giới thiệu
Chương trình gồm hai trạng thái chính: Active và Standby. Lần chạy đầu tiên sẽ cấu hình RTC. Nếu MCU vừa tỉnh từ Standby, chương trình sẽ nhận biết bằng cờ PWR_FLAG_SB và in thông báo.
2.Cách hoạt động
- Lần chạy đầu: cấu hình RTC và đặt counter = 0.
- Tỉnh dậy từ Standby: xóa cờ Standby và in thông báo qua UART.
- ACTIVE 10 giây bằng cách đọc RTC_GetCounter.
- Đặt Alarm sau 10 giây.
- Vào Standby bằng PWR_EnterSTANDBYMode.
- Khi Alarm kích hoạt, MCU reset và quay lại main.
3.Vòng lặp chính
a) ACTIVE 10 giây: gửi log qua UART và chờ bằng RTC counter
b) STANDBY 10 giây: đặt Alarm và nhảy vào Standby
c) Wakeup: RTC Alarm kích hoạt → Reset → chạy lại main
4.Thành phần chính
UART1: PA9 TX, PA10 RX, baud 115200
RTC: dùng LSI (khoảng 40 kHz), prescaler 40000 để tạo 1 giây
Backup domain: cho phép lưu RTC khi Standby
Standby mode: xóa toàn bộ RAM, chỉ giữ RTC và Backup Register

Luồng chương trình
5.MCU reset
→ Kiểm tra có phải vừa tỉnh từ Standby
→ Nếu không thì cấu hình RTC
→ ACTIVE 10 giây
→ Đặt Alarm sau 10 giây
→ Vào Standby
→ RTC Alarm đánh thức
→ MCU reset
→ Quay lại main

Lưu ý
Standby luôn làm MCU reset và mất RAM.
LSI có sai số nên thời gian có thể lệch vài phần trăm.
Phải xóa cờ Wakeup và Standby trước khi vào Standby.
RTC Alarm phải được bật output để có thể đánh thức MCU.

6.Ứng dụng
Thiết bị IoT siêu tiết kiệm năng lượng, bộ đo môi trường, logger chạy chu kỳ, thiết bị sử dụng pin.

7.Yêu cầu phần cứng
STM32F103C8T6 (BluePill)
ST-Link V2
UART USB-TTL để xem log

Thư viện SPL sử dụng
stm32f10x_rcc.h
stm32f10x_gpio.h
stm32f10x_usart.h
stm32f10x_rtc.h
stm32f10x_pwr.h
stm32f10x_bkp.h
misc.h
