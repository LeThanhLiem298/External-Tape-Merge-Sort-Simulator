# BÁO CÁO TUẦN 3 – POLYPHASE VÀ SO SÁNH THỰC NGHIỆM

## Mô phỏng External (Tape) Merge Sort

**Môn học:** DASA240179E_01FIE – Cấu trúc dữ liệu và Giải thuật

**Giảng viên:** Huỳnh Xuân Phụng

**Thành viên nhóm:**

- MSSV: 25110009 – Trịnh Chí Bảo
- MSSV: 25110035 – Lê Thanh Liêm

**Tài liệu tham khảo của dự án:** *The Art of Computer Programming*, Volume 3, Section 5.4 – External Sorting.

**Kỳ báo cáo:** Tuần 3

**Chủ đề:** Hoàn thiện Polyphase và so sánh thực nghiệm

## 1. Công việc trong tuần

Nhóm tiếp tục từ module tape và bản K-way của tuần 2. Liêm hoàn thiện Polyphase hai ngả trộn trên ba tape, kiểm tra việc phân phối run và đổi vai tape. Bảo kiểm tra số lượt trộn K-way với nhiều cấu hình và bổ sung công cụ so sánh hai thuật toán. Nhóm dùng công cụ này để đo trên cùng dữ liệu, sau đó đối chiếu một ví dụ với TAOCP.

| Thành viên | Công việc | Số giờ thực tế |
|---|---|---|
| Trịnh Chí Bảo | Kiểm tra số run và số lượt trộn K-way theo N, M, K, viết công cụ benchmark và xuất CSV. Bổ sung theo dõi số phần tử qua từng pha.  | 22 tiếng |
| Lê Thanh Liêm | Hoàn thiện Polyphase, kiểm tra các trường hợp biên, tạo dữ liệu lớn, chạy benchmark và phân tích kết quả.| 22 tiếng |

Các mốc mã nguồn đã có trên repo

- Cấu hình bộ đệm tape [276403b](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/276403b).
- Tách giao diện K-way để benchmark [9adc55d](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/9adc55d).
- Kết nối chương trình kiểm thử với module K-way [5411c55](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/5411c55).

- Polyphase ban đầu và bài kiểm thử [93169e3](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/93169e3325af743a672502a9bc777f4284fd17e7).
- Kiểm tra nhiều lần đổi vai tape và các bộ đệm [6ac4eb1](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/6ac4eb15b830f3f14018b3f8630eedc20c8d2305).
- Đối chiếu số lượt K-way [e312e26](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/e312e26c314ada9ccecc901a829572329e1215a4).
- Công cụ benchmark chung [efb5a86](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/efb5a863ded2625090e6457c416ef42732ab737d).
- Đo CPU và theo dõi từng pha [e6a0615](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/e6a0615).
- Lưu kết quả benchmark và minh chứng Polyphase [d000232](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/d000232).

Bộ sinh dữ liệu được lưu trong cùng commit e6a0615.

## 2. Polyphase hai ngả trộn

### 2.1. Tạo và phân phối run

Trong `src/polyphase_sort.c`, chương trình đọc tối đa M số nguyên, sắp xếp chúng rồi ghi thành một run có độ dài ở đầu. Module `polyphase_tape.c` dùng độ dài này để đọc đúng số phần tử của từng run. Với ba tape, nhóm phân phối run lên hai tape theo hai số Fibonacci liên tiếp. Tape còn lại làm đầu ra. Nếu số run thực tế ít hơn tổng hai số này, chương trình thêm run rỗng có độ dài 0. Sau mỗi pha, tape đầu vào đã cạn trở thành tape đầu ra cho pha tiếp theo. Bài làm tay dùng 42 17 8 33 25 10 với M = 2 và K = 2. Ba run ban đầu là [17, 42], [8, 33] và [10, 25]. Kết quả mong đợi là 8 10 17 25 33 42. Chương trình ghi nhận 3 run và 2 pha trộn.

### 2.2. Kiểm thử trường hợp biên

