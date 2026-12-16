#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x1, y1, x2, y2;
} Line;

// Check if a horizontal segment [x1, x2] at coordinate y exists/is covered by the given horizontal lines
int has_horizontal(Line *horiz, int h_count, int x1, int x2, int y) {
    for (int i = 0; i < h_count; i++) {
        if (horiz[i].y1 == y) {
            int h_min = (horiz[i].x1 < horiz[i].x2) ? horiz[i].x1 : horiz[i].x2;
            int h_max = (horiz[i].x1 > horiz[i].x2) ? horiz[i].x1 : horiz[i].x2;
            if (h_min <= x1 && h_max >= x2) {
                return 1;
            }
        }
    }
    return 0;
}

// Check if a vertical segment [y1, y2] at coordinate x exists/is covered by the given vertical lines
int has_vertical(Line *vert, int v_count, int x, int y1, int y2) {
    for (int i = 0; i < v_count; i++) {
        if (vert[i].x1 == x) {
            int v_min = (vert[i].y1 < vert[i].y2) ? vert[i].y1 : vert[i].y2;
            int v_max = (vert[i].y1 > vert[i].y2) ? vert[i].y1 : vert[i].y2;
            if (v_min <= y1 && v_max >= y2) {
                return 1;
            }
        }
    }
    return 0;
}

int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    Line horiz[50], vert[50];
    int h_count = 0, v_count = 0;

    int xs[100], ys[100];
    int x_cnt = 0, y_cnt = 0;

    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        if (y1 == y2) {
            if (x1 > x2) { int tmp = x1; x1 = x2; x2 = tmp; }
            horiz[h_count++] = (Line){x1, y1, x2, y2};
        } else if (x1 == x2) {
            if (y1 > y2) { int tmp = y1; y1 = y2; y2 = tmp; }
            vert[v_count++] = (Line){x1, y1, x2, y2};
        }
        xs[x_cnt++] = x1;
        xs[x_cnt++] = x2;
        ys[y_cnt++] = y1;
        ys[y_cnt++] = y2;
    }

    // Sort and get unique coordinates to test possible rectangle corners
    qsort(xs, x_cnt, sizeof(int), cmp);
    qsort(ys, y_cnt, sizeof(int), cmp);

    int ux[100], uy[100];
    int u_xcnt = 0, u_ycnt = 0;
    for (int i = 0; i < x_cnt; i++) {
        if (i == 0 || xs[i] != xs[i - 1]) ux[u_xcnt++] = xs[i];
    }
    for (int i = 0; i < y_cnt; i++) {
        if (i == 0 || ys[i] != ys[i - 1]) uy[u_ycnt++] = ys[i];
    }

    long long rectangle_count = 0;

    // Iterate over all pairs of X coordinates (left, right)
    for (int i = 0; i < u_xcnt; i++) {
        for (int j = i + 1; j < u_xcnt; j++) {
            int x1 = ux[i], x2 = ux[j];

            // Iterate over all pairs of Y coordinates (bottom, top)
            for (int k = 0; k < u_ycnt; k++) {
                for (int l = k + 1; l < u_ycnt; l++) {
                    int y1 = uy[k], y2 = uy[l];

                    // Check if all 4 segments exist
                    if (has_horizontal(horiz, h_count, x1, x2, y1) && // Bottom edge
                        has_horizontal(horiz, h_count, x1, x2, y2) && // Top edge
                        has_vertical(vert, v_count, x1, y1, y2) &&   // Left edge
                        has_vertical(vert, v_count, x2, y1, y2)) {   // Right edge
                        rectangle_count++;
                    }
                }
            }
        }
    }

    printf("%lld\n", rectangle_count);
    return 0;
}