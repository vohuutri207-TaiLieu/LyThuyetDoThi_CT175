# BẢN TÓM TẮT ÔN THI MÔN LÝ THUYẾT ĐỒ THỊ
**Giảng viên biên soạn:** Giảng viên Bộ môn Khoa học Máy tính - Khoa CNTT&TT - Trường Đại học Cần Thơ  
**Đối tượng:** Sinh viên ôn thi môn Lý thuyết đồ thị (Hình thức thi: Tự luận)  

---

## CHƯƠNG 01: CƠ BẢN VỀ ĐỒ THỊ (BASIC GRAPH THEORY)

### 1. Khái niệm và Định nghĩa
* **Đồ thị (Graph):** Đồ thị $G$ là một bộ đôi $G = \langle V, E \rangle$, trong đó:
  * $V$ là tập các đỉnh (Vertex set).
  * $E$ là tập các cung/cạnh (Edge set), mỗi cung nối hai đỉnh trong $V$.
  * Với cung $e = (x, y)$, $x$ và $y$ được gọi là **đầu mút** (endpoints) của $e$. $x$ và $y$ gọi là **kề nhau** (adjacent / neighbours) hoặc lân cận của nhau. Cung $e$ được gọi là **liên thuộc** (incident) với $x$ và $y$.
* **Các thuật ngữ cơ bản:**
  * **Khuyên (Loop):** Cung có hai đầu mút trùng nhau.
  * **Đa cung / Cạnh bội (Multi-edges):** Các cung có cùng chung hai đầu mút.
  * **Đỉnh cô lập (Isolated vertex):** Đỉnh có bậc bằng 0.
  * **Đỉnh treo (Pendant vertex):** Đỉnh có bậc bằng 1.
  * **Đồ thị rỗng:** Đồ thị có tập đỉnh và tập cạnh đều bằng rỗng.

---

### 2. Phân loại và Đặc điểm các Loại Đồ thị

| Loại đồ thị | Chiều của cung | Đa cung | Khuyên | Đặc điểm nhận dạng |
| :--- | :--- | :--- | :--- | :--- |
| **Đơn đồ thị vô hướng** | Không hướng | Không | Không | $(x, y) \equiv (y, x)$, giữa 2 đỉnh chỉ có tối đa 1 cung |
| **Đa đồ thị vô hướng** | Không hướng | Có | Không | Tồn tại nhiều cung nối giữa cùng một cặp đỉnh |
| **Giả đồ thị vô hướng** | Không hướng | Có | Có | Có thể chứa cả đa cung và khuyên |
| **Đơn đồ thị có hướng** | Có hướng | Không | Có thể có | $(x, y) \neq (y, x)$, chỉ có tối đa 1 cung dạng $(x,y)$ |
| **Đa đồ thị có hướng (không khuyên)** | Có hướng | Có | Không | Có nhiều cung cùng hướng $(x,y)$ giữa 2 đỉnh |
| **Đa đồ thị có hướng (có khuyên / Quiver)** | Có hướng | Có | Có | Có cả đa cung có hướng và khuyên |

#### Các đồ thị đặc biệt:
* **Đồ thị đầy đủ ($K_n$):** Đơn đồ thị vô hướng gồm $n$ đỉnh, trong đó mỗi cặp đỉnh đều có đúng 1 cung nối với nhau. Tổng số cạnh là $E = \frac{n(n-1)}{2}$.
* **Đồ thị phân đôi (Bipartite graph - $K_{n,m}$):** Tập đỉnh $V$ được phân chia thành hai tập không giao nhau $U$ và $V$. Mỗi cung chỉ nối một đỉnh thuộc $U$ với một đỉnh thuộc $V$.
* **Đồ thị phân đôi đầy đủ (Biclique):** Đồ thị phân đôi mà mỗi đỉnh thuộc tập này đều nối với tất cả các đỉnh thuộc tập kia.
* **Đồ thị đều bậc $k$ ($k$-regular graph):** Đồ thị mà tất cả các đỉnh đều có bậc bằng $k$.
* **Đồ thị vô hướng nền (Underlying undirected graph):** Đồ thị vô hướng thu được sau khi loại bỏ hướng của các cạnh trong đồ thị có hướng (giữ nguyên số cạnh).
* **Đồ thị con (Subgraph):** Đồ thị $G_S = \langle V_S, E_S \rangle$ với $V_S \subseteq V, E_S \subseteq E$, thu được bằng cách loại bỏ các đỉnh/cung không thuộc $V_S, E_S$.

