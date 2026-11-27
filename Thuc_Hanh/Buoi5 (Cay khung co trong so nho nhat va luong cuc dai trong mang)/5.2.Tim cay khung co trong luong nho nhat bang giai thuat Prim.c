/*
Viết chương trình tìm cây khung có trọng số nhỏ nhất bằng giải thuật Prim.

Đầu vào (Input):

Dữ liệu đầu vào được nhập từ bàn phím với định dạng

- Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.

- m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w.

Đầu ra (Output):

In ra màn hình theo định dạng sau:

- Dòng đầu tiên in trọng số của cây khung tìm được

- n - 1 dòng kế tiếp in ra các cung của cây tìm tìm được theo định dạng: u v w. Cung (u1, v1) sẽ được in ra trước cung (u2, v2) nếu (u1 < u2) hoặc (u1 = u2 và v1 < v2).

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
// code

#include <stdio.h>

#define MAX 1005
#define INF 1000000000

typedef struct {
    int u, v, w;
} Edge;

int a[MAX][MAX];
int visited[MAX];
Edge mst[MAX];

int main() {
    int n, m;
    scanf("%d%d", &n, &m);

    // Khoi tao ma tran trong so
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            a[i][j] = INF;
        }
    }

    // Doc danh sach canh
    for (int i = 0; i < m; i++) {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);

        a[u][v] = w;
        a[v][u] = w;
    }

    // Bat dau tu dinh 1
    visited[1] = 1;

    int count = 0;
    int total = 0;

    // Thuat toan Prim
    while (count < n - 1) {
        int min = INF;
        int u = -1, v = -1;

        // Tim canh nho nhat noi cay voi dinh chua tham
        for (int i = 1; i <= n; i++) {
            if (visited[i]) {
                for (int j = 1; j <= n; j++) {
                    if (!visited[j] && a[i][j] < min) {
                        min = a[i][j];
                        u = i;
                        v = j;
                    }
                }
            }
        }

        // Khong ton tai cay khung
        if (u == -1) {
            return 0;
        }

        // Them canh vao cay khung
        mst[count].u = u;
        mst[count].v = v;
        mst[count].w = min;

        count++;
        total += min;
        visited[v] = 1;
    }

    // Sap xep cac canh theo u, sau do theo v
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (mst[i].u > mst[j].u ||
                (mst[i].u == mst[j].u &&
                 mst[i].v > mst[j].v)) {

                Edge temp = mst[i];
                mst[i] = mst[j];
                mst[j] = temp;
            }
        }
    }

    // In ket qua
    printf("%d\n", total);

    for (int i = 0; i < count; i++) {
        printf("%d %d %d\n",
               mst[i].u, mst[i].v, mst[i].w);
    }

    return 0;
}