# Hệ thống đèn giao thông 2 tuyến đường trên XNUCLEO-F103RB

Bài tập lớn môn **Vi xử lý – Vi điều khiển (CO3009)**
Trường Đại học Bách Khoa – ĐHQG TP.HCM, Khoa Khoa học và Kỹ thuật Máy tính

- Giảng viên hướng dẫn: TS. Lê Trọng Nhân
- Lớp: L01 – Nhóm: 855-363-587

## Thành viên

| STT | Họ và tên | MSSV | Nhiệm vụ phụ trách |
|-----|-----------|------|--------------------|
| 1 | Trần Minh Quang | 2412855 | Cấu hình dự án (chân, TIM2 10 ms, I2C1, IWDG), scheduler, software timer, timing, traffic light (khóa an toàn), watchdog, khung `main.c`; quản lý repo, review Pull Request |
| 2 | Nguyễn Trung Nguyên | 2412363 | Máy trạng thái: `fsm_state`, `fsm_mode`, `fsm_automatic`, `fsm_manual`, `fsm_tuning` |
| 3 | Nguyễn Hứa Minh Phát | 2412587 | Tài liệu thiết kế (đặc tả, use-case, activity, sequence, class diagram, FSM), button, DHT20, LCD I2C, display, led_status |

## Giới thiệu

Dự án hiện thực hệ thống đèn giao thông cho ngã tư gồm 2 tuyến đường trên mạch **XNUCLEO-F103RB** (STM32F103RB, clock HSI 8 MHz). Toàn bộ hệ thống chạy trên một **cooperative scheduler O(1)** tự hiện thực (tick 10 ms từ TIM2), các chế độ hoạt động được điều khiển bằng **máy trạng thái (FSM)**. FSM chỉ gọi API của module, không truy xuất trực tiếp phần cứng.

## Chức năng

| Chức năng | Mô tả | Nút nhấn |
|-----------|-------|----------|
| Chế độ tự động | 2 tuyến chạy luân phiên R1G2 → R1Y2 → G1R2 → Y1R2; LCD hiện màu và số giây còn lại | Mặc định sau khởi động 3 s; D7 sang bằng tay |
| Chế độ bằng tay | Giữ tuyến đang Xanh; mỗi lần đổi lane, tuyến đang Xanh qua Vàng 3 s rồi mới đổi | D8 đổi lane; D7 sang chỉnh thời gian |
| Chế độ chỉnh thời gian | Chỉnh Xanh rồi Vàng, Đỏ tự tính = Xanh + Vàng (≤ 99 s); cặp đèn đang chỉnh nháy 2 Hz | D8/D9 tăng/giảm; D10 bước ±1/±10; PC13 chuyển cặp/lưu; D7 thoát |
| Nhiệt độ, độ ẩm | Đọc DHT20 mỗi 2 s (không chặn CPU), kiểm tra CRC; lỗi 3 lần liên tiếp hiện `--.-` | Tự động |
| Đổi dòng 2 LCD *(mở rộng)* | Chuyển giữa nhiệt độ – độ ẩm và thời gian đang dùng `R:05 Y:02 G:03` | D8 ở chế độ tự động |
| Nhấn giữ, bước ±10 *(mở rộng)* | Giữ > 1 s thì tự tăng/giảm mỗi 200 ms | Giữ D8/D9; D10 |
| Khóa an toàn đèn *(mở rộng)* | Tự đưa 2 tuyến về Đỏ nếu có yêu cầu cho 2 tuyến cùng được đi | Tự động |
| Watchdog *(mở rộng)* | IWDG reset MCU nếu treo quá 2 s; sau reset LD1 nháy 5 lần | Tự động |

## Phần cứng

| Thiết bị | Chân Arduino | Chân STM32 | Chế độ |
|----------|--------------|------------|--------|
| Đèn giao thông 1 | D3, D4 | PB3, PB5 | Output PP |
| Đèn giao thông 2 | D5, D6 | PB4, PB10 | Output PP |
| Nút nhấn 1, 2 | D7, D8 | PA8, PA9 | Input, pull-up |
| Nút nhấn 3, 4 | D9, D10 | PC7, PB6 | Input, pull-up |
| Nút USER | – | PC13 | Input |
| LED trên mạch | – | PC9 (LD1), PA5 (LD2) | Output PP — LD1 báo watchdog reset, LD2 dự phòng |
| LCD 1602 + PCF8574 | – | PB8 (SCL), PB9 (SDA) | I2C1 100 kHz, tự dò địa chỉ |
| DHT20 | – | PB8 (SCL), PB9 (SDA) | I2C1, địa chỉ 0x38 |

## Cấu trúc thư mục