Bộ kiểm thử kiểm tra đầu vào rỗng, một phần tử, các giá trị trùng nhau, đầu vào sai và K không được hỗ trợ. Lần đầu, bài một phần tử báo FAIL. Nhóm bổ sung trường hợp riêng cho một run trong `find_tape_run_counts()`, sau đó bộ kiểm thử đạt 4/4. Với 8 số giảm dần và M = 2, chương trình tạo 4 run. Lịch phân phối dùng 3 vị trí trên A và 2 vị trí trên B, gồm một run rỗng. Bài kiểm thử đối chiếu 3 pha trộn. Với 12 số giảm dần và M = 2, chương trình tạo 6 run và thực hiện 4 pha, đầu ra từ 1 đến 12. Bộ kiểm thử sau khi bổ sung đạt 8/8. Bốn bài kiểm tra bộ đệm 4096, 16384, 65536 và 262144 byte đưa tổng số lên 12/12. Minh chứng nằm tại 
`evidence/week-3/polyphase-single-value-failure-3-of-4.jpg`, 
`evidence/week-3/polyphase-tests-4-of-4.jpg`, 
`evidence/week-3/polyphase-multiple-rotations-8-of-8.jpg`,
`evidence/week-3/polyphase-buffer-tests-12-of-12.jpg`.

## 3. K-way và số lượt trộn

Gọi N là số phần tử, M là số phần tử tối đa trong bộ đệm tạo run và K là số run tối đa trong một nhóm trộn. Khi N > 0, số run ban đầu là R₀ = ⌈N/M⌉. Sau mỗi lượt, Rᵢ₊₁ = ⌈Rᵢ/K⌉. Với K ≥ 2, số lượt trộn là số nguyên nhỏ nhất p sao cho Kᵖ ≥ R₀, tức p = ⌈logₖ R₀⌉. Nếu chỉ có một run thì không cần trộn. Đầu vào rỗng được xử lý riêng. Bảo kiểm tra 7 cấu hình trong `tests/test_kway_passes.c`. Chẳng hạn N = 100, M = 10, K = 3 cho 10 run, sau đó 10 → 4 → 2 → 1, tương ứng 3 lượt trộn. Cả 7 cấu hình đều khớp dự đoán và đạt kiểm tra đầu ra. Bảng kết quả nằm tại `evidence/week-3/kway-pass-comparison.csv`, ảnh tại `evidence/week-3/kway-pass-count-results.jpg`. Trong `merge_runs()`, heap giữ một giá trị đầu của mỗi run chưa cạn. Khi ghi phần tử nhỏ nhất, chương trình đọc tiếp từ đúng run theo `run_id`. Nếu còn dữ liệu, chương trình thay gốc rồi gọi `heapify_down()`. Mỗi lần cập nhật có chi phí tối đa O(log K), vì vậy một lượt trộn có chi phí xử lý O(N log K).

## 4. So sánh K-way và Polyphase

### 4.1. Cách đo

Công cụ `tools/run_benchmark.c` gọi hai thuật toán với cùng đầu vào, M, K = 2 và kích thước bộ đệm I/O. Công cụ đo thời gian sắp xếp, kiểm tra thứ tự đầu ra và đối chiếu số phần tử, tổng và XOR của các giá trị. Cách kiểm tra này giúp phát hiện nhiều lỗi nhưng không chứng minh tuyệt đối hai tập giá trị giống nhau. Trên Windows, bản đo mới dùng `GetProcessTimes()` để lấy thời gian CPU của tiến trình. Kết quả cũ dùng `clock()` nên không dùng để phân tích CPU. Theo [tài liệu Microsoft](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/clock), `clock()` của CRT Microsoft đo thời gian thực trôi qua. Thời gian sắp xếp trong CSV không bao gồm sinh dữ liệu và bước kiểm tra đầu ra. Các bộ đếm I/O ghi byte logic qua hàm đọc và ghi. Chúng có thể gồm header và dữ liệu trung gian. Chế độ text trên Windows có thể chuyển đổi xuống dòng, nên số byte logic có thể khác kích thước file và lượng dữ liệu ổ đĩa thực sự truyền.

### 4.2. Ảnh hưởng của bộ đệm I/O

Nhóm chạy cùng file nhỏ có 135.342 số nguyên, M = 10.000 và K = 2. Mỗi cấu hình dùng một kích thước bộ đệm I/O khác nhau.