---

### 3. Công thức và Định lý Quan trọng
* **Bậc của đỉnh trong đồ thị vô hướng:** Ký hiệu $\text{deg}(x)$ là số cung liên thuộc với đỉnh $x$.
* **Bậc vào và Bậc ra trong đồ thị có hướng:**
  * **Bậc vào ($\text{deg}^-(v)$):** Số cung đi đến đỉnh $v$.
  * **Bậc ra ($\text{deg}^+(v)$):** Số cung đi ra từ đỉnh $v$.
  * **Tổng bậc:** $\text{deg}(v) = \text{deg}^-(v) + \text{deg}^+(v)$.
* **Định lý 1 (Định lý Bắt tay - Handshaking Lemma):** Trong một đồ thị vô hướng $G = \langle V, E \rangle$:
  $$\sum_{v \in V} \text{deg}(v) = 2|E|$$
* **Định lý 2:** Trong đồ thị vô hướng, số lượng đỉnh có bậc lẻ luôn là một số chẵn.
* **Định lý 3 (Bậc đồ thị có hướng):** Cho $G = \langle V, E \rangle$ là đồ thị có hướng:
  $$\sum_{v \in V} \text{deg}^-(v) = \sum_{v \in V} \text{deg}^+(v) = |E|$$

---

### 4. Biểu diễn Đồ thị và Cấu trúc Dữ liệu
* **Danh sách cung (Edge list):** Lưu danh sách các cặp đỉnh mút.
* **Ma trận kề (Adjacency Matrix):** Ma trận vuông $A[n \times n]$, $A[i][j] = 1$ nếu có cung từ $i$ đến $j$, ngược lại bằng $0$. Đối với đồ thị vô hướng, ma trận kề là ma trận đối xứng.
* **Ma trận liên thuộc (Incidence Matrix):** Ma trận $B[n \times m]$ biểu diễn mối quan hệ giữa đỉnh và cung.
* **Danh sách kề (Adjacency List):** Lưu danh sách các đỉnh kề với từng đỉnh.

---

### 5. Kiến thức Trọng tâm Cần Học thuộc (Ôn Thi Tự Luận)
1. Thuộc lòng định nghĩa các loại đồ thị (Đơn đồ thị, Đa đồ thị, Giả đồ thị).
2. Công thức Định lý Bắt tay $\sum \text{deg}(v) = 2|E|$ và định lý tổng bậc vào/bậc ra bằng $|E|$.
3. Tính chất đồ thị đầy đủ $K_n$, đồ thị phân đôi $K_{n,m}$, đồ thị đều.
4. Cách biểu diễn đồ thị qua ma trận kề và danh sách kề.

---

## CHƯƠNG 02: TÍNH LIÊN THÔNG CỦA ĐỒ THỊ (GRAPH CONNECTIVITY)

### 1. Khái niệm và Định nghĩa
* **Đường đi (Walk / Path):**
  * **Walk (Đường đi nói chung):** Dãy liên tiếp các đỉnh và cạnh.
  * **Path (Đường đi đơn đỉnh):** Đường đi không có đỉnh nào lặp lại.
  * **Bổ đề:** Mỗi walk đi từ $u$ đến $v$ luôn chứa một đường đi đơn đỉnh (path) đi từ $u$ đến $v$.
  * **Đường đi đơn cung:** Đường đi có các cung không lặp lại.
* **Chu trình (Cycle):** Đường đi đóng có đỉnh bắt đầu trùng với đỉnh kết thúc và các đỉnh trung gian không lặp lại.
* **Tính liên thông của đồ thị vô hướng:**
  * $G$ được gọi là **liên thông** nếu với mọi cặp đỉnh $u, v \in V$ luôn tồn tại đường đi từ $u$ đến $v$.
  * **Quan hệ liên thông:** Là một **quan hệ tương đương**.
  * **Bộ phận liên thông (Connected Component):** Tập các đồ thị con liên thông lớn nhất của $G$ (các lớp tương đương). Đỉnh cô lập là bộ phận liên thông tầm thường (trivial).
