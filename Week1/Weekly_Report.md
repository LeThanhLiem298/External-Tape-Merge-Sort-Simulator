# BÁO CÁO TUẦN 1 – TÌM HIỂU VÀ LẬP KẾ HOẠCH

## Mô phỏng External (Tape) Merge Sort

**Môn học:** DASA240179E_01FIE – Cấu trúc dữ liệu và Giải thuật

**Giảng viên:** Huỳnh Xuân Phụng

**Thành viên nhóm:**
- MSSV: 25110009 – Trịnh Chí Bảo
- MSSV: 25110035 – Lê Thanh Liêm

**Tài liệu tham khảo của dự án:** *The Art of Computer Programming,
Volume 3, Section 5.4 – External Sorting*

**Kỳ báo cáo:** Tuần 1

**Chủ đề:** Tìm hiểu và lập kế hoạch

## 1. Giới thiệu

### 1.1. Bối cảnh

Nhiều ứng dụng trong khoa học máy tính cần thực hiện thao tác sắp xếp dữ
liệu. Các thuật toán sắp xếp thông thường thường giả định rằng toàn bộ
dữ liệu có thể được lưu trong bộ nhớ chính (RAM). Tuy nhiên, giả định
này không phù hợp khi dữ liệu có kích thước rất lớn.

Khi dữ liệu không thể chứa hết trong RAM, việc tải toàn bộ dữ liệu vào
bộ nhớ có thể kém hiệu quả hoặc không khả thi. Khi đó, có thể sử dụng
các phương pháp sắp xếp ngoài (External Sorting), trong đó bộ nhớ lưu
trữ thứ cấp như tệp hoặc băng từ mô phỏng được dùng để xử lý dữ liệu.

External Merge Sort là một phương pháp sắp xếp ngoài phổ biến. Thuật
toán chia dữ liệu thành các phần nhỏ có thể lưu trong bộ nhớ, sắp xếp
từng phần riêng biệt, sau đó trộn các phần đã sắp xếp để tạo kết quả
cuối cùng.

### 1.2. Tổng quan dự án

Dự án tập trung nghiên cứu và phát triển các phương pháp sắp xếp ngoài,
đặc biệt là Classical K-way Merge và Polyphase Merge.

Dự án kế thừa phiên bản triển khai ở giai đoạn đầu, hiện đã có khả năng
tạo các run dữ liệu, trộn dữ liệu từ tệp và thực hiện K-way Merge với
giá trị K có thể cấu hình.

Trong giai đoạn hoàn thiện, nhóm sẽ mở rộng trình mô phỏng để so sánh
Classical K-way Merge và Polyphase Merge, tập trung vào số lượt trộn
(merge passes) và chi phí vào/ra (I/O).

Trình mô phỏng sẽ cho phép cấu hình kích thước bộ đệm bộ nhớ và kích
thước khối/trang (block/page), ghi nhận số byte được đọc và ghi từ/đến
bộ nhớ lưu trữ thứ cấp, sau đó đánh giá hiệu năng bằng các tập dữ liệu
lớn.

### 1.3. Mục tiêu dự án

- Tìm hiểu và phát triển các phương pháp sắp xếp ngoài phù hợp với dữ
    liệu không thể lưu trữ hoàn toàn trong bộ nhớ chính.
- Phát triển Polyphase Merge và so sánh hiệu năng với Classical K-way
    Merge.
- Đo tổng số byte được đọc và ghi trong quá trình sắp xếp.
- Nghiên cứu ảnh hưởng của kích thước bộ đệm bộ nhớ và kích thước
    khối/trang đến chi phí I/O.
- Đánh giá hiệu năng bằng tập dữ liệu thực tế có kích thước ít nhất 1
    GB.
- So sánh kết quả phân tích lý thuyết với kết quả thực nghiệm.
- Nghiên cứu sự cân bằng giữa chi phí xử lý CPU và chi phí I/O bên
    ngoài.

## 2. Phát biểu lại bài toán

