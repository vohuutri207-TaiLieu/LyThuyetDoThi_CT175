/*
Viết chương trình tìm luồng cực đại trên mạng bằng thuật toán Ford - Fullkerson (duyệt theo chiều rộng).

Đầu vào (Input):

Dữ liệu đầu vào được nhập từ bàn phím với định dạng:

- Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.

- m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w.

Đầu ra (Output):

In ra màn hình theo định dạng sau:

- Dòng đầu tiên in luồng cực đại theo dạng: Max flow: s

- Dòng thứ hai in các đỉnh của X0 theo dạng: X0: x1 x2 ..., mỗi đỉnh cách nhau 1 khoảng trắng

- Dòng thứ ba in các đỉnh của Y0 theo dạng: Y0: y1 y2 ..., mỗi đỉnh cách nhau 1 khoảng trắng

Xem thêm ví dụ bên dưới.

Chú ý:

Để chạy thử chương trình, bạn nên tạo một tập tin dt.txt chứa đồ thị cần kiểm tra.
Thêm dòng freopen("dt.txt", "r", stdin); vào ngay sau hàm main(). Khi nộp bài, nhớ gỡ bỏ dòng này ra.
Có thể sử dụng đoạn chương trình đọc dữ liệu mẫu sau đây:
	freopen("dt.txt", "r", stdin); //Khi nộp bài nhớ bỏ dòng này.
	Graph G;
	int n, m, u, v, w, e;
	scanf("%d%d", &n, &m);
	init_graph(&G, n);
	
	for (e = 0; e < m; e++) {
		scanf("%d%d%d", &u, &v, &c);
		add_edge(&G, u, v, w);
	}




For example:

Input	Result
3 3  
1 2 9
2 3 4
1 3 4

Max flow: 8
X0: 1 2
Y0: 3

7 10
1 2 9
1 3 4
1 4 8
2 3 4
2 6 3
3 7 7
4 5 5
5 3 3
5 7 2
6 7 6

Max flow: 12
X0: 1 2 3 4 5 
Y0: 6 7
*/
//Code

#include <stdio.h>
#include <string.h>

#define MAX 1005
#define INF 1000000000

int capacity[MAX][MAX];
int flow[MAX][MAX];
int visited[MAX];
int parent[MAX];
int queue[MAX];

int n, m;

// BFS tim duong tang luong
int BFS(int s, int t) {
    memset(visited, 0, sizeof(visited));

    int front = 0, rear = 0;

    queue[rear++] = s;
    visited[s] = 1;
    parent[s] = -1;

    while (front < rear) {
        int u = queue[front++];

        for (int v = 1; v <= n; v++) {
            int residual = capacity[u][v] - flow[u][v];

            // Kiem tra kha nang di chuyen tren mang du luong
            if (!visited[v] && residual > 0) {
                visited[v] = 1;
                parent[v] = u;
                queue[rear++] = v;

                if (v == t)
                    return 1;
            }
        }
    }

    return 0;
}

// Thuat toan Ford-Fulkerson dung BFS
int FordFulkerson(int s, int t) {
    int maxFlow = 0;

    while (BFS(s, t)) {
        int pathFlow = INF;

        // Tim luong tang nho nhat tren duong di
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            int residual = capacity[u][v] - flow[u][v];

            if (residual < pathFlow)
                pathFlow = residual;
        }

        // Cap nhat luong tren cac cung
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];

            flow[u][v] += pathFlow;
            flow[v][u] -= pathFlow;
        }

        maxFlow += pathFlow;
    }

    return maxFlow;
}

int main() {
    int u, v, w;

    scanf("%d%d", &n, &m);

    memset(capacity, 0, sizeof(capacity));
    memset(flow, 0, sizeof(flow));

    // Doc du lieu
    for (int i = 0; i < m; i++) {
        scanf("%d%d%d", &u, &v, &w);
        capacity[u][v] += w;
    }

    // Nguon s = 1, dich t = n
    int s = 1;
    int t = n;

    int maxFlow = FordFulkerson(s, t);

    printf("Max flow: %d\n", maxFlow);

    // BFS tren mang du luong sau khi tim luong cuc dai
    BFS(s, t);

    // In tap X0: cac dinh con den duoc tu nguon
    printf("X0:");
    for (int i = 1; i <= n; i++) {
        if (visited[i])
            printf(" %d", i);
    }

    printf("\n");

    // In tap Y0: cac dinh con lai
    printf("Y0:");
    for (int i = 1; i <= n; i++) {
        if (!visited[i])
            printf(" %d", i);
    }

    printf("\n");

    return 0;
}