* **Khoảng cách và Đường kính:**
  * **Khoảng cách $d(u,v)$:** Chiều dài đường đi ngắn nhất từ $u$ đến $v$. $d(u,u) = 0$; $d(u,v) = \infty$ nếu không có đường đi.
  * **Bất đẳng thức tam giác:** $d(u, v) \le d(u, x) + d(x, v)$.
  * **Đường kính đồ thị (Diameter):** Khoảng cách lớn nhất giữa hai đỉnh bất kỳ trên đồ thị.

---

### 2. Tính Liên thông của Đồ thị Có hướng
* **Liên thông mạnh (Strongly Connected):** Luôn tồn tại đường đi có hướng từ $u \to v$ và từ $v \to u$ với mọi cặp đỉnh $u, v \in V$. Đồ thị liên thông mạnh chỉ có duy nhất 1 thành phần liên thông mạnh.
* **Liên thông yếu (Weakly Connected):** Đồ thị vô hướng nền của nó là liên thông. Một đồ thị liên thông yếu có thể chứa nhiều bộ phận liên thông mạnh.

---

### 3. Thuật toán và Nguyên lý Hoạt động

#### A. Duyệt đồ thị vô hướng (Kiểm tra tính liên thông)
1. **Duyệt theo chiều rộng (BFS - Breadth-First Search):** Sử dụng hàng đợi (**Queue**).
   * **Nguyên lý:** Đưa đỉnh đầu $s$ vào Queue. Lặp khi Queue chưa rỗng: lấy đỉnh $u$ ở đầu Queue, nếu chưa duyệt thì đánh dấu `mark[u] = 1`, duyệt và đưa tất cả đỉnh kề $v$ chưa duyệt của $u$ vào Queue.
2. **Duyệt theo chiều sâu (DFS - Depth-First Search):** Sử dụng ngăn xếp (**Stack**) hoặc đệ quy (**Recursion**).
   * **Nguyên lý:** Đưa đỉnh $s$ vào Stack (hoặc gọi đệ quy). Đánh dấu `mark[u] = 1`, xét lần lượt từng đỉnh kề $v$ chưa duyệt và đi sâu tiếp theo nhánh đó.

#### B. Thuật toán Trémeaux (1882) - Tìm các bộ phận liên thông vô hướng
* Áp dụng DFS đệ quy đánh số các đỉnh (`num[x] > 0`). Lặp qua các đỉnh $x = 1 \dots n$, nếu `num[x] < 0` (chưa đánh dấu), gọi `Traversal(G, x)` để tìm trọn vẹn 1 bộ phận liên thông chứa $x$.

#### C. Thuật toán Tarjan (1972) - Tìm các bộ phận liên thông mạnh
* **Ý tưởng:** Kết hợp DFS đệ quy với cấu trúc ngăn xếp **Stack**.
* **Biến hỗ trợ:**
  * `num[v]`: Thứ tự duyệt DFS của đỉnh $v$.
  * `min_num[v]`: Chỉ số nhỏ nhất của đỉnh trên Stack mà từ $v$ có thể đi tới được.
  * `on_stack[v]`: Mảng đánh dấu xem đỉnh $v$ còn nằm trên Stack hay không.
  * `count`: Số lượng bộ phận liên thông mạnh.
* **Nguyên lý:**
  1. Gán `num[x] = min_num[x] = k++`, đẩy $x$ vào Stack, gán `on_stack[x] = 1`.
  2. Với mỗi đỉnh kề $y$ của $x$:
     * Nếu $y$ chưa duyệt: Gọi `strong_connect(G, y)`, sau đó cập nhật `min_num[x] = min(min_num[x], min_num[y])`.
     * Nếu $y$ đã ở trên Stack: Cập nhật `min_num[x] = min(min_num[x], num[y])`.
  3. Sau khi duyệt hết các kề của $x$: Nếu `num[x] == min_num[x]`, đỉnh $x$ chính là **đỉnh khớp / đỉnh gốc** của một bộ phận liên thông mạnh. Lấy các đỉnh trên Stack ra cho đến đỉnh $x$, tăng `count++`.
  4. **Kết luận:** Nếu `count == 1`, đồ thị **liên thông mạnh**; nếu `count > 1`, đồ thị **không liên thông mạnh**.

