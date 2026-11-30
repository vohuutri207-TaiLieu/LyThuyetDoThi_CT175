// Câu 1
/*
Cho đồ thị G = <V, E> vô hướng, liên thông và có trọng số. Viết chương trình tìm cách xoá một số cung của G sao cho G vẫn còn liên thông và tổng trọng số của các cung bị xoá là lớn nhất.

Đầu vào

Dữ liệu đầu vào được nhập từ bàn phím với định dạng

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.
m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w.
Đầu ra

In ra màn hình tổng trọng số của các cung bị xoá.
Xem thêm ví dụ trong phần For example. Trong ví dụ 1, ta chỉ xoá cung (1,4) đồ thị còn lại vẫn liên thông, tổng trọng số các cung bị xoá là 9.

For example:

Input	Result
4 4		9
1 2 3
2 3 6
4 3 1
1 4 9
*/
// code

#include <stdio.h>
#include <stdlib.h>

#define MAX_M 100005
#define MAX_N 10005

typedef struct {
    int u, v;
    long long w;
} Edge;

Edge edges[MAX_M];
int parent[MAX_N];

// Hàm so sánh để sắp xếp các cung theo trọng số tăng dần
int cmp(const void *a, const void *b) {
    Edge *e1 = (Edge *)a;
    Edge *e2 = (Edge *)b;
    if (e1->w < e2->w) return -1;
    if (e1->w > e2->w) return 1;
    return 0;
}

// Tìm gốc của đỉnh u (Disjoint Set Union - DSU)
int find_set(int u) {
    if (parent[u] == u)
        return u;
    return parent[u] = find_set(parent[u]);
}

// Hợp nhất hai tập hợp chứa u và v
int union_sets(int u, int v) {
    int root_u = find_set(u);
    int root_v = find_set(v);
    if (root_u != root_v) {
        parent[root_u] = root_v;
        return 1; // Hợp nhất thành công (không tạo chu trình)
    }
    return 0; // Đã cùng thành phần liên thông
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    long long total_weight = 0;

    for (int i = 0; i < m; i++) {
        scanf("%d %d %lld", &edges[i].u, &edges[i].v, &edges[i].w);
        total_weight += edges[i].w;
    }

    // Khởi tạo DSU cho các đỉnh từ 1 đến n
    for (int i = 1; i <= n; i++) {
        parent[i] = i;
    }

    // Sắp xếp danh sách cung theo trọng số tăng dần
    qsort(edges, m, sizeof(Edge), cmp);

    long long mst_weight = 0;
    int edges_count = 0;

    // Thuật toán Kruskal tìm cây khung nhỏ nhất
    for (int i = 0; i < m; i++) {
        if (union_sets(edges[i].u, edges[i].v)) {
            mst_weight += edges[i].w;
            edges_count++;
            if (edges_count == n - 1) break;
        }
    }

    // Tổng trọng số lớn nhất của các cung bị xoá
    printf("%lld\n", total_weight - mst_weight);

    return 0;
}

// câu 2
/*
Cô giáo Trang chuẩn bị kẹo để phát cho các bé mà cô đang giữ. Dĩ nhiên môi bé đều có một tên gọi rất dễ thương ví dụ: Mạnh Phát, Diễm Quỳnh, Đăng Khoa, ... Tuy nhiên, để đơn giản vấn đề ta có thể giả sử các em được đánh số từ 1 đến n.

Cô giáo muốn rằng tất cả các em đều phải có kẹo. Cô lại biết thêm rằng có một số bé có ý muốn hơn bạn mình một chút vì thế các em ấy muốn kẹo của mình nhiều hơn của bạn.

Hãy viết chương trình giúp cô tính xem mỗi em cần được chia ít nhất bao nhiêu kẹo và tổng số kẹo ít nhất mà cô phải chuẩn bị là bao nhiêu.

Đầu vào (Input):

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số bé và số cặp bé mà trong đó có 1 bé muốn có kẹo hơn bạn mình.
m dòng tiếp theo mỗi dòng chứa 2 số nguyên a, b nói rằng bé a muốn có kẹo nhiều hơn bé b.
Đầu ra (Output)

In ra màn hình số kẹo ít nhất của từng em, mỗi em trên một dòng.
Dòng cuối cùng in tổng số kẹo ít nhất mà cô giáo Trang cần phải chuẩn bị.
Xem thêm các ví dụ để hiểu thêm về đầu vào và đầu ra.

For example:

Input	Result
3 2  	3
1 3		1
3 2		2
		6
*/
//code

#include <stdio.h>
#include <stdlib.h>

#define MAX_N 10005
#define MAX_M 100005