Bài toán chính là làm thế nào để sắp xếp các tập dữ liệu rất lớn khi
dung lượng bộ nhớ chính không đủ để chứa toàn bộ dữ liệu.

Khi tập dữ liệu lớn hơn đáng kể so với RAM, cần sử dụng kỹ thuật sắp xếp
ngoài. Kỹ thuật này chia dữ liệu thành các phần nhỏ hơn và sử dụng bộ
nhớ lưu trữ thứ cấp để lưu các kết quả trung gian đã được sắp xếp.

Dự án tập trung nghiên cứu và so sánh hai phương pháp:

- **Classical K-way Merge:** Trộn nhiều run đã sắp xếp trong mỗi lượt
    cho đến khi thu được một tập dữ liệu đã sắp xếp hoàn chỉnh.
- **Polyphase Merge:** Phân phối các run trên nhiều băng từ hoặc luồng
    dữ liệu, sau đó trộn theo một lịch trình xác định nhằm hạn chế các
    lượt trộn không cần thiết.

Nhóm sẽ phân tích hiệu quả của hai phương pháp theo kích thước tập dữ
liệu, dung lượng bộ đệm, thứ tự trộn và kích thước khối/trang. Các câu
hỏi chính gồm:

1. Polyphase Merge khác Classical K-way Merge như thế nào về số lượt
    trộn và tổng chi phí I/O?
2. Kích thước bộ đệm và khối/trang ảnh hưởng thế nào đến số byte được
    đọc và ghi?
3. Có thể sắp xếp tập dữ liệu ít nhất 1 GB như thế nào khi bộ đệm bộ
    nhớ nhỏ hơn tập dữ liệu ít nhất 10 lần?
4. Kết quả thực nghiệm phù hợp với dự đoán lý thuyết về số lượt trộn ở
    mức độ nào?
5. Trong các cấu hình khác nhau, quá trình sắp xếp bị giới hạn chủ yếu
    bởi CPU hay bởi I/O bên ngoài?

Mục tiêu cuối cùng là xây dựng trình mô phỏng thể hiện các phương pháp
sắp xếp ngoài, ghi nhận chi phí I/O và cung cấp dữ liệu thực nghiệm để
đánh giá hiệu năng.

## 3. Phương pháp đề xuất và cấu trúc dữ liệu

### 3.1. Phương pháp đề xuất

Dự án sử dụng External Merge Sort làm phương pháp sắp xếp chính. Thay vì
tải toàn bộ dữ liệu vào RAM, trình mô phỏng chia dữ liệu thành các phần
nhỏ phù hợp với dung lượng bộ đệm được cấu hình.

Quy trình dự kiến gồm:

1. **Tạo run (Run Generation):** Đọc một phần dữ liệu phù hợp với bộ
    đệm, sắp xếp phần dữ liệu đó trong RAM rồi ghi thành một run đã sắp
    xếp vào tệp bên ngoài.
2. **Giai đoạn trộn (Merge Phase):** Kết hợp nhiều run đã sắp xếp để
    tạo thành các run lớn hơn. Trình mô phỏng hỗ trợ Classical K-way
    Merge và Polyphase Merge để so sánh.
3. **Đo lường I/O:** Ghi nhận số byte được đọc và ghi trong từng thao
    tác.
4. **Đánh giá hiệu năng:** Thử nghiệm với kích thước dữ liệu, dung
    lượng bộ đệm, thứ tự trộn và kích thước khối/trang khác nhau.
5. **So sánh kết quả:** Đối chiếu kết quả đo được với dự đoán lý
    thuyết.

### 3.2. Các cấu trúc dữ liệu đề xuất