---

### 4. Kiến thức Trọng tâm Cần Học thuộc
1. Phân biệt liên thông mạnh (có đường đi 2 chiều giữa mọi cặp đỉnh) và liên thông yếu (chỉ có đồ thị nền liên thông).
2. Thuật toán BFS dùng **Queue**, DFS dùng **Stack / Đệ quy**.
3. Ý nghĩa mảng `num` và `min_num` trong thuật toán Tarjan.
4. Điều kiện chốt bộ phận liên thông mạnh trong Tarjan: `num[x] == min_num[x]`.

---

## CHƯƠNG 03: ĐƯỜNG ĐI NGẮN NHẤT (SHORTEST PATH PROBLEMS)

### 1. Khái niệm và Bài toán
* **Mô hình:** Đồ thị có trọng số $G = \langle V, E, W \rangle$, mỗi cung $e = (u,v)$ được gán một trọng số $w(u,v) = L[u][v]$ (khoảng cách, chi phí, thời gian).
* **Đường đi ngắn nhất:** Đường đi giữa hai đỉnh có tổng trọng số các cung cấu thành nhỏ nhất.

---

### 2. So sánh các Thuật toán Đường đi Ngắn nhất

| Tiêu chí so sánh | Thuật toán Moore-Dijkstra | Thuật toán Bellman-Ford | Thuật toán Floyd-Warshall |
| :--- | :--- | :--- | :--- |
| **Loại đồ thị áp dụng** | Đồ thị vô hướng / có hướng | Đồ thị có hướng | Đồ thị có hướng / vô hướng |
| **Điều kiện trọng số** | **Trọng số KHÔNG ÂM** ($w(e) \ge 0$) | Cho phép **trọng số ÂM** | Cho phép trọng số âm (không có chu trình âm) |
| **Mục tiêu bài toán** | Từ 1 đỉnh nguồn $s$ đến mọi đỉnh | Từ 1 đỉnh nguồn $s$ đến mọi đỉnh | **Tất cả các cặp đỉnh** ($u, v$) |
| **Phát hiện chu trình âm** | Không | **CÓ** (kiểm tra ở bước lặp thứ $n$) | Có (kiểm tra đường đi từ $u \to u < 0$) |
| **Độ phức tạp thuật toán** | $O(|V|^2)$ hoặc $O(|E| \log |V|)$ | $O(|V| \cdot |E|)$ | $O(|V|^3)$ |

---

### 3. Nguyên lý và Giải thuật Chi tiết

#### A. Thuật toán Moore-Dijkstra
* **Các mảng hỗ trợ:** `pi[u]` (chiều dài đường đi ngắn nhất tạm thời), `p[u]` (đỉnh cha), `mark[u]` (đã chốt đường đi chưa).
* **Khởi tạo:** `pi[s] = 0`, `p[s] = -1`; với $\forall u \neq s$: `pi[u] = \infty`, `mark[u] = 0`.
* **Vòng lặp:**
  1. Chọn đỉnh $u$ chưa chắc chắn (`mark[u] == 0`) có `pi[u]` nhỏ nhất.
  2. Đánh dấu `mark[u] = 1`.
  3. Cập nhật các đỉnh kề $v$ của $u$ chưa chắc chắn:
     $$\text{Nếu } \pi[u] + w(u,v) < \pi[v] \implies \pi[v] = \pi[u] + w(u,v); \quad p[v] = u$$

#### B. Thuật toán Bellman-Ford
* **Khởi tạo:** `pi[s] = 0`, `p[s] = -1`; với $\forall u \neq s$: `pi[u] = \infty`.
* **Lặp $|V| - 1$ lần:** Duyệt qua toàn bộ $m$ cung $(u, v)$ có trọng số $w$:
  $$\text{Nếu } \pi[u] + w < \pi[v] \implies \pi[v] = \pi[u] + w; \quad p[v] = u$$
* **Kiểm tra chu trình âm (Bước thứ $|V|$):** Duyệt lại tất cả $m$ cung. Nếu vẫn tồn tại cung $(u,v)$ thỏa mãn $\pi[u] + w < \pi[v] \implies$ **Kết luận đồ thị chứa chu trình âm**.