| Bộ đệm (byte) | K-way (ms) | Polyphase (ms) |
|---:|---:|---:|
| 4096 | 216,419 | 214,029 |
| 16384 | 223,513 | 222,113 |
| 65536 | 211,955 | 203,699 |
| 262144 | 223,881 | 206,521 |

Cả tám lượt đều PASS. Ở cả bốn cấu hình, K-way đọc và ghi 4.886.631 byte mỗi chiều. Polyphase đọc và ghi 7.443.967 byte mỗi chiều. Số byte logic giữ nguyên vì thay đổi bộ đệm không thay đổi dữ liệu cần xử lý trong ví dụ này. Chương trình hiện cấu hình bộ đệm thư viện C bằng `setvbuf()`. Phép thử cho thấy ảnh hưởng đến thời gian của từng lần chạy, chưa đo số lần truyền trang hay byte vật lý của ổ đĩa. Mỗi cấu hình mới được đo một lần nên chưa thể kết luận kích thước nào luôn nhanh nhất. Bảng kết quả nằm tại `evidence/week-3/benchmark-block-small.csv`.

### 4.3. Dữ liệu 1 GB

Nhóm tạo dữ liệu số nguyên giả ngẫu nhiên bằng `tools/generate_dataset.c` với seed cố định. File có 1.000.000.003 byte và 135.337.695 số nguyên, gồm cả số âm và số dương. Đây là dữ liệu tổng hợp có thể tạo lại, chưa đại diện cho một tập bản ghi nghiệp vụ thực tế. Cấu hình dùng M = 1.000.000 số nguyên, K = 2 và bộ đệm I/O 65.536 byte. Mảng tạo run chiếm khoảng 4 MB nếu `int` có 4 byte. Bộ nhớ thực tế còn gồm các bộ đệm I/O và cấu trúc dữ liệu khác.

| Chỉ số | K-way | Polyphase |
|---|---:|---:|
| Run ban đầu | 136 | 136 |
| Lượt trộn K-way / pha Polyphase | 8 | 10 |
| Byte đọc logic | 8.783.136.371 | 10.396.510.377 |
| Byte ghi logic | 8.783.136.371 | 10.396.510.377 |
| Tổng I/O logic (GB, 10⁹ byte) | 17,566 | 20,793 |
| Wall time (giây) | 293,464 | 281,820 |
| CPU time (giây) | 67,328 | 89,859 |
| Kiểm tra đầu ra | PASS | PASS |

K-way có 136 → 68 → 34 → 17 → 9 → 5 → 3 → 2 → 1 run, tương ứng 8 lượt như công thức dự đoán. Polyphase ghi nhận 10 pha đổi vai tape. Một pha Polyphase có thể chỉ xử lý một phần dữ liệu, nên số pha không tương đương số lượt đi qua toàn bộ file của K-way. Trong lần đo này, Polyphase dùng nhiều hơn khoảng 18,37% I/O logic và có wall time thấp hơn khoảng 11,64 giây. Chưa đủ số lần đo để kết luận thuật toán nào nhanh hơn ổn định. Tỷ lệ CPU time / wall time xấp xỉ 22,94% với K-way và 31,89% với Polyphase. Thời gian ngoài CPU có thể gồm chờ I/O và chờ được lập lịch. Cần thêm số liệu hoạt động ổ đĩa hoặc công cụ theo dõi hệ thống để xác định mức độ I/O-bound. Không thể suy ra thời gian I/O vật lý chỉ từ hai tỷ lệ này. Bảng đo mới nằm tại `evidence/week-3/benchmark-1gb-cpu-v2.csv`, ảnh tại `evidence/week-3/benchmark-1gb-cpu-v2.jpg`. Bản đo trước khi sửa CPU time được giữ tại `evidence/week-3/benchmark-1gb.csv`.

## 5. Đối chiếu ví dụ của Knuth

Trong TAOCP, Volume 3, mục 5.4.2, ví dụ ba tape bắt đầu với 13 run và 8 run, tổng cộng 21 run. Với các run dài bằng nhau, lượng dữ liệu đi qua sáu pha trộn lần lượt bằng 16, 15, 15, 16, 13 và 21 run ban đầu. Nhóm dùng 42 số giảm dần, M = 2 để tạo 21 run bằng nhau. Chương trình ghi nhận 6 pha và số phần tử đã trộn trong mỗi pha như bảng dưới đây.