| Cấu trúc dữ liệu | Chức năng |
|---|---|
| Mảng / Bộ đệm bộ nhớ | Tạm thời lưu dữ liệu trong RAM khi tạo run ban đầu. |
| Tệp run đã sắp xếp | Lưu trữ bên ngoài các phần dữ liệu trung gian đã sắp xếp. |
| Min-Heap | Xác định phần tử nhỏ nhất hiện tại trong nhiều run khi K-way Merge. |
| Mô hình băng từ / luồng | Mô phỏng các luồng đầu vào và đầu ra truy cập tuần tự. |
| Bộ đếm I/O | Theo dõi tổng số byte được đọc và ghi. |
| Cấu trúc cấu hình | Lưu kích thước dữ liệu, dung lượng bộ đệm, thứ tự trộn và kích thước khối/trang. |

### 3.3. Giải thích lựa chọn phương pháp

External Merge Sort phù hợp vì có thể xử lý tập dữ liệu lớn hơn dung
lượng RAM. Tại mỗi thời điểm, thuật toán chỉ cần giữ một phần giới hạn
dữ liệu trong bộ nhớ.

Bộ đệm bộ nhớ giúp kiểm soát lượng dữ liệu trong RAM. Các tệp run lưu
kết quả trung gian ở bộ nhớ ngoài. Min-Heap phù hợp với Classical K-way
Merge vì giúp xác định hiệu quả phần tử nhỏ nhất hiện tại trong nhiều
run.

Mô hình băng từ/luồng cần thiết để mô phỏng lưu trữ truy cập tuần tự và
nghiên cứu ảnh hưởng của lịch trình trộn đến số lượt trộn và chi phí
I/O. Bộ đếm I/O cung cấp số liệu định lượng để so sánh kết quả thực
nghiệm với phân tích lý thuyết.

## 4. Mô phỏng bằng tay (Hand Trace)

### 4.1. Dữ liệu đầu vào và cấu hình

**Dữ liệu đầu vào:** `42, 17, 8, 33, 25, 10`

- Số lượng phần tử: 6
- Dung lượng bộ đệm: 2 phần tử
- Thứ tự trộn: 2-way merge
- Số run ban đầu: 3

### 4.2. Tạo run

Dữ liệu được chia thành ba phần, mỗi phần tối đa hai phần tử và được sắp xếp riêng trong RAM.

| Run | Dữ liệu ban đầu | Run sau khi sắp xếp |
|---|---|---|
| 1 | 42, 17 | 17, 42 |
| 2 | 8, 33 | 8, 33 |
| 3 | 25, 10 | 10, 25 |

Sau giai đoạn tạo run,

Sau giai đoạn tạo run, ba run đã sắp xếp được lưu vào các tệp bên ngoài.

### 4.3. Lượt trộn thứ nhất

Run 1 (17, 42) và Run 2 (8, 33) được trộn thành:

 8, 17, 33, 42

Run 3 chưa được trộn trong lượt này và vẫn là:

10, 25

### 4.4. Lượt trộn thứ hai

Sau lượt trộn thứ nhất, còn lại hai run:

- Run A: 8, 17, 33, 42
- Run B: 10, 25

### 4.5. Kết quả cuối cùng

Run A và Run B được trộn để thu được:

**8, 10, 17, 25, 33, 42**

Ví dụ cho thấy dữ liệu được chia thành các phần phù hợp với dung lượng
bộ nhớ, tạo thành các run đã sắp xếp rồi được trộn qua các lượt liên
tiếp.

### 4.6. Bằng chứng viết tay

Vì có sáu phần tử và dung lượng bộ đệm là hai phần tử nên ban đầu có ba
run. Với quy trình trộn 2-way, cần hai lượt trộn để thu được kết quả
cuối cùng.

Bằng chứng mô phỏng bằng tay được lưu trong thư mục
`evidence/week-1/hand-trace.jpg` của repository GitHub.

## 5. Kế hoạch kiểm thử

### 5.1. Mục tiêu kiểm thử

Kiểm thử nhằm xác nhận trình mô phỏng hoạt động chính xác và đáng tin
cậy. Nội dung tập trung vào tính đúng đắn của kết quả sắp xếp, giới hạn
bộ đệm, quá trình trộn và các thao tác I/O.