#### C. Thuật toán Floyd-Warshall
* **Khởi tạo:** Ma trận $\pi[u][v] = w(u,v)$ nếu có cung, $\pi[u][u] = 0$, còn lại $\infty$.
* **Công thức Quy hoạch động (3 vòng lặp $k, u, v$ từ $1 \dots n$):**
  $$\pi[u][v] = \min(\pi[u][v], \pi[u][k] + \pi[k][v])$$

---

### 4. Kiến thức Trọng tâm Cần Học thuộc
1. Dijkstra **không áp dụng được** cho đồ thị có cạnh trọng số âm.
2. Công thức cập nhật khoảng cách (nới lỏng cạnh): $\pi[v] = \min(\pi[v], \pi[u] + w(u,v))$.
3. Dấu hiệu nhận biết chu trình âm trong Bellman-Ford: Sau $n-1$ bước lặp, giá trị $\pi$ vẫn có thể tối ưu thêm ở bước thứ $n$.

---

## CHƯƠNG 04: XẾP HẠNG ĐỒ THỊ VÀ TỔ CHỨC THI CÔNG (DAG & TOPOLOGICAL SORT)

### 1. Khái niệm và Điều kiện Áp dụng
* **Đồ thị có hướng không chu trình (DAG - Directed Acyclic Graph):** Đồ thị có hướng và không chứa bất kỳ chu trình nào.
* **3 Điều kiện để đồ thị xếp hạng được:**
  1. Đồ thị phải **có hướng**.
  2. Đồ thị **không tồn tại chu trình**.
  3. Đồ thị tồn tại ít nhất 1 **thứ tự topo**.
* **Đỉnh Gốc / Nguồn (Root / Source):** Đỉnh có **bậc vào bằng 0** ($\text{deg}^-(u) = 0$). Đồ thị DAG luôn có ít nhất 1 gốc.
* **Thứ tự Topo (Topological Order):** Thứ tự sắp xếp các đỉnh sao cho với mọi cung có hướng $(u, v)$, đỉnh gốc $u$ phải **đứng trước** đỉnh ngọn $v$. Đồ thị có các đỉnh cùng hạng sẽ có nhiều thứ tự topo.
* **Hạng (Rank) của đỉnh:**
  * Nếu $u$ là gốc: $\text{rank}[u] = 0$.
  * Ngược lại: $\text{rank}[u]$ là số cung trên **đường đi dài nhất** đi từ một đỉnh gốc đến $u$.

---

### 2. Phương pháp và Giải thuật Xếp hạng Đồ thị

#### A. Giải thuật 1 (GT1 - Dựa vào đường đi dài nhất)
* Xếp $\text{rank}[u] = 0$ cho các gốc.
* Tính $\text{rank}[u] = \text{độ dài đường đi dài nhất từ gốc đến } u$. (Thủ công, dễ sai sót với đồ thị lớn).

#### B. Giải thuật 2 (GT2 - Xóa dần gốc bằng cách giảm bậc vào) - Tối ưu
* **Nguyên lý:**
  1. Xếp hạng 0 cho các đỉnh gốc hiện tại ($\text{deg}^-(u) = 0$).
  2. Xóa các đỉnh gốc khỏi đồ thị $\iff$ **Giảm bậc vào $d[v]--$ của các đỉnh kề $v$**.
  3. Đỉnh nào có bậc vào giảm về 0 sẽ trở thành **gốc mới** ở bước lặp tiếp theo.
  4. Lặp lại quá trình cho đến khi tất cả các đỉnh đều được xếp hạng.
* **Thuật toán chi tiết (Dùng mảng $d[u]$ và danh sách $S_k$):**
  * **Bước 1 (Khởi tạo):** Tính bậc vào $d[u]$ của mọi đỉnh. Đưa các đỉnh có $d[u] = 0$ vào danh sách $S_0$. Khởi tạo bước $k = 0$.
  * **Bước 2 (Vòng lặp `while S_k không rỗng`):**
    * Với mỗi đỉnh $u \in S_k$: Gán $\text{rank}[u] = k$.
    * Với mỗi đỉnh kề $v$ của $u$: Giảm $d[v] = d[v] - 1$.
    * Nếu $d[v] == 0$: Đưa $v$ vào danh sách gốc mới $S_{k+1}$.
    * Tăng $k = k + 1$.