| Pha trộn | Lý thuyết (đơn vị run) | Đo được (phần tử) |
|---:|---:|---:|
| 1 | 16 | 32 |
| 2 | 15 | 30 |
| 3 | 15 | 30 |
| 4 | 16 | 32 |
| 5 | 13 | 26 |
| 6 | 21 | 42 |

Theo cách đếm của ví dụ, cộng một lượt phân phối ban đầu, số lượt tương đương là (42 + 32 + 30 + 30 + 32 + 26 + 42) / 42 = 5,5714. Giá trị lý thuyết là (21 + 16 + 15 + 15 + 16 + 13 + 21) / 21 = 5,5714. Sai lệch theo cách tính này là 0%. Số lượt tương đương trên xét lượng phần tử theo mô hình của ví dụ. Chương trình còn ghi file trung gian để tạo và phân phối run, đồng thời đọc và ghi header. Vì vậy không dùng 5,5714 để thay cho tổng byte I/O đã đo. Kết quả nằm tại 
`evidence/week-3/polyphase-fibonacci-phase-values.log`,
`evidence/week-3/benchmark-fibonacci-phase-values.csv`. 
Bài benchmark trước khi thêm bộ đếm nằm tại `evidence/week-3/benchmark-fibonacci-21-runs.csv`.

## 6. Cách chạy lại