### 5.2. Các trường hợp kiểm thử dự kiến

| Trường hợp | Dữ liệu / cấu hình | Kết quả mong đợi |
|---|---|---|
| Tập dữ liệu nhỏ chưa sắp xếp | 5–8 phần tử chưa sắp xếp | Đầu ra tăng dần. |
| Dữ liệu đã sắp xếp | Tập dữ liệu đã sắp xếp | Kết quả vẫn đúng thứ tự. |
| Dữ liệu sắp xếp ngược | Tập dữ liệu giảm dần | Đầu ra tăng dần. |
| Dữ liệu có phần tử trùng | Có các giá trị lặp | Giữ đầy đủ phần tử trùng và sắp xếp đúng. |
| Tệp đầu vào rỗng | Tệp không có phần tử | Xử lý được mà không bị lỗi. |
| Tập dữ liệu lớn | Lớn hơn bộ đệm | Sắp xếp bằng bộ nhớ ngoài. |
| Thứ tự trộn khác nhau | Nhiều giá trị K | Kết quả sắp xếp đều chính xác. |
| Kích thước khối/trang khác nhau | Nhiều kích thước khối/trang | Ghi nhận được thông tin I/O tương ứng. |

### 5.3. Tiêu chí đánh giá

- **Tính đúng đắn:** Đầu ra tăng dần và chứa đầy đủ phần tử đầu vào.
- **Giới hạn bộ đệm:** Quá trình sắp xếp tuân thủ dung lượng bộ đệm đã
    cấu hình.
- **Tính đúng đắn của trộn:** Cả hai phương pháp tạo ra kết quả chính
    xác.
- **Đo lường I/O:** Ghi nhận số byte được đọc và ghi.
- **Hiệu năng:** Ghi nhận và so sánh số lượt trộn, tổng lượng I/O và
    thời gian thực thi.

### 5.4. Cấu hình thử nghiệm dự kiến

- Kích thước tập dữ liệu.
- Dung lượng bộ đệm bộ nhớ.
- Thứ tự trộn (giá trị K).
- Kích thước khối/trang.
- Phương pháp trộn (Classical K-way Merge và Polyphase Merge).

## 6. Đánh giá phiên bản triển khai vòng đầu

### 6.1. Chức năng hiện có

Phiên bản đầu là nền tảng để nhóm tiếp tục phát triển trình mô phỏng.
Các chức năng hiện có gồm:

- **Tạo run:** Chia dữ liệu thành các phần nhỏ, sắp xếp và lưu thành
    tệp tạm bên ngoài.
- **Classical K-way Merge:** Trộn nhiều run với thứ tự trộn có thể cấu
    hình.
- **Min-Heap:** Xác định phần tử nhỏ nhất hiện tại trong nhiều run.
- **Bộ đếm I/O:** Theo dõi số byte logic được đọc và ghi.
- **Kiểm thử và benchmark:** Có cấu hình kiểm thử và đo hiệu năng.

### 6.2. Những hạn chế đã xác định

1. **Polyphase Merge:** Chưa triển khai đầy đủ lịch trình, phân phối
    run và luân chuyển băng từ.
2. **Thống kê I/O:** Bộ đếm hiện tại ghi nhận số byte logic được chương
    trình xử lý, không nhất thiết phản ánh I/O thực tế của ổ đĩa.
3. **Đo thời gian:** Benchmark hiện phân tích CPU time; cần bổ sung
    wall-clock time để đánh giá tổng thời gian thực tế.
4. **Dữ liệu lớn:** Cần bổ sung và ghi lại thử nghiệm với tập dữ liệu
    ít nhất 1 GB.
5. **Phân tích lý thuyết:** Cần tính toán số lượt trộn dự kiến dựa trên
    kích thước dữ liệu, bộ đệm và thứ tự trộn.

### 6.3. Những cải tiến dự kiến

- Triển khai Polyphase Merge.
- So sánh Polyphase Merge với Classical K-way Merge trong cùng điều
    kiện cấu hình.