---

### 3. Kiến thức Trọng tâm Cần Học thuộc
1. Định nghĩa DAG và 3 điều kiện để xếp hạng đồ thị.
2. Khái niệm đỉnh gốc ($\text{deg}^-=0$) và quy tắc xếp $\text{rank}[\text{gốc}] = 0$.
3. Nguyên lý GT2: Việc "xóa đỉnh gốc" tương đương với hành động "giảm 1 bậc vào $d[v]--$ của các đỉnh kề".

---

## CHƯƠNG 05: CÂY VÔ HƯỚNG VÀ CÂY KHUNG (UNDIRECTED TREES & MST)

### 1. Khái niệm và Định nghĩa
* **Cây vô hướng (Tree):** Đồ thị vô hướng, **liên thông** và **không có chu trình**.
* **Rừng (Forest):** Đồ thị vô hướng không có chu trình (mỗi thành phần liên thông của rừng là một cây).

---

### 2. 7 Định lý Tính chất Đặc trưng của Cây Vô hướng
Một đồ thị vô hướng $G = \langle V, E \rangle$ có $n$ đỉnh là một cây khi và chỉ khi thỏa mãn một trong các điều kiện tương đương sau:
1. $G$ không có đa cung, không có khuyên, liên thông và không chứa chu trình.
2. $G$ không chứa chu trình và có đúng $n - 1$ cung.
3. $G$ liên thông và có đúng $n - 1$ cung.
4. $G$ là đồ thị **liên thông tối thiểu** (bỏ đi bất kỳ 1 cung nào thì $G$ trở thành không liên thông).
5. $G$ là đồ thị **không chu trình tối đa** (thêm vào 1 cung nối 2 đỉnh bất kỳ thì tạo ra đúng 1 chu trình).
6. Giữa hai đỉnh bất kỳ của $G$ luôn tồn tại **duy nhất một đường đi đơn**.
7. $G$ liên thông và mỗi cây có $n \ge 2$ đỉnh luôn chứa **ít nhất 2 đỉnh treo** ($\text{deg}(v) = 1$).

---

### 3. Cây Khung và Bài toán Cây Khung Tối thiểu (MST)
* **Cây khung / Cây bao trùm (Spanning Tree):** Đồ thị con $T = \langle V, E_T \rangle$ của $G = \langle V, E \rangle$ chứa tất cả các đỉnh của $G$ ($V_T = V$), $E_T \subseteq E$ và $T$ là một cây.
* **Cây khung tối thiểu (Minimum Spanning Tree - MST):** Cây khung có tổng trọng số các cạnh $W(T) = \sum_{e \in E_T} w(e)$ đạt giá trị nhỏ nhất.

---

### 4. Các Thuật toán Tìm Cây Khung Tối thiểu

#### A. Thuật toán Kruskal
* **Nguyên lý:** Sắp xếp tất cả các cung của $G$ theo thứ tự trọng số tăng dần $w(e_1) \le w(e_2) \le \dots \le w(e_m)$.
* **Cài đặt:**
  1. Khởi tạo $T = \emptyset$.
  2. Lần lượt xét các cung $e = (u, v)$ theo thứ tự trọng số đã sắp xếp:
     * Nếu thêm $e$ vào $T$ **không tạo thành chu trình** (dùng tập hợp không giao nhau - Disjoint Set / Union-Find để kiểm tra) $\implies$ Thêm $e$ vào $T$.
     * Ngược lại $\implies$ Bỏ qua $e$.
  3. **Điều kiện dừng:** Khi $T$ có đúng $n - 1$ cung hoặc đã xét hết các cung của $G$.

#### B. Thuật toán Prim
* **Nguyên lý:** Bắt đầu từ 1 đỉnh $s$ bất kỳ, phát triển tập đỉnh $V_T = \{s\}$ và $E_T = \emptyset$.
* Ở mỗi bước, chọn cung $e = (u, v)$ có trọng số nhỏ nhất thỏa mãn $u \in V_T$ và $v \notin V_T$. Kết nạp $v$ vào $V_T$ và $e$ vào $E_T$. Lặp lại cho đến khi $V_T = V$ ($n-1$ cung).

---

