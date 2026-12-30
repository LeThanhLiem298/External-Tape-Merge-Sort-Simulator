# BÁO CÁO TUẦN 4 – ĐÁNH GIÁ BLOCK I/O VÀ HOÀN THIỆN THỰC NGHIỆM

## Mô phỏng External (Tape) Merge Sort

**Môn học:** DASA240179E_01FIE – Cấu trúc dữ liệu và Giải thuật

**Giảng viên:** Huỳnh Xuân Phụng

**Thành viên nhóm**

- 25110009 – Trịnh Chí Bảo
- 25110035 – Lê Thanh Liêm

**Repo nhóm:** [LeThanhLiem298/External-Tape-Merge-Sort-Simulator](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator).

**Tài liệu tham khảo của dự án:** *The Art of Computer Programming*, Volume 3, Section 5.4 – External Sorting.

## 1. Công việc trong tuần

Từ bản K-way và Polyphase đã kiểm tra ở tuần 3, Liêm bổ sung bộ đếm block logic cho từng luồng đọc, ghi. Bảo lấy số block này đưa vào kết quả benchmark, terminal và CSV. Sau khi ghép hai phần, nhóm kiểm tra lại số lượt trộn và chạy benchmark với các kích thước block khác nhau.

| Thành viên | Công việc | Số giờ thực tế |
|---|---|---|
| Trịnh Chí Bảo | Bổ sung số block đọc, ghi vào benchmark và CSV. Rà số lượt trộn K-way theo các cấu hình N, M, K. |  12 giờ |
| Lê Thanh Liêm | Nối bộ đếm block vào tape, K-way và Polyphase. Kiểm tra lại Polyphase và mô hình tua tape. Chuẩn bị dữ liệu cảm biến mô phỏng. |  12 giờ  |
| Cả nhóm | Chạy benchmark theo kích thước block, đo lặp trên dữ liệu nhỏ, kiểm tra dữ liệu 1 GB và tổng hợp kết quả. | 24 giờ |

### 1.1. Các mốc mã nguồn

- Liêm nối bộ đếm block logic vào K-way và Polyphase trong [4135478](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/4135478).
- Bảo bổ sung số block vào kết quả benchmark và CSV trong [551df18](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/551df18).
- Bộ sinh nhiệt độ mô phỏng và minh chứng benchmark, kiểm thử tuần 4 được lưu trong [26b24c7](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator/commit/26b24c703668cf4569551910be0fa2698033794e).

## 2. Mô hình block và truy cập tuần tự

Trong `src/tape.c`, mỗi `TapeStream` theo dõi vị trí đọc và ghi bằng hai bộ đếm riêng. Khi luồng đi sang block mới, chương trình tăng bộ đếm block logic. Nếu nhiều số nguyên nằm trong cùng block, bộ đếm chỉ tăng một lần khi luồng đi qua block đó. Hàm `tape_stream_rewind()` đặt lại vị trí đếm khi tua tape, vì vậy block được đọc lại ở pha sau sẽ được tính thêm một lượt. K-way mở mỗi run đầu vào bằng một luồng riêng. Polyphase giữ vị trí đọc trên từng tape khi chuyển vai và tua tape trước khi dùng làm đầu ra. Độ dài run của Polyphase cũng được đọc, ghi qua các hàm này nên có mặt trong số liệu I/O. Số block báo cáo được tính theo vị trí byte của luồng, chưa đo số lệnh đọc hoặc ghi mà ổ đĩa thực hiện. Bản mô phỏng dùng `fseek()` để quay lại đầu tape. Với thiết bị chỉ tiến về trước, chương trình có thể ghi ra một luồng mới rồi đọc từ đầu nếu thiết bị hỗ trợ mở lại hoặc tua vật lý. Nếu thiết bị hoàn toàn không tua được, nhóm sẽ cần thêm luồng, đổi lịch sử dụng tape hoặc sao chép dữ liệu. Khi so sánh các cách này, cần tính cả chi phí sao chép, đổi luồng và thời gian di chuyển. Bản hiện tại chưa đo các chi phí đó.