// Cấu trúc danh sách kề để lưu đồ thị
int head[MAX_N], to[MAX_M], next_edge[MAX_M], edge_cnt = 0;
int in_degree[MAX_N];
int candy[MAX_N];
int queue[MAX_N];

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    next_edge[edge_cnt] = head[u];
    head[u] = edge_cnt++;
    in_degree[v]++;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // Khởi tạo danh sách kề và số kẹo ban đầu
    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        in_degree[i] = 0;
        candy[i] = 1; // Mỗi bé ít nhất 1 viên kẹo
    }

    for (int i = 0; i < m; i++) {
        int a, b;
        scanf("%d %d", &a, &b);
        // Bé a muốn nhiều kẹo hơn bé b => tạo cung hướng b -> a
        add_edge(b, a);
    }

    // Thuật toán Kahn (Sắp xếp Tô-pô bằng BFS)
    int front = 0, rear = 0;
    for (int i = 1; i <= n; i++) {
        if (in_degree[i] == 0) {
            queue[rear++] = i;
        }
    }

    while (front < rear) {
        int u = queue[front++];

        for (int e = head[u]; e != -1; e = next_edge[e]) {
            int v = to[e];
            // Bé v phải có nhiều kẹo hơn bé u
            if (candy[v] < candy[u] + 1) {
                candy[v] = candy[u] + 1;
            }
            in_degree[v]--;
            if (in_degree[v] == 0) {
                queue[rear++] = v;
            }
        }
    }

    // In kết quả từng bé và tính tổng số kẹo
    long long total_candies = 0;
    for (int i = 1; i <= n; i++) {
        printf("%d\n", candy[i]);
        total_candies += candy[i];
    }
    printf("%lld\n", total_candies);

    return 0;
}

// câu 3

/*
Viết chương trình tìm luồng cực đại trên mạng bằng thuật toán Ford - Fulkerson (duyệt theo chiều rộng).

Đầu vào (Input)

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.
m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w.
Đầu ra (Output)

In ra màn hình theo định dạng sau:

Dòng đầu tiên in luồng cực đại theo dạng: Max flow: f với f là giá trị luồng cực đại
Dòng thứ hai in các đỉnh của S theo dạng: S: x1 x2 ..., mỗi đỉnh cách nhau 1 khoảng trắng. In các đỉnh theo thứ tự từ nhỏ đến lớn.
Dòng thứ ba in các đỉnh của T theo dạng: T: y1 y2 ..., mỗi đỉnh cách nhau 1 khoảng trắng. In các đỉnh theo thứ tự từ nhỏ đến lớn.
Xem thêm ví dụ trong phần For example.

For example:

Input	Result
3 3  	Max flow: 8
1 2 9	S: 1 2
2 3 4	T: 3
1 3 4
*/
//code
#include <stdio.h>
#include <string.h>

#define MAX_N 1005
#define INF 1000000000000000LL

int n, m;
long long cap[MAX_N][MAX_N]; // Khả năng thông qua của cung trên đồ thị thặng dư
int parent[MAX_N];
int visited[MAX_N];
int queue[MAX_N];

long long min_ll(long long a, long long b) {
    return (a < b) ? a : b;
}

// Tìm đường tăng luồng ngắn nhất (theo số cung) từ s đến t bằng BFS
long long bfs_find_path(int s, int t) {
    memset(visited, 0, sizeof(visited));
    int front = 0, rear = 0;

    queue[rear++] = s;
    visited[s] = 1;
    parent[s] = -1;

    while (front < rear) {
        int u = queue[front++];
        if (u == t) break;

        for (int v = 1; v <= n; v++) {
            if (!visited[v] && cap[u][v] > 0) {
                visited[v] = 1;
                parent[v] = u;
                queue[rear++] = v;
            }
        }
    }

    if (!visited[t]) return 0;

    // Tìm độ tăng luồng cực đại trên đường đi vừa tìm được
    long long flow = INF;
    int cur = t;
    while (cur != s) {
        int prev = parent[cur];
        flow = min_ll(flow, cap[prev][cur]);
        cur = prev;
    }

    // Cập nhật dung lượng còn lại trên cung thuận và cung nghịch
    cur = t;
    while (cur != s) {
        int prev = parent[cur];
        cap[prev][cur] -= flow;
        cap[cur][prev] += flow;
        cur = prev;
    }

    return flow;
}