### 5. Kiến thức Trọng tâm Cần Học thuộc
1. 3 điều kiện cốt lõi của cây: **Vô hướng, Liên thông, Không chu trình**.
2. Công thức liên hệ số đỉnh và số cạnh: $E = n - 1$.
3. Nguyên lý Kruskal (chọn cạnh nhỏ nhất không tạo chu trình) và Prim (phát triển từ 1 đỉnh).

---

## CHƯƠNG 06: CÂY CÓ HƯỚNG (ROOTED TREES & ARBORESCENCE)

### 1. Khái niệm và Định nghĩa
* **Cây có hướng (Rooted Tree / Arborescence):** Đồ thị có hướng $G = \langle V, E \rangle$ thỏa mãn các điều kiện:
  1. Tồn tại duy nhất một đỉnh $r \in V$ gọi là **gốc (root)** có bậc vào $\text{deg}^-(r) = 0$.
  2. Với mọi đỉnh $v \in V \setminus \{r\}$, luôn tồn tại **duy nhất một đường đi có hướng** từ gốc $r$ đến $v$.
  3. Đồ thị không chứa chu trình có hướng. Đồng nghĩa với việc mọi đỉnh $v \neq r$ đều có bậc vào $\text{deg}^-(v) = 1$.

---

### 2. Đặc điểm và Tính chất
* Cây có hướng gồm $n$ đỉnh sẽ có đúng $n - 1$ cung có hướng.
* Đồ thị vô hướng nền của một cây có hướng là một cây vô hướng.
* Trong cây có hướng, nếu có cung $(u, v)$ thì $u$ được gọi là **cha** (parent) của $v$, và $v$ được gọi là **con** (child) của $u$.

---

### 3. Cây Khung Có hướng Tối thiểu và Thuật toán Chu-Liu / Edmonds
* **Cây khung có hướng (Spanning Arborescence):** Đồ thị con chứa tất cả các đỉnh của $G$, tạo thành một cây có hướng gốc $r$.
* **Bài toán:** Tìm cây khung có hướng gốc $r$ có tổng trọng số các cung là nhỏ nhất trong đồ thị có hướng trọng số.
* **Thuật toán Chu-Liu / Edmonds:**
  * Với mỗi đỉnh $v \neq r$, chọn cung có trọng số nhỏ nhất đi vào $v$.
  * Nếu tập cung thu được không chứa chu trình $\implies$ Đó là cây khung có hướng tối thiểu.
  * Nếu xuất hiện chu trình có hướng $\implies$ Co chu trình thành đỉnh giả, điều chỉnh lại trọng số các cung đi vào chu trình và lặp lại thuật toán.

---

### 4. Kiến thức Trọng tâm Cần Học thuộc
1. Định nghĩa cây có hướng gốc $r$: $\text{deg}^-(r) = 0$ và $\text{deg}^-(v) = 1$ với mọi $v \neq r$.
2. Sự khác biệt giữa cây vô hướng (mối quan hệ 2 chiều) và cây có hướng (đường đi 1 chiều duy nhất từ gốc $r$).

---

## CHƯƠNG 07: LUỒNG CỰC ĐẠI TRONG MẠNG (MAXIMUM NETWORK FLOW)

### 1. Khái niệm và Định nghĩa
* **Mạng luồng (Flow Network):** Là một đồ thị có hướng $G = \langle V, E \rangle$ thỏa mãn:
  * Tồn tại duy nhất một **đỉnh phát (Source)** $s \in V$ ($\text{deg}^-(s) = 0$).
  * Tồn tại duy nhất một **đỉnh thu (Sink)** $t \in V$ ($\text{deg}^+(t) = 0$).
  * Mỗi cung $(u,v) \in E$ được gán một **khả năng thông qua (Capacity)** $c(u,v) \ge 0$.

* **Luồng (Flow):** Là một hàm $f: E \to \mathbb{R}^+$ gán cho mỗi cung $(u,v)$ một giá trị luồng $f(u,v)$ thỏa mãn 2 điều kiện bắt buộc:
  1. **Điều kiện Khả năng thông qua:** 
     $$0 \le f(u,v) \le c(u,v) \quad \forall (u,v) \in E$$
  2. **Điều kiện Bảo toàn luồng:** Tổng luồng đi vào bằng tổng luồng đi ra tại mọi đỉnh trung gian $x \in V \setminus \{s, t\}$:
     $$\sum_{u \in V} f(u,x) = \sum_{v \in V} f(x,v)$$

