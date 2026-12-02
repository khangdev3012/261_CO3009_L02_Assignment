# 261_CO3009_L02_Assignment - Hệ Thống Điều Khiển Đèn Giao Thông Thông Minh và Giám Sát Môi Trường

Dự án Bài tập lớn môn **Vi xử lý - Vi điều khiển (CO3009)** — Học kỳ 261, Lớp L02, Trường Đại học Bách khoa - ĐHQG TP.HCM (HCMUT).

Hệ thống hiện thực bộ điều khiển đèn giao thông ngã tư 2 tuyến đường tích hợp cảm biến nhiệt độ, độ ẩm **DHT20** và màn hình **LCD1602 I2C** trên vi điều khiển **STM32F103RBT6 (XNUCLEO-F103RB)**. Phần mềm được xây dựng theo kiến trúc phân lớp 4 tầng, vận hành trên **Bộ lập lịch hợp tác $O(1)$ (Cooperative Scheduler)** và mô hình **Máy trạng thái hữu hạn (FSM)** tách biệt hoàn toàn khỏi phần cứng.

---

## Tính năng chính

* **Bộ lập lịch hợp tác $O(1)$ (`scheduler`):** Quản lý tác vụ theo cấu trúc danh sách hiệu số (*Delta-list*) đã sắp xếp, đảm bảo hàm cập nhật ngắt `SCH_Update()` thực thi với độ phức tạp hằng số $O(1)$, hỗ trợ tác vụ định kỳ, tác vụ chạy một lần (*one-shot*) và bảo vệ vùng găng bằng thanh ghi `PRIMASK`.
* **5 chế độ vận hành linh hoạt:**
  * **Chế độ Tự động (`MODE_NORMAL`):** Điều phối chu trình 4 pha tuần tự giữa 2 tuyến đường theo nhịp 1 giây, tự động khóa chéo an toàn và hiển thị thời gian đếm ngược cùng thông số môi trường lên LCD.
  * **3 Chế độ Cấu hình thời gian (`MODE_TUNING_RED / YELLOW / GREEN`):** Nhấp nháy đèn đang chỉnh ở tần số 2 Hz, hỗ trợ nhấn đơn hoặc nhấn giữ $\ge 1\text{s}$ để tăng/giảm nhanh giá trị, tự động cân bằng ràng buộc $T_{\text{Red}} = T_{\text{Green}} + T_{\text{Yellow}}$ khi lưu và tự thoát về chế độ tự động sau 15 giây không thao tác.
  * **Chế độ Thủ công (`MODE_MANUAL`):** Cho phép người vận hành đảo chiều ưu tiên giữa hai tuyến đường bằng nút nhấn, tích hợp pha **đèn Vàng quá độ an toàn** kéo dài `g_time_yellow` giây trước khi chuyển sang đèn Xanh.
* **Khôi phục mặc định khẩn cấp:** Nút nhấn `USER_BTN` (`PC13`) đưa toàn bộ thông số thời gian và trạng thái hệ thống về cấu hình gốc ngay lập tức từ bất kỳ chế độ nào.
* **Giám sát môi trường thời gian thực:** Đọc dữ liệu nhiệt độ và độ ẩm từ cảm biến **DHT20** qua giao tiếp I2C1 kèm kiểm tra toàn vẹn dữ liệu bằng mã **CRC-8**.

---

## Phần cứng & Sơ đồ kết nối chân (Pinout)

* **Vi điều khiển:** STMicroelectronics **XNUCLEO-F103RB** (`STM32F103RBT6`, ARM Cortex-M3, 64 MHz)
* **Bo mở rộng:** Grove Base Shield v2
* **Nạp & Debug:** ST-Link V2-1 qua giao thức Serial Wire Debug (`PA13`/SWDIO, `PA14`/SWCLK — giải phóng chân `PB3` khỏi JTAG)