// Duyệt BFS từ nguồn s trên đồ thị thặng dư cuối cùng để xác định tập S
void find_min_cut_S(int s) {
    memset(visited, 0, sizeof(visited));
    int front = 0, rear = 0;

    queue[rear++] = s;
    visited[s] = 1;

    while (front < rear) {
        int u = queue[front++];
        for (int v = 1; v <= n; v++) {
            if (!visited[v] && cap[u][v] > 0) {
                visited[v] = 1;
                queue[rear++] = v;
            }
        }
    }
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    memset(cap, 0, sizeof(cap));

    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        scanf("%d %d %lld", &u, &v, &w);
        // Cộng dồn trọng số trong trường hợp có nhiều cung cùng nối (u, v)
        cap[u][v] += w;
    }

    int s = 1, t = n;
    long long max_flow = 0;
    long long pushed;

    while ((pushed = bfs_find_path(s, t)) > 0) {
        max_flow += pushed;
    }

    find_min_cut_S(s);

    printf("Max flow: %lld\n", max_flow);

    printf("S:");
    for (int i = 1; i <= n; i++) {
        if (visited[i]) {
            printf(" %d", i);
        }
    }
    printf("\n");

    printf("T:");
    for (int i = 1; i <= n; i++) {
        if (!visited[i]) {
            printf(" %d", i);
        }
    }
    printf("\n");

    return 0;
}

// C
/*
Viết chương trình đọc vào một đồ thị có hướng không chu trình G, in các đỉnh của G ra màn hình theo thứ tự topo. Nếu có nhiều thứ tự topo, in một thứ tự bất kỳ.

Đầu vào (Input)

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.
m dòng tiếp theo mỗi dòng chứa 2 số nguyên u, v mô tả cung (u, v).
Đầu ra (Output)

In các đỉnh ra màn hình theo thứ tự topo. In các đỉnh trên một dòng, cách nhau 1 khoảng trắng.
Gợi ý

Ngoài giải thuật sắp xếp topo dựa trên phương pháp duyệt theo chiều rộng, ta cũng có thể sắp xếp topo dựa trên duyệt theo chiều sâu.

```lang:cpp;;
void dfs(G, u, L) {
    mark[u] = 1;
    for (v là kề của u)
        if (mark[v] == 0)
            dfs(G, v, L);
    push_back(L, u);
}

Khởi tạo mark[u] = 0 với mọi u = 1,n
for (u = 1; u <= n; u++)
    if (mark[u] == 0)
        dfs(G, u, L);
In ngược các phần tử của L
```
*/

// code
#include <stdio.h>
#include <stdlib.h>

#define MAX_N 10005
#define MAX_M 100005