```
extended-traffic-light-system/
├── Core/
│   ├── Inc/            # header: scheduler, software_timer, button, traffic_light, timing,
│   │                   #         led_status, watchdog, lcd_i2c, dht20, display, fsm_*
│   ├── Src/            # mã nguồn tương ứng + main.c, stm32f1xx_it.c
│   └── Startup/
├── Drivers/            # CMSIS + STM32F1xx HAL (CubeMX sinh)
├── Design/             # tài liệu thiết kế (đặc tả, các diagram, FSM)
├── Verification/       # Test Plan, Test Case
├── extended-traffic-light-system.ioc
├── STM32F103RBTX_FLASH.ld
└── README.md
```

| Lớp | Module |
|-----|--------|
| Ứng dụng | `fsm_mode` (gọi 3 FSM), `fsm_automatic`, `fsm_manual`, `fsm_tuning`, `fsm_state`, `timing`, `display` |
| Scheduler | `scheduler` — `SCH_Update()` trong ngắt TIM2, `SCH_Dispatch_Tasks()` trong `while(1)` |
| Driver / module | `software_timer`, `button`, `traffic_light`, `led_status`, `watchdog`, `lcd_i2c`, `dht20` |

## Build và nạp chương trình

1. Cài **STM32CubeIDE**.
2. Clone repo:
   ```bash
   git clone https://github.com/qanetta/extended-traffic-light-system.git
   ```
3. STM32CubeIDE → **File → Open Projects from File System…** → chọn thư mục repo.
4. Cấu hình đã có sẵn trong `.ioc`: board NUCLEO-F103RB (tương thích XNUCLEO-F103RB), SYS → Debug: Serial Wire, TIM2 Prescaler 7999 / Period 9 (tick 10 ms), IWDG /256 Reload 312 (~2 s).
5. **Project → Build Project** (Ctrl + B), cắm board qua USB (ST-LINK) và bấm **Run**.

## Hướng dẫn vận hành

- **Khởi động:** 2 tuyến Đỏ, LCD hiện `MCU Assignment` / `Traffic Light` trong 3 s rồi tự vào chế độ tự động.
- **Tự động:** LCD dòng 1 dạng `L1:R 07 L2:G 05`. Nhấn **D8** để đổi dòng 2 giữa nhiệt độ – độ ẩm và thời gian đang dùng.
- **D7 → bằng tay:** nhấn **D8** để đổi lane (tuyến đang Xanh qua Vàng 3 s rồi đổi).
- **D7 lần nữa → chỉnh thời gian:** cặp Đỏ – Xanh nhấp nháy; **D8/D9** tăng/giảm (giữ để chạy nhanh), **D10** đổi bước ±1/±10; **PC13** sang chỉnh Vàng, **PC13** lần nữa để lưu (LCD hiện `SAVED!` 2 s rồi về tự động).
- Đang chỉnh mà nhấn **D7** thì thoát về tự động, không lưu.
- **LD1 nháy 5 lần lúc khởi động:** hệ thống vừa được watchdog reset do treo quá 2 s.

## Quy ước làm việc nhóm

**Nhánh**

| Nhánh | Vai trò |
|-------|---------|
| `main` | Bản ổn định, dùng để nộp bài |
| `dev` | Gom và kiểm thử các tính năng đã hoàn thành |
| `feature/<ten>` | Mỗi phần việc một nhánh, tách từ `dev` |

Quy trình: `feature/*` → Pull Request → `dev` → (ổn định) → `main`. Mỗi thành viên commit bằng tài khoản GitHub của chính mình.

**Đặt tên**

- File: chữ thường, nối bằng gạch dưới, mỗi module một cặp `.h/.c` (ví dụ `fsm_automatic.c`, `lcd_i2c.c`).
- Hàm public: `Module_Method()` (ví dụ `Traffic_SetBoth`, `FsmAuto_Run`, `Timer_IsExpired`); hàm và biến private khai báo `static`, tên chữ thường.
- Hằng số, macro viết hoa (`TIMER_STATE`); trạng thái dạng `<CHẾ ĐỘ>_<ĐÈN TUYẾN 1><ĐÈN TUYẾN 2>` (ví dụ `AUTO_RED1_GREEN2`).
- Hạn chế biến toàn cục: dữ liệu của module là `static`, truy cập qua getter/setter.

**Thông điệp commit** (Conventional Commits): `<loại>(<phạm vi>): <mô tả ngắn>`, với loại là `feat`, `fix`, `refactor`, `test`, `docs`, `chore`.
Ví dụ: `feat(scheduler): add one-shot task support`

## Tài liệu

- Báo cáo bài tập lớn: `CO3009_2412855_2412363_2412587_Report.pdf` (nộp kèm)
- Tài liệu thiết kế: thư mục [`Design/`](Design/)
- Kiểm thử: thư mục [`Verification/`](Verification/)
- Video demo: https://drive.google.com/file/d/1UF-WDEPqyxIjI-fSt2-8gWKXEiOMaWCr/view?usp=sharing
