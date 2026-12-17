# BÁO CÁO TUẦN 2 – TRIỂN KHAI PHẦN CỐT LÕI

## Mô phỏng External (Tape) Merge Sort

**Môn học** DASA240179E_01FIE – Cấu trúc dữ liệu và Giải thuật

**Giảng viên** Huỳnh Xuân Phụng

**Thành viên nhóm**

- MSSV 25110009 – Trịnh Chí Bảo
- MSSV 25110035 – Lê Thanh Liêm

**Tài liệu tham khảo của dự án** *The Art of Computer Programming*, Volume 3, Section 5.4 – External Sorting

**Kỳ báo cáo** Tuần 2

**Chủ đề** Triển khai phần cốt lõi

## 1. Công việc trong tuần

Nhóm dùng mã C11 do GVHD cung cấp để tiếp tục công việc của vòng đầu. Mã này chia dữ liệu thành các run đã sắp xếp, lưu chúng vào file tạm rồi dùng min-heap để trộn. Trong tuần 2, nhóm tách phần đọc và ghi số nguyên sang module tape, kiểm tra số lượt trộn của Classical K-way Merge và bổ sung cách phân biệt các run trên cùng một tape cho Polyphase.

| Thành viên | Công việc | Số giờ thực tế |
|---|---|---:|
| Trịnh Chí Bảo | Rà soát luồng k-way, bổ sung kiểm tra số run và số lượt trộn trong bài kiểm thử theo hand trace, lưu ảnh kết quả. | 13 tiếng |
| Lê Thanh Liêm | Tách và tích hợp module tape, kiểm tra môi trường build, triển khai module xử lý ranh giới run cho Polyphase. | 12 tiếng 30 phút |

### 1.1. Đọc, ghi và thống kê I/O   

`src/tape.h` khai báo `IOStats`, `tape_read_int()` và `tape_write_int()`. Hai hàm trong `src/tape.c` dùng lại cách đọc và ghi của mã kế thừa. File chính gọi chúng để tạo run, trộn run và kiểm tra đầu ra. Khi đọc, chương trình đếm cả ký tự phân cách. Khi ghi thành công, chương trình cộng độ dài chuỗi đã ghi, gồm cả ký tự xuống dòng. Hai bộ đếm đo byte logic mà chương trình xử lý qua luồng C. Số byte thực tế có thể khác, chẳng hạn khi Windows chuyển đổi ký tự xuống dòng ở chế độ text.

`external_sort()` ghi số run vừa tạo vào `initial_runs` và tăng `merge_passes` sau mỗi lượt trộn hoàn thành. `total_passes` tính cả lượt tạo run.

### 1.2. Rà soát Classical K-way Merge

Bảo bổ sung kiểm tra `initial_runs`, `merge_passes` và `total_passes` trong `run_one_test()` cho bài `Week 1 hand trace (M=2, K=2)`. Trong vòng lặp `merge_runs()` đã sửa, nếu run còn dữ liệu thì chương trình đưa giá trị tiếp theo từ run đó vào gốc heap rồi gọi `heapify_down()`. Nếu run đã cạn, chương trình loại phần tử gốc. Lần chạy lại trên bản đã sửa đạt 14/14 bài kiểm thử.

### 1.3. Module xử lý ranh giới run cho Polyphase

`src/polyphase_tape.h` và `src/polyphase_tape.c` giúp chương trình đọc và ghi nhiều run trên một tape. Ở đầu mỗi run, nhóm ghi số phần tử, sau đó ghi các giá trị đã sắp xếp. Khi đọc đủ số phần tử đã ghi ở đầu run, chương trình dừng trước header kế tiếp. Tuần 3, nhóm sẽ dùng module này để phân phối run và đổi vai tape khi chạy Polyphase Merge.

Khi thử trên máy, nhóm dùng ba file tạm làm tape và đặt lịch trộn trước. Tape A chứa `[17, 42]` và `[10, 25]`, tape B chứa `[8, 33]`, còn C rỗng. Ở pha 1, nhóm trộn run đầu của A với run trên B để ghi `[8, 17, 33, 42]` sang C. Ở pha 2, nhóm trộn run còn lại trên A với run trên C và ghi `[8, 10, 17, 25, 33, 42]` sang B. Nhóm dùng ví dụ này để kiểm tra ranh giới run trong lúc làm module. File ví dụ đã được bỏ khỏi bản nộp. Bộ kiểm thử trong repo chạy chương trình k-way.