int n, m;
int head[MAX_N], to[MAX_M], next_edge[MAX_M], edge_cnt = 0;
int mark[MAX_N];
int L[MAX_N], l_size = 0;

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    next_edge[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

void dfs(int u) {
    mark[u] = 1;
    for (int e = head[u]; e != -1; e = next_edge[e]) {
        int v = to[e];
        if (mark[v] == 0) {
            dfs(v);
        }
    }
    L[l_size++] = u;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        mark[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
    }

    for (int u = 1; u <= n; u++) {
        if (mark[u] == 0) {
            dfs(u);
        }
    }

    // In ngược các phần tử của L để được thứ tự Tô-pô
    for (int i = l_size - 1; i >= 0; i--) {
        printf("%d", L[i]);
        if (i > 0) printf(" ");
    }
    printf("\n");

    return 0;
}

// Câu 5
/*
Cho cấu trúc dữ liệu đồ thị Graph được cài đặt bằng phương pháp "Danh sách cung" như sau:

```typedef struct  {
	 int u, v;
} Edge;
typedef struct {
	int n, m;
	Edge edges[MAX_M];
} Graph;```
Các cung được lưu trong danh sách edges với chỉ số từ 0, 1, 2, ..., m-1

Hàm khởi tạo đồ thị:

```void init_graph(Graph *pG, int n){
    pG->n = n;
    pG->m = 0;
}```
Viết hàm add_edge(Graph *pG, int u, int v) để thêm cung (u, v) vào đồ thị pG theo mẫu (prototype):

```void add_edge(Graph *pG, int u, int v) {
}```
Chú ý

Các tham số của hàm add_edge() luôn hợp lệ (1≤u,v≤n)
, bạn không cần kiểm tra.
Không nộp toàn bộ chương trình, chỉ nộp phần định nghĩa hàm add_edge().

*/

//code
void add_edge(Graph *pG, int u, int v) {
	pG->edges[pG->m].u = u;
	pG->edges[pG->m].v = v;
	pG->m++;
}

// Câu 6
/*
Viết chương trình đọc một đồ thị vô hướng liên thông và tìm cây khung có trọng số nhỏ nhất bằng thuật toán Prim.

Đầu vào (Input)

Dữ liệu đầu vào được nhập từ bàn phím với định dạng

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.
m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w.
Đầu ra (Output)

In ra màn hình theo định dạng sau:

Dòng đầu tiên in trọng số của cây khung tìm được
n - 1 dòng kế tiếp in ra các cung của cây tìm tìm được theo định dạng: u v w. Cung (u1, v1) sẽ được in ra trước cung (u2, v2) nếu (u1 < u2) hoặc (u1 = u2 và v1 < v2).
Xem thêm ví dụ trong phần For example.



For example:

Input	Result
4 4
1 2 4
2 3 6
3 4 1
1 4 8

11
1 2 4
2 3 6
3 4 1
*/
//code
#include <stdio.h>
#include <stdlib.h>

#define MAX_N 1005
#define INF 1000000000000000LL

typedef struct {
    int u, v;
    long long w;
} Edge;

long long adj[MAX_N][MAX_N];
int in_mst[MAX_N];
long long min_dist[MAX_N];
int parent[MAX_N];
Edge mst_edges[MAX_N];

int cmp_edges(const void *a, const void *b) {
    Edge *e1 = (Edge *)a;
    Edge *e2 = (Edge *)b;
    if (e1->u != e2->u) {
        return (e1->u < e2->u) ? -1 : 1;
    }
    if (e1->v != e2->v) {
        return (e1->v < e2->v) ? -1 : 1;
    }
    if (e1->w != e2->w) {
        return (e1->w < e2->w) ? -1 : 1;
    }
    return 0;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    // Khởi tạo ma trận trọng số
    for (int i = 1; i <= n; i++) {
        in_mst[i] = 0;
        min_dist[i] = INF;
        parent[i] = -1;
        for (int j = 1; j <= n; j++) {
            adj[i][j] = (i == j) ? 0 : INF;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        long long w;
        scanf("%d %d %lld", &u, &v, &w);
        if (u != v && w < adj[u][v]) {
            adj[u][v] = w;
            adj[v][u] = w;
        }
    }

    // Bắt đầu từ đỉnh 1
    min_dist[1] = 0;
    long long total_weight = 0;
    int edge_count = 0;

    for (int step = 0; step < n; step++) {
        int u = -1;
        long long best = INF;

        // Tìm đỉnh chưa thuộc MST có khoảng cách tới MST nhỏ nhất
        for (int i = 1; i <= n; i++) {
            if (!in_mst[i] && min_dist[i] < best) {
                best = min_dist[i];
                u = i;
            }
        }

        if (u == -1) break;
        in_mst[u] = 1;

        if (parent[u] != -1) {
            int a = parent[u];
            int b = u;
            if (a > b) {
                int tmp = a;
                a = b;
                b = tmp;
            }
            mst_edges[edge_count].u = a;
            mst_edges[edge_count].v = b;
            mst_edges[edge_count].w = adj[parent[u]][u];
            edge_count++;
            total_weight += adj[parent[u]][u];
        }

        // Cập nhật chi phí nối tới các đỉnh lân cận chưa thuộc MST
        for (int v = 1; v <= n; v++) {
            if (!in_mst[v] && adj[u][v] < min_dist[v]) {
                min_dist[v] = adj[u][v];
                parent[v] = u;
            }
        }
    }

    qsort(mst_edges, edge_count, sizeof(Edge), cmp_edges);

    printf("%lld\n", total_weight);
    for (int i = 0; i < edge_count; i++) {
        printf("%d %d %lld\n", mst_edges[i].u, mst_edges[i].v, mst_edges[i].w);
    }

    return 0;
}
// Câu 7
/*
Viết chương trình đọc một đơn đồ thị vô hướng, có trọng số không âm từ bàn phím và in ra chiều dài đường đi ngắn nhất từ đỉnh 1 đến đỉnh n.

Đầu vào (Input)

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m (1≤n<100;0≤m<500)
m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w (0≤w≤100)
.
Đầu ra (Output)

In ra màn hình chiều dài của đường đi ngắn nhất từ 1 đến n. Nếu không có đường đi từ 1 đến n, in ra -1.
Xem thêm ví dụ bên dưới.
Gợi ý

Sau khi kết thúc thuật toán nếu pi[u] = oo thì có nghĩa là không có đường đi từ s đến n.


For example:

Input	Result
3 3  	7
2 1 3
3 2 4
1 3 10

3 1		-1
3 2 5

6 9		21
1 2 7
3 1 9
1 5 14
2 3 10
4 2 15
3 4 11
3 5 2
6 4 6
5 6 10
*/
//code

#include <stdio.h>

#define MAX_N 105
#define INF 1000000000

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int adj[MAX_N][MAX_N];
    int pi[MAX_N];
    int mark[MAX_N];

    for (int i = 1; i <= n; i++) {
        pi[i] = INF;
        mark[i] = 0;
        for (int j = 1; j <= n; j++) {
            adj[i][j] = (i == j) ? 0 : INF;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        if (u != v && w < adj[u][v]) {
            adj[u][v] = w;
            adj[v][u] = w; // Đồ thị vô hướng
        }
    }

    pi[1] = 0;

    for (int step = 1; step <= n; step++) {
        int u = -1;
        int min_pi = INF;

        // Chọn đỉnh chưa chốt có pi nhỏ nhất
        for (int i = 1; i <= n; i++) {
            if (!mark[i] && pi[i] < min_pi) {
                min_pi = pi[i];
                u = i;
            }
        }

        if (u == -1) break;
        mark[u] = 1;

        // Cập nhật khoảng cách qua đỉnh u
        for (int v = 1; v <= n; v++) {
            if (!mark[v] && adj[u][v] != INF && pi[u] != INF) {
                if (pi[u] + adj[u][v] < pi[v]) {
                    pi[v] = pi[u] + adj[u][v];
                }
            }
        }
    }

    if (pi[n] == INF) {
        printf("-1\n");
    } else {
        printf("%d\n", pi[n]);
    }

    return 0;
}
// Câu 8
/*
Ô kiều (Ngưu Lang - Chức Nữ)

"Ngưu Lang là vị thần chăn trâu của Ngọc Hoàng Thượng đế, vì say mê một tiên nữ phụ trách việc dệt vải tên là Chức Nữ nên bỏ bê việc chăn trâu, để trâu đi nghênh ngang vào điện Ngọc Hư. Chức Nữ cũng vì mê tiếng tiêu của Ngưu Lang nên trễ nải việc dệt vải. Ngọc Hoàng giận dữ, bắt cả hai phải ở cách xa nhau, người đầu sông Ngân, kẻ cuối sông.

Sau đó, Ngọc Hoàng thương tình nên ra ơn cho hai người mỗi năm được gặp nhau vào ngày bảy tháng bảy âm lịch. Khi tiễn biệt nhau, Ngưu Lang và Chức Nữ khóc sướt mướt. Nước mắt của họ rơi xuống trần hóa thành cơn mưa và được người dưới trần gian đặt tên là mưa ngâu." (Theo wikipedia.com)

Để gặp được nhau vào ngày 7/7, Ngưu Lang và Chức Nữ phải nhờ đến bầy quạ đen bắt cầu, gọi là Ô kiều, cho mình đi qua để gặp nhau.

Sông Ngân Hà có n ngôi sao, giả sử được đánh số từ 1 đến n. Ngưu Lang ở tại ngôi sao Ngưu (Altair), được đánh số 1, còn Chức Nữ ở tại ngôi sao Chức Nữ (Vega) được đánh số n. Để bắt được một cây cầu từ ngôi sao này sang ngôi sao kia cần một số lượng quạ nào đó. Một khi con quạ ở cây cầu nào thì phải ở đó cho đến khi Ngưu Lang và Chức Nữ gặp được nhau.

Quạ thì càng ngày càng hiếm, nên Ngưu Lang và Chức Nữ phải tính toán sao cho số lượng quạ ít nhất có thể.

Hãy giúp Ngưu Lang và Chức Nữ viết chương trình tính xem cần phải nhờ đến ít nhất bao nhiêu con quạ để bắt cầu cho họ gặp nhau.

Đầu vào (Input):

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số ngôi sao và số cặp sao có thể bắt cầu.
m dòng tiếp theo mỗi dòng chứa 3 số nguyên u v q nói rằng để bắt 1 cây cầu bắt qua hai ngôi sao u và v cần phải tốn q con quạ (0<q<100)
.
Đầu ra (Output):

In ra màn hình số lượng quạ cần thiết.
Xem thêm ví dụ bên dưới.
For example:

Input	Result
4 3		8
1 2 5
2 3 2
3 4 1

4 3		7
1 2 3
2 4 4
1 4 10

*/
//code
#include <stdio.h>

#define MAX_N 1005
#define INF 1000000000

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    int adj[MAX_N][MAX_N];
    int pi[MAX_N];
    int mark[MAX_N];

    for (int i = 1; i <= n; i++) {
        pi[i] = INF;
        mark[i] = 0;
        for (int j = 1; j <= n; j++) {
            adj[i][j] = (i == j) ? 0 : INF;
        }
    }

    for (int i = 0; i < m; i++) {
        int u, v, q;
        scanf("%d %d %d", &u, &v, &q);
        if (u != v && q < adj[u][v]) {
            adj[u][v] = q;
            adj[v][u] = q;
        }
    }

    pi[1] = 0;

    for (int step = 1; step <= n; step++) {
        int u = -1;
        int min_pi = INF;

        for (int i = 1; i <= n; i++) {
            if (!mark[i] && pi[i] < min_pi) {
                min_pi = pi[i];
                u = i;
            }
        }

        if (u == -1) break;
        mark[u] = 1;

        for (int v = 1; v <= n; v++) {
            if (!mark[v] && adj[u][v] != INF && pi[u] != INF) {
                if (pi[u] + adj[u][v] < pi[v]) {
                    pi[v] = pi[u] + adj[u][v];
                }
            }
        }
    }

    if (n == 1) {
        printf("0\n");
    } else if (pi[n] == INF) {
        printf("-1\n");
    } else {
        printf("%d\n", pi[n]);
    }

    return 0;
}

// Câu 9
/*	
Cho cấu trúc dữ liệu đồ thị Graph được cài đặt bằng phương pháp "Danh sách cung" dùng để biểu diễn các đồ thị có hướng.

```#define MAX_M 500
typedef struct {
    int u, v;
} Edge;
typedef struct {
    int n, m;
    Edge edges[MAX_M];
} Graph;```
Các cung được lưu trong danh sách edges với chỉ số từ 0, 1, 2, ..., m-1

Viết hàm adjacent() để kiểm tra đỉnh u có kề với đỉnh v không theo mẫu (prototype):

```int adjacent(Graph *pG, int u, int v) {
}```
Trả về 1, nếu u kề với v, ngược lại trả về 0.

Chú ý

Trong đồ thị vô hướng G, u kề với v khi G có cung (u, v).
Giả sử các tham số của hàm adjacent() luôn hợp lệ, không cần phải kiểm tra.
Không nộp toàn bộ chương trình, chỉ nộp phần định nghĩa hàm adjacent().
For example:

Test								Result
init_graph(&G, 3);
add_edge(&G, 1, 3);
add_edge(&G, 2, 3);
add_edge(&G, 2, 2);


n = 3, m = 3
1 KHONG ke voi 1.
1 KHONG ke voi 2.
1 ke voi 3.
2 KHONG ke voi 1.
2 ke voi 2.
2 ke voi 3.
3 KHONG ke voi 1.
3 KHONG ke voi 2.
3 KHONG ke voi 3.
*/
//code
int adjacent(Graph *pG, int u, int v) {
	for (int i = 0; i < pG->m; i++) {
		if (pG->edges[i].u == u && pG->edges[i].v == v) {
			return 1; // u kề với v
		}
	}
	return 0; // u không kề với v
}

// Câu 10
/*
Viết chương trình bằng ngôn ngữ C, cho phép người dùng nhập vào một đồ thị vô hướng và in ma trận kề của nó ra màn hình.

Biểu diễn đồ thị bằng phương pháp "Ma trận kề".

Đầu vào

Dữ liệu đầu vào được đọc từ dòng nhập chuẩn (stdin, bàn phím) theo định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m cách nhau một khoảng trắng, n: số đỉnh, m: số cung
m dòng tiếp theo, mỗi dòng chứa 2 số nguyên u v cách nhau 1 khoảng trắng mô tả cung (u, v).
Đầu ra


In ma trận kề của đồ thị đã nhập, các phần tử cách nhau 1 khoảng trắng.
Chú ý

Giả sử dữ liệu đầu vào luôn hợp lệ, không cần phải kiểm tra
Nộp toàn bộ chương trình
Xem thêm định dạng đầu vào và đầu ra trong phần For example
Ấn "Precheck" (nếu có) để kiểm tra chương trình trên các ví dụ (sai KHÔNG bị trừ điểm)
Ấn "Check" (nếu có) để kiểm tra chương trình trên toàn bộ dữ liệu kiểm tra (sai bị TRỪ ĐIỂM)
For example:

Input	Result
4 3
1 3
4 2
1 4
Ma tran ke:
0 0 1 1
0 0 0 1
1 0 0 0
1 1 0 0
*/
//code
#include <stdio.h>

#define MAX_N 105

int main(){
    int n,m;
    if (scanf("%d %d", &n,&m) != 2) return 0;
    
    int A[MAX_N][MAX_N] = {0};
    
    for(int i = 0; i < m; i++) {
        int u,v;
        scanf("%d %d", &u, &v);
        A[u][v] = 1;
        A[v][u] = 1;
    }
    
    printf("Ma tran ke:\n");
    for(int i = 1; i <= n; i++) {
        for(int j = 1; j <= n; j++) {
            printf("%d", A[i][j]);
            if(j< n) printf(" ");
        }
        printf("\n");
    }
    return 0;
}
// Câu 11
/*
Tôn Ngộ Không là một trong các nhân vật chính của truyện Tây du ký. Khi còn ở Hoa Quả Sơn, Tôn Ngộ Không là vua của loài khỉ (Mỹ Hầu Vương). Hoa Quả Sơn có rất nhiều cây ăn trái, nên loài khỉ rất thích. Do đặc tính của mình, khỉ không thích đi mà chỉ thích chuyền từ cây này sang cây khác. Tuy nhiên, nếu khoảng cách giữa hai cây quá xa thi chúng không thể chuyền qua lại được.

Đường đường là vua của loài khỉ, Tôn Ngộ Không muốn vạch ra một kế hoạch hái trái cây trên tất cả các cây có trên Hoa Quả Sơn mà không cần phải nhảy xuống đất. Tôn Ngộ Không dự định sẽ bắt đầu leo lên một cây, hái trái của cây này, sau đó chuyền qua một cây kế tiếp hái trái của này và tiếp tục như thế cho đến khi tất cả các cây đều được hái trái. Một cây có thể được chuyền qua chuyền lại nhiều lần.

Hãy giúp Tôn Ngộ Không kiểm tra xem kế hoạch này có thể thực hiện được không.

Đầu vào (Input):

Giả sử số lượng cây ăn trái ở Hoa Quả Sơn là n cây và được đánh số từ 1 đến n.

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số cây và số cặp cây có thể chuyền qua lại.
m dòng tiếp theo mỗi dòng chứa 2 số nguyên u v, cách nhau 1 khoảng trắng, nói rằng có thể chuyền từ cây u sang cây v hoặc chuyền từ cây v sang cây u.
Đầu ra (Output):

Nếu kế hoạch của Tôn Ngộ Không có thể thực hiện được DUOC, ngược lại in ra KHONG.
Xem thêm ví dụ bên dưới. Trong ví dụ đầu tiên, Tôn Ngộ Không bắt đầu từ cây 1, chuyền qua cây 2, sau đó chuyền ngược về 1, chuyền tiếp sang 3 và sau cùng là sang 4.

For example:

Input	Result
4 3
2 1
1 3
3 4
			DUOC
4 2
1 2
3 4
			KHONG
*/
//code
#include <stdio.h>

#define MAX_N 1005
#define MAX_M 10005

int head[MAX_N], to[2 * MAX_M], next_edge[2 * MAX_M], edge_cnt = 0;
int visited[MAX_N];
int queue[MAX_N];

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    next_edge[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        visited[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
        add_edge(v, u);
    }

    int front = 0, rear = 0;
    int count = 0;

    if (n >= 1) {
        visited[1] = 1;
        queue[rear++] = 1;
        count = 1;
    }

    while (front < rear) {
        int u = queue[front++];
        for (int e = head[u]; e != -1; e = next_edge[e]) {
            int v = to[e];
            if (!visited[v]) {
                visited[v] = 1;
                queue[rear++] = v;
                count++;
            }
        }
    }

    if (count == n) {
        printf("DUOC\n");
    } else {
        printf("KHONG\n");
    }

    return 0;
}
// Câu 12
/*
Viết chương trình đọc vào một đơn đồ thị vô hướng và kiểm tra xem nó có chứa chu trình hay không.

Nhắc lại: Chu trình là một đường đi có đỉnh đầu trùng với đỉnh cuối.

Đầu vào (Input):

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.
m dòng tiếp theo mỗi dòng chứa 2 số nguyên u, v mô tả cung (u, v).
Đầu ra (Output):

In ra màn hình CIRCLED nếu đồ thị có chứa chu trình, ngược lại in ra NO CIRCLE
Xem thêm ví dụ bên dưới.
For example:

Input	Result
3 2  
1 3
3 2

NO CIRCLE

7 9
1 2
1 3
1 4
2 3
2 6
3 7
4 5
5 3
5 7

CIRCLED

7 11
1 2
1 3
2 4
2 5
2 6
3 2
3 5
3 6
4 7
5 7
6 4

CIRCLED

3 2
1 2
2 3

NO CIRCLE

4 3
1 2
2 3
4 2
NO CIRCLE
*/
//code
#include <stdio.h>

#define MAX_N 1005
#define MAX_M 10005

int head[MAX_N], to[2 * MAX_M], next_edge[2 * MAX_M], edge_cnt = 0;
int visited[MAX_N];

void add_edge(int u, int v) {
    to[edge_cnt] = v;
    next_edge[edge_cnt] = head[u];
    head[u] = edge_cnt++;
}

int dfs_has_cycle(int u, int parent) {
    visited[u] = 1;
    for (int e = head[u]; e != -1; e = next_edge[e]) {
        int v = to[e];
        if (!visited[v]) {
            if (dfs_has_cycle(v, u)) {
                return 1;
            }
        } else if (v != parent) {
            // Đã thăm v và v không phải cha trực tiếp của u => tồn tại chu trình
            return 1;
        }
    }
    return 0;
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 1; i <= n; i++) {
        head[i] = -1;
        visited[i] = 0;
    }

    for (int i = 0; i < m; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        if (u == v) {
            // Khuyên (nếu có) cũng tạo chu trình độ dài 1
            printf("CIRCLED\n");
            return 0;
        }
        add_edge(u, v);
        add_edge(v, u);
    }

    int has_cycle = 0;
    for (int u = 1; u <= n; u++) {
        if (!visited[u]) {
            if (dfs_has_cycle(u, -1)) {
                has_cycle = 1;
                break;
            }
        }
    }

    if (has_cycle) {
        printf("CIRCLED\n");
    } else {
        printf("NO CIRCLE\n");
    }

    return 0;
}
// Câu 13
/*
Cho mạng được biểu diễn bằng đồ thị n đỉnh, m cung. Đỉnh phát s = 1 và đỉnh thu t = n. Mỗi cung (u, v) có khả năng thông qua là C[u][v] và luồng đi qua nó là F[u][v]. Để tìm luồng lớn nhất trên mạng bằng giải thuật Ford - Fulkerson, ta phải khởi tạo một luồng hợp lệ nào đó trên mạng và sau đó tìm cách tăng luồng.

Luồng hợp lệ phải thoả mãn các yêu cầu sau:

0 <= F[u][v] <= C[u][v], với mọi cung (u, v)
Tổng luồng đi ra khỏi đỉnh s = Tổng luồng đi vào đỉnh t
Tổng luồng đi vào đỉnh u = Tổng luồng đi ra khỏi u (u khác s và u khác t)
Luồng tầm thường (trivial flow) là luồng có F[u][v] = 0 với mọi cung (u,v). Dĩ nhiên luồng tầm thường là luồng hợp lệ.

Giả sử người ta đã khởi tạo giá trị cho các luồng F[u][v] trên mạng, hãy viết chương trình kiểm tra xem luồng khởi tạo có hợp lệ không.

Đầu vào (Input)

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.
m dòng tiếp theo mỗi dòng chứa 3 số nguyên u v c f mô tả cung (u, v) có khả năng thông qua c và luồng khởi tạo f.
Đầu ra (Output):

Nếu luồng khởi tạo của mạng hợp lệ, in ra màn hình YES, ngược lại in ra NO.
Xem thêm ví dụ trong phần For example.

For example:

Input	Result
3 3  
1 2 9 0
2 3 4 0
1 3 4 0

YES

3 3  
1 2 9 3
2 3 4 3
1 3 4 1

YES
*/
//code
#include <stdio.h>