| Ngoại vi / Module | Chân / Cổng Grove | Chân MCU (STM32F103RB) | Chế độ cấu hình / Ghi chú |
| :--- | :--- | :--- | :--- |
| **Đèn giao thông Tuyến 1** | `D3 - D4` | `PB3` (`TL1_1`), `PB5` (`TL1_2`) | GPIO Output Push-Pull (Mã hóa 2-bit: Đỏ / Vàng / Xanh) |
| **Đèn giao thông Tuyến 2** | `D5 - D6` | `PB4` (`TL2_1`), `PB10` (`TL2_2`) | GPIO Output Push-Pull (Mã hóa 2-bit: Đỏ / Vàng / Xanh) |
| **Module Nút nhấn 1** | `D7 - D8` | `PA8` (`BTN_ID_1`), `PA9` (`BTN_ID_2`) | GPIO Input Pull-up (Active Low — Mode & +/Manual) |
| **Module Nút nhấn 2** | `D9 - D10` | `PC7` (`BTN_ID_3`), `PB6` (`BTN_ID_4`) | GPIO Input Pull-up (Active Low — Save & -) |
| **Nút nhấn khôi phục** | `USER_BTN` | `PC13` (`BTN_ID_USER`) | GPIO Input (Active Low — Reset mặc định khẩn cấp) |
| **LED báo trạng thái** | On-board / D13 | `PA5` (`LD2`), `PC9` (`PC9_LED`) | GPIO Output Push-Pull |
| **Cảm biến DHT20** | `I2C1` | `PB8` (`SCL`), `PB9` (`SDA`) | I2C1 Standard Mode 100 kHz — Địa chỉ 7-bit: `0x38` (`0x70`) |
| **Màn hình LCD1602 I2C** | `I2C1` | `PB8` (`SCL`), `PB9` (`SDA`) | PCF8574 — Địa chỉ 7-bit: `0x27` (`0x4E`), 2 dòng $\times$ 16 ký tự |
| **Bộ định thời hệ thống** | Internal Timer | `TIM2` | Ngắt định thời chu kỳ **10 ms** (tần số 100 Hz) |

---

## Kiến trúc phần mềm phân lớp

Mã nguồn được tổ chức nghiêm ngặt theo 4 tầng độc lập, đảm bảo tầng ứng dụng (FSM) không chứa bất kỳ lời gọi trực tiếp nào tới thư viện `STM32 HAL`:

1. **Lớp 4 — Ứng dụng & Máy trạng thái (`Application / FSM Layer`):**
   * `fsm_mode.h/.c`: Bộ điều phối tổng quát 5 chế độ, xử lý chuyển đổi vòng tròn qua `BTN_ID_1`, nút khôi phục `BTN_ID_USER`, tự thoát sau 15 giây (`TIMER_AUTO_EXIT`) và làm tươi LCD mỗi 200 ms.
   * `fsm_automatic.h/.c`: Hiện thực 4 pha đèn giao thông tự động (`MODE_NORMAL`).
   * `fsm_tuning.h/.c`: Hiện thực điều chỉnh thông số thời gian đèn Đỏ, Vàng, Xanh kèm tự động cân bằng chu kỳ.
   * `fsm_manual.h/.c`: Hiện thực điều khiển thủ công với máy trạng thái con chèn pha đèn Vàng quá độ.
   * `global.h/.c` & `main.c`: Lưu trữ biến trạng thái dùng chung và vòng lặp điều phối `SCH_Dispatch_Tasks()`.
2. **Lớp 3 — Bộ lập lịch hợp tác $O(1)$ (`Cooperative Scheduler Layer`):**
   * `scheduler.h/.c`: Quản lý hàng đợi tác vụ theo Delta-list, cập nhật tick trong ngắt `TIM2` và thực thi tác vụ trong `while(1)`.
3. **Lớp 2 — Module phụ trợ & Driver (`Auxiliary & Driver Layer`):**
   * `software_timer.h/.c`: Cung cấp 5 kênh định thời phần mềm độc lập.
   * `button.h/.c`: Lọc chống dội 3 mẫu liên tiếp (30 ms) và nhận diện nhấn giữ $\ge 1\text{s}$.
   * `traffic_light.h/.c`: Giải mã tín hiệu điều khiển 2-bit và áp đặt khóa chéo chống xung đột pha Xanh.
   * `dht20.h/.c` & `lcd.h/.c`: Driver giao tiếp cảm biến nhiệt độ/độ ẩm và màn hình LCD1602 qua I2C1.
4. **Lớp 1 — Phần cứng & Thư viện STM32 HAL (`Hardware / HAL Layer`):**
   * Quản lý ngoại vi `TIM2`, `GPIO` (Ports A, B, C) và `I2C1` thông qua STM32Cube HAL.

---

## Cấu trúc thư mục