## 3. Ảnh hưởng của kích thước block

Nhóm chạy trên cùng đầu vào 135.342 số với M = 10.000 và K = 2. Mỗi cấu hình được đo ba lần. Bảng dưới lấy số block và byte từ phép so sánh cùng cấu hình, thời gian từ bảng đo lặp.

| Block (byte) | K-way block đọc / ghi | Polyphase block đọc / ghi | K-way wall trung bình (ms) | Polyphase wall trung bình (ms) |
|---:|---:|---:|---:|---:|
| 4096 | 1216 / 1216 | 1823 / 1823 | 272,888 | 275,258 |
| 16384 | 316 / 316 | 462 / 462 | 253,601 | 240,708 |
| 65536 | 95 / 95 | 119 / 119 | 236,874 | 249,995 |
| 262144 | 36 / 36 | 32 / 32 | 267,897 | 259,922 |

Ở cả bốn kích thước block, K-way đọc 4.886.631 byte và ghi 4.886.631 byte. Polyphase đọc và ghi 7.443.967 byte mỗi chiều. Khi tăng kích thước block, số block logic giảm trong phép thử này, còn số byte giữ nguyên. Số block cũng phụ thuộc vào ranh giới từng luồng và số lần tua lại.

Trong ba lần đo mỗi cấu hình, K-way có wall time trung bình thấp nhất ở block 65.536 byte, còn Polyphase thấp nhất ở 16.384 byte. Tỷ lệ CPU trung bình trên wall time trung bình dao động 17,59–28,75% với K-way và 14,58–20,04% với Polyphase. Thời gian còn dao động giữa các lần chạy. Hàm `setvbuf()` điều chỉnh bộ đệm của thư viện C. Bộ đếm trong chương trình mô phỏng ranh giới block logic, vì vậy nhóm chưa xác định được kích thước trang hay lượng I/O vật lý của ổ đĩa.

Minh chứng nằm tại [bảng so sánh](../evidence/week-4/block-comparison-20261230-133957.csv), [số liệu từng lần](../evidence/week-4/block-repeat-20261230-134446.csv), [bảng trung bình](../evidence/week-4/block-repeat-summary.csv) và [ảnh so sánh](../evidence/week-4/block-size-comparison-4-configurations.jpg).

## 4. Dữ liệu 1 GB và kết quả thực nghiệm

### 4.1. Dữ liệu cảm biến mô phỏng

Nhóm nhờ AI viết `tools/generate_sensor_dataset.c` để sinh chuỗi nhiệt độ cho các trạm giả lập. Mỗi trạm có một năm 365 ngày và một giá trị mỗi phút. Nhiệt độ được ghi theo đơn vị 0,1°C. Mỗi giá trị gồm mức nền của trạm, chu kỳ ngày và mùa, nhiễu có tương quan theo thời gian và đôi lúc có điểm bất thường. Bộ sinh dùng seed 42 để có thể tạo lại cùng dữ liệu. Các giá trị này được mô phỏng, chưa phải số đo từ cảm biến ngoài thực tế.

File thử có 1.000.000.001 byte và 275.415.649 số nguyên. Bộ sinh ghi nhận 27.619 lần chèn bất thường. M = 1.000.000 phần tử tương ứng khoảng 4 MB cho mảng tạo run nếu `int` có 4 byte. Các bộ đệm I/O, heap và cấu trúc khác dùng thêm bộ nhớ. K-way và Polyphase cùng dùng K = 2, block 65.536 byte.

| Chỉ số | K-way | Polyphase |
|---|---:|---:|
| Run ban đầu | 276 | 276 |
| Lượt K-way / pha Polyphase | 9 | 12 |
| Byte đọc logic | 9.762.355.556 | 11.750.104.464 |
| Byte ghi logic | 9.762.355.556 | 11.750.104.464 |
| Tổng I/O logic (GB, 10⁹ byte) | 19,525 | 23,500 |
| Block đọc / ghi | 149.228 / 149.228 | 179.300 / 179.300 |
| Wall time (giây) | 363,009 | 428,395 |
| CPU time (giây) | 104,391 | 131,141 |
| CPU / wall time | 28,76% | 30,61% |
| Kiểm tra đầu ra | PASS | PASS |