#define MAX_N 1005

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    long long in_flow[MAX_N] = {0};
    long long out_flow[MAX_N] = {0};
    int valid = 1;

    for (int i = 0; i < m; i++) {
        int u, v;
        long long c, f;
        scanf("%d %d %lld %lld", &u, &v, &c, &f);

        // 1. Kiểm tra 0 <= f <= c
        if (f < 0 || f > c) {
            valid = 0;
        }

        // Cộng dồn luồng đi ra khỏi u và đi vào v
        if (u >= 1 && u <= n) out_flow[u] += f;
        if (v >= 1 && v <= n) in_flow[v] += f;
    }

    int s = 1, t = n;

    // 2. Kiểm tra bảo toàn luồng tại các đỉnh trung gian (u != s và u != t)
    for (int u = 1; u <= n; u++) {
        if (u != s && u != t) {
            if (in_flow[u] != out_flow[u]) {
                valid = 0;
                break;
            }
        }
    }

    // 3. Kiểm tra tổng luồng đi ra khỏi s bằng tổng luồng đi vào t
    if (out_flow[s] != in_flow[t]) {
        valid = 0;
    }

    if (valid) {
        printf("YES\n");
    } else {
        printf("NO\n");
    }

    return 0;
}
// Câu 14
/*
Cho cấu trúc dữ liệu đồ thị Graph được cài đặt bằng phương pháp "Ma trận kề" dùng để lưu trữ các đồ thị có hướng (có thể chứa đa cung và chứa khuyên).

```#define MAX_N 100
typedef struct {
    int n, m;
    int A[MAX_N][MAX_N];
} Graph;
```
Viết hàm int indegree(Graph *pG, int u) để tính bậc vào của đỉnh theo mẫu (prototype):

```int indegree(Graph *pG, int u) {
}```
Chú ý

Các tham số của hàm indegree() luôn hợp lệ (1≤u≤n)
, bạn không cần kiểm tra.
Không nộp toàn bộ chương trình, chỉ nộp phần định nghĩa hàm indegree().
For example:

Input	Result
4 4
1 3
4 2
3 1
1 1

deg_in(1) = 2
deg_in(2) = 1
deg_in(3) = 1
deg_in(4) = 0

*/
//code
int indegree(Graph *pG, int u) {
	int deg = 0;
	for (int v = 1; v <= pG->n; v++) {
		deg += pG->A[v][u]; // Cộng số lượng cung từ v đến u
	}
	return deg;
}
