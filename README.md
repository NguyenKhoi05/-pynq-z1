#  pynq-z1
Thực hành điều khiển LED trên Zynq

# Điều khiển LED trên Zynq

## 📌 Giới thiệu 
Dự án này là bài thực hành thiết kế hệ thống nhúng cơ bản trên nền tảng **Zynq-7000 All Programmable SoC**. 
Hệ thống sử dụng phần Programmable Logic (PL) để khởi tạo một khối AXI GPIO kết nối trực tiếp với 8 LED trên mạch ZedBoard. Đồng thời, phần Processing System (PS - lõi vi xử lý ARM) sẽ chạy mã C (bare-metal) để giao tiếp qua chuẩn AXI, từ đó điều khiển các LED chớp tắt theo chu kỳ.

## 🛠 Môi trường phát triển 
* **Phần cứng (Hardware):** Kit phát triển ZedBoard Zynq-7000.
* **Phần mềm (Software):** Vivado Design Suite 2022.2 & Vitis IDE 2022.2.
* **Ngôn ngữ (Language):** Verilog (Hardware Wrapper) & C (Software Application).

## 🧩 Kiến trúc hệ thống
Dự án được chia làm 2 phần chính:

### 1. Hardware Design
* **ZYNQ7 Processing System:** Cấu hình các cổng DDR, FIXED_IO và tự động thiết lập các thông số cơ bản cho ZedBoard.
* **AXI GPIO:** Khối ngoại vi IP kết nối với chân `leds_8bits` trên board.
* **AXI Interconnect & Processor System Reset:** Các khối hỗ trợ tự động sinh ra để đảm bảo đồng bộ xung nhịp và reset giữa PS và PL.

### 2. Software Application
* Sử dụng bộ thư viện `xgpio.h` và `xparameters.h`.
* Khởi tạo thiết bị GPIO và cấu hình 8 chân LED làm ngõ ra (Output).
* Sử dụng vòng lặp `while(1)` và hàm `usleep()` để tạo 2 trạng thái chớp/tắt luân phiên (Pattern A: `0xC3` và Pattern B: `0x3C`) với thời gian trễ 0.5 giây.

## 🚀 Hướng dẫn chạy 
1. Clone repository này về máy tính.
2. Mở file project `.xpr` bằng phần mềm **Vivado 2022.2**.
3. Tại cột Flow Navigator, chạy **Generate Bitstream** để tổng hợp phần cứng.
4. Xuất cấu hình phần cứng: `File > Export > Export Hardware` (Đảm bảo tích chọn *Include bitstream* để tạo file `.xsa`).
5. Khởi chạy **Vitis IDE 2022.2**, tạo một Application Project mới từ file `.xsa` vừa xuất.
6. Copy mã nguồn C trong thư mục `src` của repo này vào thư mục `src` của project Vitis và Build (`Ctrl + B`).
7. Kết nối ZedBoard với máy tính, cấp nguồn và đảm bảo jumper đang ở chế độ JTAG.
8. Trên Vitis, chọn `Xilinx > Program Device` để nạp cấu hình FPGA.
9. Chuột phải vào project application, chọn `Run As > Launch Hardware` để thực thi mã C.
