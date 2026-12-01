v8_0
- Các dev đã thống nhất là loại bỏ tính năng timeout 15s của chế chộ Manual, dẫn đến các thay đổi sau:
    + Yêu cầu chức năng FR-08 sẽ được giữ nguyên trong file nhưng sẽ được note là "ĐÃ BỊ LOẠI BỎ"
    + Xóa UC8: Tự động trở về AUTO khi không thao tác. Các UC đứng sau sẽ được dồn số lên
    + Điều chỉnh Sơ đồ Use-case sau khi xóa UC8.
    + Điểu chỉnh Sequence Diagram của BTN1: chỉnh hàm số 17
    + Điểu chỉnh Activity Diagram của Mode: loại bỏ 1 đường và chỉnh tên 1 node ("Giữ XANH, bắt đầu đếm 15s" -> "Giữ Xanh")
    + Điều chỉnh FSM Tổng quát: loại bỏ 1 đường từ Manual đến Auto

v7_1
- Sửa lại ảnh CD04

v7_0
- Thêm 5 Class Diagram

v6_0
- Đặc tả một số phương thức cần thiết

v5_0
- Thêm 5 ảnh FSM

v4_0
- Thêm Sequence Diagram cho Mode, DHT20 và chỉnh giờ

v3_0
- Thêm Activity Diagram cho Init, Scheduler và chỉnh Mode

v2_1
- Thêm danh sách các Task
- Không bắt buộc phải thực hiện chức năng FR-15 (task ledBlinking)

v2_0
- Thêm đặc tả Use-case
- Thêm mô tả UC1-UC10
- Thêm sơ đổ Use-case