* **Giá trị luồng (Flow Value $|f|$):** Tổng giá trị luồng đi ra từ đỉnh phát $s$ (bằng tổng luồng đi vào đỉnh thu $t$):
  $$|f| = \sum_{v \in V} f(s,v) = \sum_{u \in V} f(u,t)$$

---

### 2. Đường Tăng Luồng và Lát Cắt

* **Đường tăng luồng (Augmenting Path):** Đường đi từ $s$ đến $t$ trên đồ thị vô hướng nền, bao gồm:
  * **Cung thuận $(u,v)$:** Đi theo chiều cung và có $f(u,v) < c(u,v)$ (chưa đầy luồng).
  * **Cung ngược $(x,u)$:** Đi ngược chiều cung và có $f(x,u) > 0$ (có thể giảm luồng).
  * **Khả năng tăng luồng $\sigma$:** Là lượng luồng nhỏ nhất có thể thay đổi trên đường tăng luồng.

* **Lát cắt (Cut):** Một lát cắt $(S, T)$ trong mạng là một phân hoạch tập đỉnh $V$ thành hai tập $S$ và $T$ sao cho $s \in S$ và $t \in T$.
  * **Khả năng thông qua của lát cắt $c(S,T)$:** Tổng khả năng thông qua của các cung đi từ $S$ sang $T$:
    $$c(S, T) = \sum_{u \in S, v \in T} c(u,v)$$

---

### 3. Thuật toán Ford-Fulkerson và Định lý Luồng Cực đại - Lát cắt Tối thiểu

#### A. Thuật toán Ford-Fulkerson (Đánh nhãn tìm đường tăng luồng)
1. **Khởi tạo:** Gán $f(u,v) = 0$ cho mọi cung $(u,v) \in E$.
2. **Tìm đường tăng luồng (Dùng Stack / BFS / DFS):**
   * Đánh dấu đỉnh phát $s: (+, s, \infty)$.
   * Lần lượt gán nhãn cho các đỉnh kề chưa đánh dấu:
     * Qua cung thuận $(u,v)$ có $f(u,v) < c(u,v) \implies$ Đánh dấu $v: (+, u, \min\{\sigma[u], c(u,v) - f(u,v)\})$.
     * Qua cung ngược $(x,u)$ có $f(x,u) > 0 \implies$ Đánh dấu $x: (-, u, \min\{\sigma[u], f(x,u)\})$.
   * Nếu đỉnh thu $t$ được đánh dấu $\implies$ Tìm thấy đường tăng luồng với khả năng tăng $\sigma[t]$.
3. **Tăng luồng:**
   * Truy vết từ $t$ về $s$: Với cung thuận thì tăng $f(u,v) = f(u,v) + \sigma[t]$; với cung ngược thì giảm $f(x,u) = f(x,u) - \sigma[t]$.
   * Xóa tất cả các nhãn và quay lại Bước 2.
4. **Kết thúc:** Khi không còn tìm thấy đường tăng luồng từ $s$ đến $t$. Luồng hiện tại là **luồng cực đại**. Tập các đỉnh đã gán nhãn chính là tập $S$ của **lát cắt hẹp nhất $(S, T)$**.

#### B. Định lý Luồng Cực đại - Lát cắt Tối thiểu (Max-Flow Min-Cut Theorem)
* Trong bất kỳ mạng luồng nào, **giá trị của luồng cực đại bằng khả năng thông qua của lát cắt hẹp nhất (tối thiểu)**:
  $$\max |f| = \min c(S, T)$$

---

### 4. Kiến thức Trọng tâm Cần Học thuộc
1. 2 điều kiện tiên quyết của luồng: **Khả năng thông qua** và **Bảo toàn luồng**.
2. Định nghĩa cung thuận ($f < c$) và cung ngược ($f > 0$) trên đường tăng luồng.
3. Nội dung Định lý Max-Flow Min-Cut: Giá trị luồng cực đại = Khả năng thông qua lát cắt hẹp nhất.

---
*Tài liệu tóm tắt ôn thi được hệ thống hoá bám sát 100% tài liệu giảng dạy Lý thuyết đồ thị.*