## 2. Kiểm thử Classical K-way Merge và bằng chứng

Nhóm kiểm thử Classical K-way Merge với đầu vào `42 17 8 33 25 10`, bộ đệm `M = 2` phần tử và bậc trộn `K = 2`. Đây là cấu hình trong bài làm tay tuần 1 tại `evidence/week-1/HandTrace.jpg`.

| Chỉ số | Tính bằng tay | Kết quả trong ảnh test |
|---|---:|---:|
| Run ban đầu | 3 | 3 |
| Lượt trộn | 2 | 2 |
| Tổng lượt xử lý, gồm tạo run | 3 | 3 |

Chương trình vượt qua **14/14 bài kiểm thử**. Với các bài có token không hợp lệ hoặc byte NUL, thông báo lỗi là kết quả dự kiến. Bài kiểm thử báo PASS khi chương trình từ chối đầu vào đó.

Cách thực hiện trên PowerShell, từ thư mục gốc repo, với GCC của MSYS2 UCRT64:

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;' + $env:Path
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\src\stress_test_week4.c .\src\tape.c -o .\external_sort_ucrt.exe
if ($LASTEXITCODE -eq 0) { .\external_sort_ucrt.exe --test }
```

## 3. Phân tích độ phức tạp 

Với `N > 0` số nguyên và bộ đệm chứa tối đa `M > 0` số, số run ban đầu là `R₀ = ⌈N/M⌉`. Khi `K ≥ 2`, một lượt gom tối đa `K` run thành một run, nên `Rᵢ₊₁ = ⌈Rᵢ/K⌉`. Số lượt trộn là số nguyên nhỏ nhất `p` sao cho `Kᵖ ≥ R₀`, tức `⌈log_K(R₀)⌉`. Trong hand trace, `R₀ = ⌈6/2⌉ = 3`, sau đó `3 → 2 → 1`. Dự đoán hai lượt trộn khớp với phép đo. Với một run ban đầu, số lượt trộn bằng 0. Với đầu vào rỗng, xử lý riêng và không lấy logarit của 0.

Heap giữ tối đa `K` phần tử trong một nhóm trộn. Lấy gốc và chèn phần tử tiếp theo có chi phí tối đa `O(log K)` cho mỗi giá trị. Một lượt trộn có chi phí xử lý tối đa `O(N log K)`. Run lẻ có thể được chuyển sang lượt sau bằng cách giữ đường dẫn, nên không nhất thiết mọi lượt đều đọc và ghi lại toàn bộ dữ liệu. Công thức số lượt dựa trên số phần tử và bộ đệm theo phần tử. File văn bản chứa số có độ dài khác nhau nên kích thước file theo byte không xác định trực tiếp `N`.

Nhóm áp dụng kiến thức sắp xếp ngoài khi tạo run, trộn k-way và tính số lượt trộn theo `N`, `M`, `K`. Trong lúc trộn, min-heap giúp chọn giá trị tiếp theo. Với tape chỉ đọc tuần tự, chương trình giữ vị trí đầu đọc và dựa vào độ dài đã ghi để biết khi nào hết run. Khi đổi vai tape giữa hai pha, chương trình cần mô phỏng thao tác tua lại để đọc tape đầu ra của pha trước từ đầu.

## 4. Teach-Back cá nhân

### 4.1. Trịnh Chí Bảo (25110009) – Heap và số lượt trộn

Trong `merge_runs()`, em nạp một số đầu từ mỗi run vào heap. Tại đầu mỗi vòng lặp, mỗi run chưa cạn có đúng một phần tử đầu trong heap. Vì các run đã được sắp xếp, phần tử nhỏ nhất trong heap là giá trị nhỏ nhất còn lại trong nhóm. Em đọc giá trị và `run_id` từ phần tử gốc. Sau khi ghi giá trị, em dùng `input_files[smallest.run_id]` để đọc tiếp đúng run vừa cung cấp nó. Nếu còn số, em thay gốc bằng số mới và gọi `heapify_down()`. Nếu run đã cạn, em dùng `heap_extract_min()` để loại gốc.

Ở ví dụ tuần 1, mỗi run chứa hai số. Lượt đầu trộn hai run và giữ run lẻ, nên còn hai run. Lượt thứ hai trộn hai run còn lại thành một run. Trong `run_one_test()`, kết quả sắp xếp phải đúng và các giá trị `3, 2, 3` phải khớp thì bài kiểm thử theo hand trace mới đạt. Em kiểm tra riêng lượt trộn vì ba lượt xử lý đã bao gồm bước tạo run.

### 4.2. Lê Thanh Liêm (25110035) – Ranh giới run và byte I/O

Em theo dõi một tape bằng `PolyphaseTapeReader`. `polyphase_begin_run()` đọc độ dài và đặt `remaining`. Sau mỗi lần đọc thành công, `remaining` bằng đúng số giá trị còn lại của run đang mở. `polyphase_read_value()` kiểm tra `remaining` trước khi đọc. Khi giá trị này về 0, hàm báo hết run mà không lấy ký tự từ header kế tiếp. Nếu vẫn còn số phải đọc mà luồng đã hết, hàm báo lỗi.

Ví dụ A ghi lần lượt `2, 17, 42, 2, 10, 25`. Sau khi mở run đầu, hai lần đọc lấy `17` rồi `42` và giảm `remaining` từ 2 về 0. Gọi mở run một lần nữa mới đọc số `2` kế tiếp. Vì header đi qua chính các hàm `tape_read_int()` và `tape_write_int()`, byte của header cũng được tính vào I/O logic. Phần này giúp pha sau tiếp tục từ đúng vị trí trên A.

## 5. Sử dụng AI và tự đánh giá

Nhóm dùng ChatGPT để hỗ trợ tách module đọc và ghi tape, tìm nguyên nhân lỗi biên dịch trên Windows và lên ý tưởng cho Polyphase. Ở phần k-way, nhóm tham khảo cách cập nhật gốc heap và bổ sung kiểm tra số lượt trộn cho bài kiểm thử theo hand trace.

Nhóm đối chiếu đầu ra và số lượt trộn của k-way với bài làm tay tuần 1. Sau khi sửa vòng lặp heap, nhóm xem lại đoạn mã và chạy lại bộ kiểm thử trên bản đã sửa.

## 6. Kế hoạch thực hiện tuần 3

| Thành viên | Công việc dự kiến | Kết quả cần đạt |
|---|---|---|
| Lê Thanh Liêm | Hoàn thiện phân phối run, bổ sung run rỗng khi số run thực tế chưa khớp lịch trộn và đổi vai các tape theo số run thực tế. Bổ sung cấu hình kích thước khối và cách thống kê byte I/O. | Polyphase Merge chạy được với nhiều số lượng run. Có kết quả kiểm thử đầu vào thường và trường hợp biên. |
| Trịnh Chí Bảo | Dùng bản k-way đã cải tiến heap làm mốc so sánh. Đo số lượt trộn với nhiều kích thước đầu vào, bộ đệm và giá trị `K`, rồi đối chiếu với công thức dự đoán. | Có bảng số lượt trộn dự kiến và thực tế cho từng cấu hình, kèm giải thích nếu kết quả lệch. |
| Cả nhóm | So sánh k-way và Polyphase trên cùng dữ liệu và cùng `K`. Thay đổi kích thước khối và ghi tổng byte đọc, ghi. Thử dữ liệu ít nhất 1 GB với bộ đệm tối đa bằng một phần mười dữ liệu, đo wall-clock time và I/O theo GB. Chọn một kết quả định lượng từ TAOCP hoặc bài báo, chạy thử theo điều kiện của tài liệu và đo chênh lệch giữa hai kết quả. | Có kết quả thực nghiệm, đối chiếu với lý thuyết và phân tích vai trò của CPU và I/O dựa trên số liệu đo. |
---

## Tài liệu và bằng chứng

- **GitHub Repository** https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator.git
- **Ảnh hand trace tuần 1** `evidence/week-1/HandTrace.jpg`
- **Ảnh kiểm thử bản kế thừa trước khi tích hợp tape** `evidence/week-2/uctr-test-14-of-14.jpg`
- **Ảnh kiểm thử k-way có đối chiếu số run và số lượt trộn** `evidence/week-2/kway-after-heap-update.jpg`