Trong lần đo này, Polyphase dùng nhiều hơn khoảng 20,36% I/O logic. Mỗi pha Polyphase có thể chỉ xử lý một phần dữ liệu, nên không thể so trực tiếp số pha với số lượt K-way đi qua toàn bộ file. Công cụ kiểm tra thứ tự đầu ra, số phần tử, tổng và XOR của các giá trị. Cách kiểm tra này vẫn có thể bỏ sót một số thay đổi của tập giá trị.

Minh chứng nằm tại [CSV cảm biến](../evidence/week-4/benchmark-sensor-1gb-20261230-145325.csv) và [ảnh kết quả](../evidence/week-4/benchmark-sensor-1gb.jpg).

### 4.2. Đối chiếu với dữ liệu ngẫu nhiên và NOAA

Nhóm chạy lại dữ liệu số nguyên giả ngẫu nhiên của tuần 3 là 1.000.000.003 byte của tuần 3 với M = 1.000.000, K = 2 và block 65.536 byte. K-way tạo 136 run và cần 8 lượt trộn. Polyphase thực hiện 10 pha. Tổng I/O logic của K-way là 17,566 GB, của Polyphase là 20,793 GB. Wall time tương ứng là 280,921 và 329,260 giây. Cả hai đầu ra đều PASS. Kết quả nằm tại [CSV 1 GB](../evidence/week-4/benchmark-1gb-20261230-135348.csv).