- Cải thiện đo lường I/O và bổ sung khả năng thay đổi kích thước
    khối/trang.
- Thử nghiệm với tập dữ liệu ít nhất 1 GB.
- Ghi nhận wall-clock time và tổng lượng I/O.
- So sánh kết quả thực nghiệm với dự đoán lý thuyết.

Nhóm sẽ sử dụng phiên bản đầu làm nền tảng và mở rộng mã nguồn hiện có
thay vì loại bỏ toàn bộ mà không có lý do.

## 7. Kế hoạch dự án và phân công công việc

### 7.1. Kế hoạch dự án

| Giai đoạn | Công việc | Kết quả dự kiến |
|---|---|---|
| 1. Nghiên cứu, thiết kế và lập kế hoạch | Tìm hiểu yêu cầu, nghiên cứu External Merge Sort, phân tích phiên bản hiện có, lập kế hoạch thiết kế và kiểm thử. | Hiểu bài toán, giải pháp và kế hoạch thực hiện. |
| 2. Triển khai | Phát triển Polyphase Merge và cải thiện phân tích I/O. | Các thuật toán được triển khai và có kết quả kiểm thử ban đầu. |
| 3. Kiểm thử và phân tích | Thử nghiệm với dữ liệu, bộ đệm, thứ tự trộn và kích thước khối/trang khác nhau. | Kết quả kiểm thử và phân tích để so sánh lý thuyết với thực nghiệm. |
| 4. Hoàn thiện | Hoàn thiện dự án, phân tích kết quả, viết báo cáo và chuẩn bị trình bày. | Sản phẩm, tài liệu, kết quả kiểm thử và bài trình bày hoàn chỉnh. |

### 7.2. Phân công nhiệm vụ

| Thành viên | Nhiệm vụ |
|---|---|
| Trịnh Chí Bảo (25110009) | Nghiên cứu cơ chế External Merge, phân tích mã nguồn, phát triển Classical K-way Merge và thực hiện phân tích toán học. |
| Lê Thanh Liêm (25110035) | Nghiên cứu Polyphase Merge, phát triển mô phỏng băng từ/luồng, cải thiện phân tích I/O và xây dựng tài nguyên benchmark. |
| Cả hai | Cùng phân tích thiết kế, kiểm thử, so sánh kết quả và chuẩn bị trình bày cá nhân. |

### 7.3. Phối hợp và rà soát

Hai thành viên sẽ thường xuyên rà soát công việc của nhau để bảo đảm
giải pháp phù hợp yêu cầu dự án.

Mỗi thành viên cần nắm tổng thể dự án, bao gồm cơ chế sắp xếp, cấu trúc
dữ liệu, phân tích I/O và kết quả kiểm thử. Việc phân chia nhiệm vụ nhằm
tổ chức công việc hiệu quả, không có nghĩa mỗi thành viên chỉ cần hiểu
phần việc được giao.

## 8. Liên hệ với nội dung môn học (Syllabus Mapping)

Dự án vận dụng các nội dung thuộc môn Cấu trúc dữ liệu và Giải thuật như sau:

| Chủ đề kiến thức | Ứng dụng trong dự án |
|---|---|
| Sorting Algorithms – Thuật toán sắp xếp | Tìm hiểu quy trình sắp xếp dữ liệu và External Merge Sort. |
| External Sorting – Sắp xếp ngoài | Tạo các run đã sắp xếp và xử lý dữ liệu không thể chứa toàn bộ trong RAM. |
| Merge Algorithms – Thuật toán trộn | Áp dụng Classical K-way Merge và Polyphase Merge để kết hợp các run. |
| Heap Data Structures – Cấu trúc Heap | Sử dụng Min-Heap để chọn phần tử nhỏ nhất hiện tại trong quá trình trộn. |
| Arrays and Memory Management – Mảng và quản lý bộ nhớ | Sử dụng bộ đệm để kiểm soát lượng dữ liệu được lưu trong RAM. |
| Algorithm Analysis – Phân tích thuật toán | Đánh giá số lượt trộn, mức sử dụng bộ nhớ, thời gian CPU và chi phí I/O. |
| File Handling – Xử lý tệp | Đọc và ghi các run trung gian bằng tệp ngoài hoặc băng từ mô phỏng. |