Từ thư mục gốc project, dùng PowerShell và GCC MSYS2 UCRT64.

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;' + $env:Path
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tools\run_benchmark.c .\src\benchmark.c .\src\kway_sort.c .\src\polyphase_sort.c .\src\polyphase_tape.c .\src\tape.c -o .\benchmark.exe
```

Dữ liệu trong thư mục `data` được tạo trên máy và không đưa lên GitHub. Để chạy lại ví dụ 21 run, tạo thư mục và file gồm 42 số giảm dần bằng các lệnh dưới đây nếu file chưa tồn tại.

```powershell
New-Item -ItemType Directory -Force .\data | Out-Null
42..1 | Set-Content .\data\fibonacci-21-runs.txt -Encoding ascii
```

Sau khi tạo đầu vào, bật theo dõi từng pha và chạy benchmark.

```powershell
$env:POLYPHASE_TRACE = '1'
.\benchmark.exe .\data\fibonacci-21-runs.txt .\data\fibonacci-kway-trace.txt .\data\fibonacci-poly-trace.txt 2 4096 .\evidence\week-3\benchmark-fibonacci-recheck.csv
Remove-Item Env:POLYPHASE_TRACE
```

CSV được ghi nối thêm khi chạy lại. Chọn tên output và CSV mới nếu cần giữ kết quả cũ. Để tạo dữ liệu lớn, build `tools/generate_dataset.c` rồi chạy với đường dẫn chưa tồn tại và kích thước mục tiêu 1000000000 byte. Giữ dữ liệu lớn trên máy, kiểm tra dung lượng ổ đĩa và thư mục tạm trước khi chạy benchmark.

```powershell
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tools\generate_dataset.c -o .\generate_dataset.exe
.\generate_dataset.exe .\data\input_1gb.txt 1000000000
.\benchmark.exe .\data\input_1gb.txt .\data\kway_new.txt .\data\poly_new.txt 1000000 65536 .\evidence\week-3\benchmark-1gb-recheck.csv
```

Bộ sinh từ chối ghi đè file đã tồn tại. Khi đã có `input_1gb.txt`, có thể dùng lại file đó và bỏ qua lệnh sinh dữ liệu.

## 7. Teach-Back cá nhân

### 7.1. Trịnh Chí Bảo – Số lượt K-way và benchmark

Em tính số run từ N và M trước, rồi chia số run cho K và làm tròn lên sau mỗi lượt. Ví dụ 100 số, M = 10, K = 3 có 10 run. Sau ba lượt, số run lần lượt còn 4, 2 và 1. Bài kiểm thử so sánh các giá trị này với thống kê của chương trình. Trong benchmark, em truyền cùng đầu vào và cấu hình cho hai hàm sắp xếp. Bộ đo chỉ bao quanh lời gọi sắp xếp. Sau đó chương trình kiểm tra đầu ra và ghi kết quả vào CSV. Khi đọc bảng, em phân biệt lượt trộn toàn bộ của K-way với pha đổi vai tape của Polyphase. Em cũng cần xem riêng byte đọc, byte ghi và thời gian thực tế.

### 7.2. Lê Thanh Liêm – Phân phối và đổi vai tape

Em dùng độ dài ở đầu run để biết khi nào phải dừng đọc. Trong mỗi pha, chương trình trộn một run từ mỗi tape đầu vào và ghi sang tape rỗng. Khi một tape đầu vào cạn, chương trình đổi vai tape rồi tiếp tục. Với 21 run, phân phối 13 và 8 giúp tránh bước sao chép để chia lại run sau mỗi pha. Bộ đếm theo dõi số phần tử được ghi vào run kết quả của từng pha. Nếu tape chỉ đọc tuần tự, chương trình cần giữ vị trí đọc của từng tape và có cách tua lại khi đổi vai. Bản mô phỏng dùng file và `fseek()`. Với thiết bị chỉ tiến về trước, cần mô hình hóa thao tác tua lại hoặc bố trí thêm luồng và chi phí tương ứng.

### 7.3. Giải thích các yêu cầu của đề tài

1. **So sánh thuật toán.** Em dùng K = 2 cho cả hai vì Polyphase hiện trộn hai run mỗi lần. K-way gom các run theo từng lượt. Polyphase đổi vai ba tape khi một tape đầu vào cạn. Vì mỗi pha chỉ xử lý phần dữ liệu đang được trộn, em so sánh thêm tổng byte đọc và ghi.
2. **Đếm I/O.** Em đọc các bộ đếm trong `IOStats` để lấy byte logic. Thay bộ đệm từ 4096 đến 262144 byte không đổi số byte logic trong bài thử nhỏ. `setvbuf()` điều chỉnh bộ đệm của thư viện C, chưa cho biết số trang mà ổ đĩa thực sự truyền.
3. **Dữ liệu lớn.** Với file 1.000.000.003 byte, em đặt M = 1.000.000 số. Mảng tạo run dùng khoảng 4 MB khi mỗi `int` có 4 byte. Cấu hình này còn dùng bộ đệm I/O, heap và các cấu trúc khác. Em ghi thời gian sắp xếp và I/O trong bảng ở mục 4.3.
4. **Đối chiếu TAOCP.** Em chọn 21 run bằng nhau để khớp ví dụ ba tape. Bộ đếm cộng độ dài run kết quả sau mỗi lần trộn. Tổng số phần tử của sáu pha là 192. Cộng 42 phần tử cho lượt phân phối theo mô hình rồi chia cho 42, em được 5,5714 lượt tương đương.
5. **Số lượt và thời gian.** Em lấy R₀ = ⌈N/M⌉ rồi chia cho K, làm tròn lên sau mỗi lượt K-way. Với 136 run và K = 2, cần 8 lượt. Tỷ lệ CPU time trên wall time giúp xem tiến trình dùng CPU bao lâu. Muốn xác định phần chờ do ổ đĩa, em cần thêm số liệu theo dõi I/O.

## 8. Sử dụng AI và tự đánh giá

Nhóm sử dụng ChatGPT để hỗ trợ đọc mã, tìm hướng giải quyết vấn đề, xác định nguyên nhân lỗi và gợi ý cách sửa bug. Nhóm cũng dùng công cụ để tìm nguyên nhân lỗi biên dịch và hướng dẫn kiểm thử. Trong tuần 3, công cụ hỗ trợ phân tích cách đo thời gian CPU trên Windows, bổ sung bộ đếm theo pha và đối chiếu ví dụ 21 run với TAOCP.


### AI Usage Log

| Công cụ | Nội dung yêu cầu, tóm tắt | Kết quả hỗ trợ | Phần kiểm tra và hoàn thiện |
|---|---|---|---|
| ChatGPT | Phân tích lỗi Polyphase khi đầu vào chỉ có một phần tử | Gợi ý nguyên nhân liên quan đến trường hợp chỉ có một run | Kiểm tra nhánh xử lý một run và chạy lại bộ kiểm thử. |
| ChatGPT | Phân tích lỗi và tìm hướng giải quyết khi kiểm thử | Gợi ý nguyên nhân và cách sửa lỗi trong mã | Đối chiếu mã và chạy lại các bài kiểm thử liên quan. |
| ChatGPT | Kiểm tra công thức số lượt trộn | Hỗ trợ đối chiếu số lượt dự kiến với kết quả chạy | So sánh công thức với bảng kiểm thử K-way và log Polyphase. |
| ChatGPT | Phân tích chênh lệch I/O giữa K-way và Polyphase | Hỗ trợ giải thích chi phí đọc, ghi dữ liệu trung gian | Đối chiếu số byte trong CSV và kiểm tra cách tính tổng I/O. |
| ChatGPT | Xem cách đo CPU và hướng dẫn sửa trên Windows | Gợi ý và sửa cách dùng `GetProcessTimes()` | Build, chạy benchmark nhỏ và đo lại trên 1 GB. |
| ChatGPT | Hỗ trợ đếm số phần tử qua từng pha Polyphase | Bổ sung bộ đếm và chế độ `POLYPHASE_TRACE` | Chạy ví dụ 21 run, đối chiếu sáu pha với TAOCP. |


## 9. Kế hoạch thực hiện tuần 4

Tuần 4, nhóm dự kiến hoàn thiện việc đánh giá hiệu năng, rà soát mã và chuẩn bị bảo vệ. Hai bạn sẽ dùng cùng dữ liệu và cấu hình khi so sánh để có thể giải thích chênh lệch giữa kết quả đo và dự đoán.

| Thành viên | Công việc dự kiến | Kết quả cần đạt |
|---|---|---|
| Trịnh Chí Bảo | Rà soát benchmark K-way, đo ở một số cấu hình N, M, K. Đối chiếu số lượt trộn với công thức và lặp lại phép đo để xem độ dao động. Bổ sung bảng ảnh hưởng của kích thước block/page đến byte đọc, ghi và số block theo mô hình đếm đã thống nhất với Liêm. | Bảng có cấu hình, số lượt dự đoán và thực tế, thời gian CPU, wall time và I/O. Ghi rõ số block mô phỏng và byte logic. |
| Lê Thanh Liêm | Rà soát Polyphase với nhiều số run và trường hợp biên. Phối hợp bổ sung mô hình block/page cho ba tape, kiểm tra số byte và số block khi đổi kích thước block. Phân tích cách giữ vị trí đọc và chi phí tua lại nếu băng chỉ hỗ trợ truy cập tuần tự. | Bộ kiểm thử Polyphase và bảng I/O theo kích thước block. Có giải thích cách mô phỏng thao tác tua và giới hạn của thiết bị chỉ tiến về trước. |
| Cả nhóm | So sánh hai thuật toán cùng K và kích thước dữ liệu. Rà tính đại diện của dữ liệu 1 GB, bổ sung dữ liệu theo một tình huống thực tế nếu cần. Đối chiếu công thức với số đo, phân tích chênh lệch CPU và wall time, bổ sung theo dõi I/O nếu có điều kiện. Kiểm tra lại ví dụ TAOCP, hoàn thiện báo cáo và luyện bảo vệ. | Bảng so sánh 1 GB có thời gian và I/O theo GB, nguồn nghiên cứu và độ lệch, Self-Explanation cho từng yêu cầu, AI Usage Log, hướng dẫn chạy và hash commit theo từng phần việc. Cả hai giải thích được hai thuật toán. |


## Tài liệu tham khảo

- [GitHub Repository](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator)
- Donald E. Knuth, *The Art of Computer Programming*, Volume 3, *Sorting and Searching*, 3rd edition, mục 5.4.2, ví dụ ba tape ở trang 268. [Bản tra cứu](https://djvu.online/file/9d3Krt2uvWehr).
- Microsoft Learn, [clock](https://learn.microsoft.com/en-us/cpp/c-runtime-library/reference/clock) và [GetProcessTimes](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getprocesstimes).

