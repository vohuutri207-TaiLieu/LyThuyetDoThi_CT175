/*
Viết chương trình tìm cây khung có trọng số nhỏ nhất bằng giải thuật Kruskal.

Đầu vào:

Dữ liệu đầu vào được nhập từ bàn phím với định dạng

- Dòng đầu tiên chứa 2 số nguyên n và m, tương ứng là số đỉnh và số cung.

- m dòng tiếp theo mỗi dòng chứa 3 số nguyên u, v, w mô tả cung (u, v) có trọng số w.

Đầu ra:

In ra màn hình trọng số của cây khung tìm được và danh sách các cung theo thứ tự tăng dần của trọng số.

Quy ước: các cung được in ra theo định dạng:

u v w

với (u < v), mỗi cung trên 1 dòng. Nếu hai cung có trọng số bằng nhau thì cung nào có u nhỏ hơn sẽ được in trước. Nếu có trọng số bằng nhau và u giống nhau thì cung nào có v nhỏ hơn sẽ in trước.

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
1 2 3
2 3 6
4 3 1
1 4 9

10
3 4 1
1 2 3
2 3 6

4 4
1 2 3
3 2 5
4 2 5
3 4 9

13
1 2 3
2 3 5
2 4 5

*/

//Code
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int u, v, w;
} Edge;

Edge edges[10005];
int parent[1005];
int n, m;
    
// So sanh cac canh theo trong so, u, v
int cmp(const void *a, const void *b) {
    Edge *x = (Edge *)a;
    Edge *y = (Edge *)b;

    if (x->w != y->w)
        return x->w - y->w;
    if (x->u != y->u)
        return x->u - y->u;
    return x->v - y->v;
}

// Tim goc cua tap hop
int find(int u) {
    if (parent[u] != u)
        parent[u] = find(parent[u]);
    return parent[u];
}

// Hop hai tap hop
int unite(int u, int v) {
    int ru = find(u);
    int rv = find(v);

    if (ru == rv)
        return 0;

    parent[ru] = rv;
    return 1;
}

int main() {
    scanf("%d%d", &n, &m);

    for (int i = 0; i < m; i++) {
        scanf("%d%d%d", &edges[i].u,
              &edges[i].v, &edges[i].w);

        // Dam bao u < v
        if (edges[i].u > edges[i].v) {
            int temp = edges[i].u;
            edges[i].u = edges[i].v;
            edges[i].v = temp;
        }
    }

    // Sap xep canh theo w, u, v
    qsort(edges, m, sizeof(Edge), cmp);

    // Khoi tao DSU
    for (int i = 1; i <= n; i++)
        parent[i] = i;

    int total = 0;
    int count = 0;

    Edge mst[1005];

    // Thuat toan Kruskal
    for (int i = 0; i < m && count < n - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;

        if (unite(u, v)) {
            mst[count++] = edges[i];
            total += edges[i].w;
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