Các chủ đề trên là phần liên hệ kiến thức với dự án. Nhóm cần đối chiếu
tên chủ đề với syllabus chính thức của môn học trước khi nộp.

## 9. Teach-Back cá nhân

### 9.1. Thành viên 1 – Giải thích và trình bày hiểu biết

**MSSV:** 25110035

**Họ và tên:** Lê Thanh Liêm

**Hiểu biết về External Merge Sort:**

External Merge Sort được sử dụng để sắp xếp các tập dữ liệu quá lớn để
lưu trữ hoàn toàn trong RAM. Thuật toán chia dữ liệu thành các phần nhỏ
hơn, sắp xếp từng phần trong bộ nhớ và lưu chúng thành các run đã sắp
xếp trong các tệp bên ngoài. Sau đó, các run được trộn cho đến khi thu
được một kết quả đã sắp xếp hoàn chỉnh.

**Giải thích mô phỏng bằng tay:**

Dữ liệu đầu vào: `42, 17, 8, 33, 25, 10`

Với dung lượng bộ đệm là hai phần tử, dữ liệu được chia thành ba run:

- Run 1: `17, 42`
- Run 2: `8, 33`
- Run 3: `10, 25`

Trong lượt trộn thứ nhất, Run 1 và Run 2 được kết hợp thành
`8, 17, 33, 42`, trong khi Run 3 chưa thay đổi.

Trong lượt trộn thứ hai, hai run còn lại được trộn để tạo kết quả:

`8, 10, 17, 25, 33, 42`

**Vì sao các cấu trúc dữ liệu được lựa chọn phù hợp:**

- **Bộ đệm bộ nhớ:** Giới hạn lượng dữ liệu được lưu trong RAM.
- **Các tệp run đã sắp xếp:** Lưu trữ dữ liệu trung gian.
- **Min-Heap:** Hỗ trợ chọn phần tử nhỏ nhất trong quá trình trộn.
- **Băng từ/luồng:** Mô phỏng cách truy cập dữ liệu tuần tự.

**Các kiến thức môn học có liên quan:**

- Thuật toán sắp xếp.
- Mảng và quản lý bộ nhớ.
- Cấu trúc dữ liệu Heap.
- Phân tích thuật toán.
- Sắp xếp ngoài.

### 9.2. Thành viên 2 – Giải thích và trình bày hiểu biết

**MSSV:** 25110009

**Họ và tên:** Trịnh Chí Bảo

**Hiểu biết về External Merge Sort:**

External Merge Sort là thuật toán dùng để sắp xếp dữ liệu có kích thước
vượt quá dung lượng RAM. Thay vì tải toàn bộ dữ liệu vào bộ nhớ, thuật
toán chia dữ liệu thành các phần nhỏ, sắp xếp từng phần trong RAM rồi
lưu thành các run. Sau đó, các run được trộn để tạo ra kết quả cuối
cùng.

**Giải thích mô phỏng bằng tay:**

Dữ liệu đầu vào: `54, 19, 7, 38, 29, 12`

Với dung lượng bộ đệm là hai phần tử, dữ liệu được chia thành ba run:

- Run 1: `[54, 19]` → `[19, 54]`
- Run 2: `[7, 38]` → `[7, 38]`
- Run 3: `[29, 12]` → `[12, 29]`

Trong lượt trộn thứ nhất, Run 1 và Run 2 được trộn thành
`[7, 19, 38, 54]`, còn Run 3 giữ nguyên.

Trong lượt trộn thứ hai, hai run còn lại được trộn để thu được:

**Kết quả cuối cùng:** `[7, 12, 19, 29, 38, 54]`.

**Các cấu trúc dữ liệu và phương pháp trộn chính:**

- **Bộ đệm bộ nhớ:** Tạm thời lưu các khối dữ liệu trong RAM khi đọc,
    sắp xếp và trộn.
- **Min-Heap:** Duy trì phần tử hiện tại nhỏ nhất của mỗi run để hỗ
    trợ chọn phần tử tiếp theo trong quá trình trộn.
- **Classical K-way Merge:** Trộn nhiều run đã sắp xếp trong mỗi lượt.
    Trong mô hình băng từ, phương pháp này thường sử dụng các băng từ
    đầu vào và đầu ra riêng biệt.
- **Polyphase Merge:** Phân phối các run trên nhiều băng từ theo cách
    không đồng đều và thực hiện trộn theo lịch trình xác định nhằm hạn
    chế các thao tác sao chép không cần thiết.

**Các kiến thức DSA có liên quan:**

1. Thuật toán sắp xếp: Sắp xếp các run ban đầu trong bộ nhớ.
2. Min-Heap (Priority Queue): Chọn phần tử nhỏ nhất trong quá trình
    trộn.
3. Mảng và bộ đệm: Tạm thời lưu dữ liệu trong bộ nhớ.
4. Chia để trị (Divide and Conquer): Chia tập dữ liệu lớn thành các run
    nhỏ hơn rồi kết hợp kết quả đã sắp xếp.
5. Phân tích thuật toán: So sánh thời gian CPU, mức sử dụng bộ nhớ và
    chi phí I/O.
6. Xử lý tệp: Đọc và ghi các tập dữ liệu lớn theo thứ tự tuần tự.

### 9.3. Cam kết học tập chung

Cả hai thành viên cần hiểu tổng thể dự án và có khả năng giải thích:

- Mục đích và quy trình hoạt động của External Merge Sort.
- Quá trình tạo run và trộn dữ liệu.
- Sự khác nhau giữa Classical K-way Merge và Polyphase Merge.
- Vai trò của bộ đệm bộ nhớ, Heap và băng từ/luồng.
- Chi phí I/O và mối quan hệ giữa kết quả lý thuyết với kết quả thực
    nghiệm.

## 10. Sử dụng AI và tự đánh giá

### 10.1. Việc sử dụng AI

Nhóm có sử dụng công cụ AI để hỗ trợ quá trình tìm hiểu và lập kế hoạch dự án.

| Công việc | AI hỗ trợ | Phần nhóm rà soát và thực hiện |
|---|---|---|
| Tìm hiểu yêu cầu | Hỗ trợ giải thích mục tiêu và yêu cầu của External (Tape) Merge Sort. | Đọc yêu cầu bài tập và xác định nội dung cần nghiên cứu. |
| Tìm hiểu External Merge Sort | Hỗ trợ giải thích quá trình tạo run, trộn dữ liệu và vai trò bộ đệm. | Rà soát thông tin và sử dụng để củng cố hiểu biết. |
| Soạn thảo báo cáo | Hỗ trợ cải thiện cách diễn đạt và tổ chức nội dung. | Đọc, chỉnh sửa để báo cáo phản ánh đúng hiểu biết và kế hoạch của nhóm. |

### 10.2. Đánh giá việc sử dụng AI

Nhóm sử dụng AI để hỗ trợ tìm hiểu kiến thức và soạn thảo báo cáo. Các
nội dung do AI gợi ý cần được thành viên rà soát và chỉnh sửa để bảo đảm
phù hợp yêu cầu dự án cũng như hiểu biết thực tế của nhóm.

### 10.3. Nhìn lại quá trình học tập

Trong quá trình tìm hiểu, nhóm đã hiểu rõ hơn lý do cần sử dụng sắp xếp
ngoài đối với dữ liệu vượt quá dung lượng bộ nhớ chính.