Nhóm lọc thêm nhiệt độ cao nhất ngày TMAX năm 2010 từ [NOAA GHCN-Daily](https://www.ncei.noaa.gov/pub/data/ghcn/daily/by_year/). Nhóm bỏ giá trị thiếu và chỉ giữ các giá trị nguyên có cờ chất lượng trống. Theo [tài liệu NOAA](https://www.ncei.noaa.gov/pub/data/ghcn/daily/readme.txt), TMAX dùng đơn vị 0,1°C. File sau lọc có 5.824.938 giá trị, dung lượng 22.342.082 byte. Với M = 100.000, K = 2 và block 65.536 byte, cả hai thuật toán PASS. K-way có 59 run, 6 lượt trộn. Polyphase cần 9 pha. Đây là phép thử nhỏ với dữ liệu quan trắc thật. Kết quả nằm tại [CSV NOAA](../evidence/week-4/benchmark-noaa-2010.csv).

### 4.3. CPU và I/O

Với dữ liệu cảm biến 1 GB, tỷ lệ CPU trên wall time là 28,76% cho K-way và 30,61% cho Polyphase. Thời gian còn lại có thể gồm lúc chờ I/O hoặc chờ được lập lịch. Nhóm chưa đo hoạt động của ổ đĩa để tách riêng thời gian chờ I/O. Mỗi cấu hình 1 GB mới chạy một lần nên chưa thể kết luận thuật toán nào luôn nhanh hơn. Các lần đo lặp ở mục 3 dùng bộ dữ liệu nhỏ.

## 5. Số lượt trộn và kiểm thử

Gọi N là số phần tử, M là số phần tử tối đa khi tạo run và K là số run tối đa trong một nhóm trộn. Với N > 0, ta có R₀ = ⌈N/M⌉. Sau mỗi lượt K-way, số run còn lại là Rᵢ₊₁ = ⌈Rᵢ/K⌉. Số lượt trộn là số nguyên nhỏ nhất p sao cho Kᵖ ≥ R₀, tức p = ⌈logₖ R₀⌉ với K ≥ 2. Nếu R₀ = 1 thì p = 0. Chương trình xử lý riêng đầu vào rỗng. Với dữ liệu cảm biến, R₀ = ⌈275.415.649 / 1.000.000⌉ = 276. Số run lần lượt là 276 → 138 → 69 → 35 → 18 → 9 → 5 → 3 → 2 → 1. Công thức dự đoán 9 lượt, đúng bằng số lượt đo được. Mỗi lần cập nhật heap trong một nhóm K-way có chi phí tối đa O(log K).

Nếu mỗi lượt đọc và ghi toàn bộ S byte thì tổng I/O lý tưởng kể cả tạo run là 2S(1 + p). Trong chương trình, nhóm chỉ có một run được chuyển tiếp mà không cần trộn. Kích thước biểu diễn văn bản cũng có thể thay đổi. Với S = 1.000.000.001 byte, mô hình đọc ghi toàn bộ file dự đoán khoảng 20 GB. Kết quả đo là 19,525 GB, thấp hơn khoảng 2,38%. Chênh lệch này thuộc về mô hình I/O đơn giản, còn số lượt trộn vẫn khớp công thức. Bộ kiểm thử Polyphase đạt 12/12, gồm hand trace, một phần tử, dữ liệu trùng, đầu vào rỗng hoặc sai, run rỗng, nhiều lần đổi vai và bốn kích thước bộ đệm. Bộ kiểm thử K-way đạt 7/7, gồm nhiều giá trị K và trường hợp không cần trộn. Bài hand trace của Polyphase có 3 run và 2 pha. Test riêng `tests/test_tape_block_io.c` kiểm tra đọc, ghi và tua lại tape. Log và ảnh nằm trong [thư mục minh chứng tuần 4](../evidence/week-4/).

Kết quả đối chiếu 21 run với ví dụ TAOCP mục 5.4.2 được trình bày ở mục 5 của [báo cáo tuần 3](../Week3/Weekly_Report.md). Tuần này nhóm giữ kết quả đó làm mốc tham khảo. Sáu pha có lượng dữ liệu tương ứng 16, 15, 15, 16, 13 và 21 run ban đầu. Cộng lượt phân phối theo mô hình, số lượt tương đương là (21 + 16 + 15 + 15 + 16 + 13 + 21) / 21 = 5,5714. Giá trị lý thuyết cũng là 5,5714, cho sai lệch đã báo cáo 0%.

## 6. Teach-Back và Self-Explanation

### 6.1. Trịnh Chí Bảo – K-way và benchmark

Trong `merge_runs()`, heap giữ giá trị nhỏ nhất hiện còn của mỗi run. Sau khi ghi gốc, chương trình dùng `run_id` để đọc tiếp đúng run vừa lấy số. Nếu còn giá trị, chương trình thay gốc và gọi `heapify_down()` vì run đã được sắp xếp. Khi run cạn, chương trình loại gốc. Em đối chiếu số run dự đoán với số đo và dùng cùng N, M, K khi so sánh hai thuật toán. Trong benchmark, em lấy số block từ `IOStats`, in ra terminal và ghi vào CSV cùng số byte, wall time và CPU time.

### 6.2. Lê Thanh Liêm – Tape và Polyphase

Em theo dõi vị trí byte riêng cho mỗi luồng đọc và ghi. Khi sang block mới, bộ đếm tăng một lần. Ví dụ với block 4 byte, đọc lần lượt 3, 5 và 2 byte sẽ đi qua 3 block. Nếu tua về đầu rồi đọc lại block đầu, bộ đếm tăng thêm một lần. Trong Polyphase, độ dài ở đầu run giúp em xác định lúc dừng đọc và đổi vai tape. Nếu tape chỉ tiến về trước, em cần tính thêm chi phí đổi luồng hoặc sao chép khi không thể quay lại vị trí đầu.

### 6.3. Giải thích theo yêu cầu đề tài

1. **So sánh thuật toán.** Hai thuật toán dùng cùng đầu vào và K = 2. K-way trộn theo lượt, còn Polyphase đổi vai khi một tape đầu vào cạn. Em so sánh tổng byte đọc, ghi để thấy chi phí xử lý dữ liệu trung gian.
2. **Byte và block.** Em cộng byte qua hàm đọc, ghi và đếm ranh giới block riêng cho từng luồng. Số block giảm khi tăng kích thước block trong phép thử nhỏ. Muốn biết số lần truyền trang thực cần theo dõi hệ thống I/O.
3. **Quy mô.** File mô phỏng có hơn 1 GB. Mảng tạo run giữ tối đa một triệu số. Em dùng wall time và tổng byte đọc, ghi để so sánh chi phí hai thuật toán.
4. **Nghiên cứu.** Em giữ ví dụ ba tape, 21 run ở tuần 3 làm cơ sở đối chiếu TAOCP. Lượt tương đương theo ví dụ khác số pha đổi vai tape và khác tổng byte đọc, ghi thực tế của chương trình.
5. **Số lượt và thời gian.** Em tính R₀ rồi chia cho K và làm tròn lên ở mỗi lượt. Với 276 run, dự đoán 9 lượt K-way khớp số đo. Tỷ lệ CPU trên wall time giúp đánh giá phần thời gian tiến trình dùng CPU. Để xác định mức chờ ổ đĩa cần thêm số liệu theo dõi I/O.

## 7. Sử dụng AI và tự đánh giá

Trong tuần 4, nhóm dùng ChatGPT để tìm cách triển khai bộ đếm block, đọc các đoạn mã liên quan và kiểm tra lỗi khi build. Công cụ gợi ý phương án, cấu trúc hàm và đề xuất đoạn mã cho phần tape và bộ sinh dữ liệu cảm biến. Nhóm build lại chương trình, chạy bộ kiểm thử và đối chiếu số liệu trong CSV. 

### AI Usage Log

| Công cụ | Nội dung yêu cầu, tóm tắt | Kết quả hỗ trợ | Phần kiểm tra và hoàn thiện |
|---|---|---|---|
| ChatGPT | Hướng dẫn nối bộ đếm vào K-way và Polyphase | Gợi ý vị trí đọc, ghi run cần đi qua hàm của `TapeStream` | Build lại, chạy 7/7 test K-way, 12/12 test Polyphase và kiểm tra số block trong benchmark. |
| ChatGPT | Kiểm tra cách đưa số block vào benchmark | Đối chiếu `benchmark.h`, `benchmark.c` và `run_benchmark.c`, thử build trên bản sao | Sau khi ghép commit, chạy benchmark và kiểm tra hai cột `blocks_read`, `blocks_written` trong CSV. |
| ChatGPT | Gợi ý cách tạo dữ liệu nhiệt độ có thể lặp lại | Viết `tools/generate_sensor_dataset.c` với chu kỳ ngày, mùa, nhiễu và seed cố định | Build bộ sinh, so sánh hai file nhỏ cùng seed rồi chạy benchmark 1 GB. |
| ChatGPT | Đối chiếu số lượt trộn và phân tích tỷ lệ CPU | Hỗ trợ tính R₀, số lượt K-way và tỷ lệ CPU trên wall time từ CSV | So với số lượt chương trình ghi nhận. Giữ giới hạn khi nhận xét về I/O vật lý. |
| ChatGPT | Gợi ý cách triển khai và nối bộ đếm block với luồng tape | Gợi ý lưu vị trí theo từng luồng, cập nhật bộ đếm khi đọc, ghi hoặc tua lại; đề xuất điều chỉnh các hàm trong `src/tape.c` và `src/tape.h` | Kiểm tra bằng block 4 byte, đọc qua ranh giới, ghi và đọc lại sau khi tua. |
| ChatGPT | Gợi ý cách tích hợp bộ đếm vào K-way và Polyphase | Gợi ý nối các thao tác đọc, ghi với `TapeStream` và truyền `IOStats` qua các hàm | Build lại, chạy bộ kiểm thử hai thuật toán và đối chiếu số block trong benchmark. |
| ChatGPT | Gợi ý cách bổ sung thống kê vào benchmark | Hỗ trợ xác định vị trí lấy số block từ `IOStats`, in kết quả và ghi thêm cột CSV | Kiểm tra các cột mới trên CSV và đối chiếu với kết quả in ra terminal. |
| ChatGPT | Hỗ trợ lệnh build và chạy test | Gợi ý lệnh GCC, các file nguồn cần liên kết và cách chạy bộ kiểm thử trong PowerShell | Build lại tại thư mục gốc, kiểm tra cảnh báo và đối chiếu kết quả PASS/FAIL. |
| ChatGPT | Hỗ trợ chỉnh định dạng Markdown cho báo cáo | Gợi ý sắp xếp tiêu đề, bảng và danh sách để báo cáo dễ đọc | Rà lại bố cục và kiểm tra nội dung sau khi chỉnh định dạng. |

Ở phần đếm block, phiên bản đầu mới có hàm đếm riêng. Chỉ chạy test hàm này chưa cho biết K-way và Polyphase đã gọi bộ đếm hay chưa. Nhóm cần kiểm tra các luồng đọc, ghi trong hai thuật toán và chạy benchmark để xác nhận số block xuất hiện trong CSV. Khi xem ba file benchmark được gửi lần đầu, nhóm thấy chúng còn giống bản cũ. Sau khi bổ sung các trường block, nhóm build trên bản sao và chạy thử cả hai thuật toán trước khi ghép mã.

## 8. Hướng dẫn chạy lại

Build từ thư mục gốc bằng PowerShell và GCC MSYS2 UCRT64.

```powershell
$env:Path = 'C:\msys64\ucrt64\bin;' + $env:Path
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tools\run_benchmark.c .\src\benchmark.c .\src\kway_sort.c .\src\polyphase_sort.c .\src\polyphase_tape.c .\src\tape.c -o .\benchmark.exe
gcc -std=c11 -O2 -Wall -Wextra -Wpedantic .\tools\generate_sensor_dataset.c -o .\generate_sensor_dataset.exe
New-Item -ItemType Directory -Force .\data, .\evidence\week-4 | Out-Null
```

Nếu chưa có file đầu vào, sinh dữ liệu bằng lệnh dưới đây. Bộ sinh từ chối ghi đè file đã tồn tại.

```powershell
.\generate_sensor_dataset.exe .\data\sensor-temperature-1gb.txt 1000000000
```

Trước khi chạy, kiểm tra dung lượng trống và chọn tên mới cho file đầu ra và CSV để giữ kết quả cũ.

```powershell
$stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
.\benchmark.exe .\data\sensor-temperature-1gb.txt ".\data\sensor-kway-$stamp.txt" ".\data\sensor-poly-$stamp.txt" 1000000 65536 ".\evidence\week-4\benchmark-sensor-$stamp.csv"
```

Khi chạy lại với cùng đường dẫn CSV, chương trình ghi nối thêm kết quả. Dữ liệu và các file đầu ra lớn được giữ trên máy. Nhóm lưu CSV trong thư mục minh chứng để có thể xem kết quả mà không cần tải các file dữ liệu lớn.


## 9. Tự ôn vấn đáp và tự đánh giá

### 9.1. Câu hỏi và trả lời

**1. Vì sao cần External Merge Sort?**

Khi file lớn hơn bộ nhớ cho phép, chương trình đọc tối đa M số vào mảng, sắp xếp rồi ghi thành run trên đĩa. Sau đó chương trình trộn các run để tạo file kết quả.

**2. Số run ban đầu và số lượt trộn K-way tính như thế nào?**

Với N > 0 và M > 0, R₀ = ⌈N/M⌉. Mỗi lượt gom tối đa K run nên số run còn lại là ⌈Rᵢ/K⌉. Với K ≥ 2, số lượt là số nguyên nhỏ nhất p sao cho Kᵖ ≥ R₀. Nếu chỉ có một run thì không cần trộn.

**3. Ví dụ N = 6, M = 2, K = 2 có bao nhiêu lượt trộn?**

Có 3 run ban đầu. Sau lượt thứ nhất còn 2 run, sau lượt thứ hai còn 1 run. Vậy có 2 lượt trộn và 1 lượt tạo run.

**4. Vì sao K-way dùng min-heap?**

Heap giữ phần tử hiện tại của mỗi run. Gốc heap là số nhỏ nhất trong các số đang xét. Sau khi ghi số đó, chương trình đọc tiếp từ đúng run rồi cập nhật heap. Mỗi lần cập nhật có chi phí tối đa O(log K).

**5. Vì sao có thể thay gốc heap rồi gọi heapify_down()?**

Mỗi run đã được sắp tăng dần. Số tiếp theo của run không nhỏ hơn số vừa ghi, nên khi thay gốc chỉ cần chỉnh xuống. Nếu run hết số thì loại gốc khỏi heap.

**6. Polyphase dùng ba tape để làm gì?**

Hai tape cung cấp run để trộn, tape còn lại nhận kết quả. Khi một tape đầu vào cạn, chương trình đổi vai tape và tiếp tục. Độ dài run giúp bộ đọc biết khi nào đã đọc hết một run. Có lúc cần run giả để sắp xếp lịch trộn.

**7. Byte I/O và block I/O trong chương trình khác nhau thế nào?**

Byte I/O là số byte dữ liệu được các hàm đọc, ghi xử lý. Block I/O ở đây đếm theo vị trí byte và kích thước block của từng luồng. Số block logic có thể tăng khi tua lại và đọc lại. Chương trình chưa đo trực tiếp các lần truy cập ổ đĩa.

**8. Tăng kích thước block có làm giảm tổng byte I/O không?**

Trong phép thử nhỏ của nhóm, tăng block làm giảm số block được đếm nhưng tổng byte của mỗi thuật toán giữ nguyên. Thời gian chạy có dao động. Cần đo thêm để biết ảnh hưởng ổn định của kích thước bộ đệm.

**9. Kết quả 1 GB cho thấy điều gì?**

Với dữ liệu cảm biến mô phỏng, K-way có 9 lượt trộn và khoảng 19,525 GB I/O logic. Polyphase có 12 pha và khoảng 23,500 GB I/O logic. Hai loại lượt có phạm vi xử lý khác nhau. Mỗi cấu hình mới đo một lần nên chưa đủ để kết luận thuật toán nào luôn nhanh hơn.

**10. Vì sao CPU time thấp hơn wall time?**

Wall time là thời gian thực từ lúc bắt đầu đến lúc kết thúc. CPU time là thời gian tiến trình dùng CPU. Phần chênh lệch có thể gồm thời gian chờ I/O và chờ được lập lịch. Muốn biết riêng thời gian chờ ổ đĩa cần đo thêm.

### 9.2. Tự đánh giá và hướng cải thiện

**Trịnh Chí Bảo**

Khi làm phần K-way và benchmark, em thấy khó nhất là đối chiếu số lượt trộn với số run còn lại khi số run không chia hết cho K. Em kiểm tra lại bằng cách tính số run sau từng lượt rồi so với kết quả test. Nếu có thêm hai tuần, em muốn thử thêm các giá trị K và M để xem số lượt trộn và thời gian chạy thay đổi ra sao.

**Lê Thanh Liêm**

Khi làm phần tape, em thấy khó nhất là đếm block khi tua lại luồng. Em dùng file nhỏ để theo dõi vị trí đọc, ghi và kiểm tra số block sau khi tua. Nếu có thêm hai tuần, em muốn thử thêm các trường hợp đọc và ghi qua nhiều ranh giới block, rồi tua tape và kiểm tra lại số block đếm được.

## Tài liệu tham khảo

- [GitHub Repository](https://github.com/LeThanhLiem298/External-Tape-Merge-Sort-Simulator)
- Donald E. Knuth, *The Art of Computer Programming*, Volume 3, Section 5.4.
- [NOAA GHCN-Daily](https://www.ncei.noaa.gov/products/land-based-station/global-historical-climatology-network-daily) và [hướng dẫn định dạng](https://www.ncei.noaa.gov/pub/data/ghcn/daily/readme.txt).
- [Microsoft Learn – GetProcessTimes](https://learn.microsoft.com/en-us/windows/win32/api/processthreadsapi/nf-processthreadsapi-getprocesstimes).