```text
261_CO3009_L02_Assignment/
├── Assignment/
│   ├── Core/
│   │   ├── Inc/
│   │   │   ├── main.h
│   │   │   ├── global.h
│   │   │   ├── scheduler.h
│   │   │   ├── software_timer.h
│   │   │   ├── button.h
│   │   │   ├── traffic_light.h
│   │   │   ├── dht20.h
│   │   │   ├── lcd.h
│   │   │   ├── fsm_mode.h
│   │   │   ├── fsm_automatic.h
│   │   │   ├── fsm_tuning.h
│   │   │   └── fsm_manual.h
│   │   └── Src/
│   │       ├── main.c
│   │       ├── global.c
│   │       ├── scheduler.c
│   │       ├── software_timer.c
│   │       ├── button.c
│   │       ├── traffic_light.c
│   │       ├── dht20.c
│   │       ├── lcd.c
│   │       ├── fsm_mode.c
│   │       ├── fsm_automatic.c
│   │       ├── fsm_tuning.c
│   │       └── fsm_manual.c
│   ├── Drivers/
│   └── Assignment.ioc
└── README.md
```

---

## Hướng dẫn vận hành

### Bảng chức năng nút nhấn

| Nút nhấn | Chế độ Tự động (`MODE_NORMAL`) | Chế độ Cấu hình (`MODE_TUNING_*`) | Chế độ Thủ công (`MODE_MANUAL`) |
| :--- | :--- | :--- | :--- |
| **`BTN_ID_1`** | Chuyển sang `MODE_TUNING_RED` | Chuyển vòng: `RED` $\rightarrow$ `YELLOW` $\rightarrow$ `GREEN` $\rightarrow$ `MANUAL` | Quay về `MODE_NORMAL` |
| **`BTN_ID_2`** | *Không tác dụng* | **Nhấn đơn:** Tăng `+1s`<br>**Nhấn giữ $\ge 1\text{s}$:** Tăng nhanh mỗi 200 ms | Đảo chiều ưu tiên giữa Tuyến 1 và Tuyến 2 (qua pha đèn Vàng an toàn) |
| **`BTN_ID_3`** | *Không tác dụng* | Lưu giá trị mới & tự cân bằng $T_{\text{Red}} = T_{\text{Green}} + T_{\text{Yellow}}$ | *Không tác dụng* |
| **`BTN_ID_4`** | *Không tác dụng* | **Nhấn đơn:** Giảm `-1s`<br>**Nhấn giữ $\ge 1\text{s}$:** Giảm nhanh mỗi 200 ms | *Không tác dụng* |
| **`BTN_ID_USER`** | Khôi phục mặc định & khởi động lại chu trình | Khôi phục mặc định & quay về `MODE_NORMAL` | Khôi phục mặc định & quay về `MODE_NORMAL` |

### Định dạng hiển thị trên LCD1602

* **Chế độ Tự động (`MODE_NORMAL`):**
  * Dòng 1: `AUTO R1:05 R2:08` (Thời gian đếm ngược còn lại của Tuyến 1 và Tuyến 2)
  * Dòng 2: `T:29.5C H:68.2%` (Hoặc `DHT20: READING..` khi đang khởi tạo cảm biến)
* **Chế độ Cấu hình (`MODE 2 / 3 / 4`):**
  * Dòng 1: `MODE 2: CFG RED` / `MODE 3: CFG YEL` / `MODE 4: CFG GR`
  * Dòng 2: `SET:08s (CUR:05)` (Giá trị tạm đang chỉnh và giá trị hiện hành đã lưu)
* **Chế độ Thủ công (`MODE 5`):**
  * Dòng 1: `MODE 5: MANUAL`
  * Dòng 2: `R1-GREEN R2-RED` hoặc `R1-RED R2-GREEN`

---

## Hướng dẫn biên dịch & nạp chương trình

1. Mở **STM32CubeIDE** (phiên bản 1.15+ hoặc 2.x).
2. Chọn **File $\rightarrow$ Open Projects from File System...**, trỏ đường dẫn tới thư mục `261_CO3009_L02_Assignment/Assignment`.
3. Nhấn **Project $\rightarrow$ Build Project** (`Ctrl + B`) để biên dịch mã nguồn.
4. Kết nối bo mạch **XNUCLEO-F103RB** với máy tính qua cáp USB Mini-B (ST-Link V2-1).
5. Nhấn **Run $\rightarrow$ Run** (`Ctrl + F11`) để nạp firmware và khởi chạy hệ thống.