Nhóm cũng tìm hiểu về các thành phần quan trọng trong quá trình tạo run
và trộn dữ liệu, đồng thời nhận thấy vai trò của bộ đệm bộ nhớ, các tệp
trung gian và việc phân tích I/O.

Khi đánh giá hiệu quả thuật toán, ngoài việc kiểm tra kết quả sắp xếp
cuối cùng, cần xem xét số lượt trộn, lượng dữ liệu được đọc/ghi, mức sử
dụng bộ nhớ và thời gian xử lý.

Trong giai đoạn tiếp theo, nhóm sẽ tập trung hoàn thiện dự án và tiến
hành kiểm thử. Các thành viên sẽ tự phân tích và xác minh kết quả. AI có
thể tiếp tục được sử dụng như công cụ hỗ trợ, nhưng nhóm chịu trách
nhiệm về việc phân tích, kiểm chứng và trình bày lời giải cuối cùng.

## 11. Thời gian làm việc trong tuần 1

**Số giờ dưới đây là ước tính theo thông tin nhóm cung cấp. Hai thành viên cần xác nhận lại để bảo đảm phản ánh đúng thời gian thực tế trước khi nộp.**

| Thành viên | Số giờ làm việc | Nội dung công việc |
|---|---:|---|
| Trịnh Chí Bảo (25110009) | 10 giờ | Nghiên cứu yêu cầu, tìm hiểu External Merge Sort và Polyphase Merge, phân tích phần việc được giao. |
| Lê Thanh Liêm (25110035) | 10 giờ | Nghiên cứu yêu cầu, tìm hiểu thuật toán và cấu trúc dữ liệu, thực hiện hand trace và chuẩn bị báo cáo. |
| **Tổng cộng** | **20 giờ** | |

## 12. Kế hoạch thực hiện tuần 2

Trong tuần 2, nhóm sẽ tiếp tục nghiên cứu thuật toán, hoàn thiện thiết kế và bắt đầu lập trình các chức năng cần phát triển dựa trên mã nguồn hiện có. Công việc được phân chia theo nhiệm vụ đã nêu ở mục 7.2.

| Thành viên | Công việc dự kiến | Kết quả cần đạt |
|---|---|---|
| Trịnh Chí Bảo (25110009) | Rà soát và bắt đầu cải thiện Classical K-way Merge; phân tích số lượt trộn dự kiến theo kích thước dữ liệu, dung lượng bộ đệm và giá trị K. | Có phần triển khai hoặc cải tiến ban đầu cho Classical K-way Merge và cơ sở phân tích số lượt trộn. |
| Lê Thanh Liêm (25110035) | Nghiên cứu chi tiết và bắt đầu triển khai Polyphase Merge, bao gồm mô phỏng phân phối run và luân chuyển tape/stream; rà soát cách thống kê số byte đọc/ghi (I/O). | Có thiết kế và phần triển khai ban đầu cho Polyphase Merge, đồng thời xác định cách theo dõi I/O. |
| Cả hai thành viên | Rà soát mã nguồn hiện có, thống nhất giao diện giữa các phần, tích hợp thay đổi, viết và chạy test case cơ bản. | Các phần việc bước đầu được tích hợp và có kết quả kiểm thử ban đầu. |

**Kết quả dự kiến cuối tuần 2:**
- Hoàn thiện thiết kế triển khai cho Classical K-way Merge và Polyphase Merge.
- Bắt đầu lập trình hoặc cải thiện các chức năng được phân công.
- Làm rõ cách phân phối run, luân chuyển tape/stream và thống kê I/O.
- Tích hợp các thay đổi vào mã nguồn hiện có.
- Kiểm thử những chức năng đã phát triển và ghi nhận các vấn đề cần xử lý trong tuần tiếp theo.

---

## Tài liệu và bằng chứng

- **GitHub Repository:** https://github.com/LeThanhLiem298/LeThanhLiem298-External-Tape-Merge-Sort-Simulator
- **Ảnh Hand Trace:** `evidence/week-1/hand-trace.jpg`
