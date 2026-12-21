#define _POSIX_C_SOURCE 200112L
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct { float x, y, z; } PointAoS;
typedef struct { float *x, *y, *z; } PointsSoA;

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

__attribute__((noipa))
float sum_x_aos(const PointAoS *p, size_t n) {
    float s = 0.0f;
    for (size_t i = 0; i < n; i++) {
        s += p[i].x;
    }
    return s;
}

__attribute__((noipa))
float sum_x_soa(const PointsSoA *p, size_t n) {
    const float *x = p->x;
    float s = 0.0f;
    for (size_t i = 0; i < n; i++) {
        s += x[i];
    }
    return s;
}

__attribute__((noipa))
float sum_xyz_aos(const PointAoS *p, size_t n) {
    float s = 0.0f;
    for (size_t i = 0; i < n; i++) {
        s += p[i].x + p[i].y + p[i].z;
    }
    return s;
}

__attribute__((noipa))
float sum_xyz_soa(const PointsSoA *p, size_t n) {
    const float *x = p->x;
    const float *y = p->y;
    const float *z = p->z;
    float s = 0.0f;
    for (size_t i = 0; i < n; i++) {
        s += x[i] + y[i] + z[i];
    }
    return s;
}

int main(int argc, char **argv) {
    const size_t n = 10000000ull;
    PointAoS *aos = NULL;
    PointsSoA soa = {0};

    if (posix_memalign((void **)&aos, 64, n * sizeof(PointAoS)) != 0 ||
        posix_memalign((void **)&soa.x, 64, n * sizeof(float)) != 0 ||
        posix_memalign((void **)&soa.y, 64, n * sizeof(float)) != 0 ||
        posix_memalign((void **)&soa.z, 64, n * sizeof(float)) != 0) {
        return 1;
    }

    for (size_t i = 0; i < n; i++) {
        float vx = (float)(i & 255u) * 0.01f;
        float vy = (float)((i + 7u) & 255u) * 0.01f;
        float vz = (float)((i + 19u) & 255u) * 0.01f;
        aos[i].x = vx; aos[i].y = vy; aos[i].z = vz;
        soa.x[i] = vx; soa.y[i] = vy; soa.z[i] = vz;
    }

    if (argc >= 3 && strcmp(argv[1], "single") == 0) {
        volatile float res = 0.0f;
        if (strcmp(argv[2], "x_aos") == 0) res = sum_x_aos(aos, n);
        else if (strcmp(argv[2], "x_soa") == 0) res = sum_x_soa(&soa, n);
        else if (strcmp(argv[2], "xyz_aos") == 0) res = sum_xyz_aos(aos, n);
        else if (strcmp(argv[2], "xyz_soa") == 0) res = sum_xyz_soa(&soa, n);
        (void)res;
        free(aos); free(soa.x); free(soa.y); free(soa.z);
        return 0;
    }

    const int reps = 10;
    volatile float sink = 0.0f;
    double best_xa = 1e30, best_xs = 1e30, best_xyza = 1e30, best_xyzs = 1e30;
    float rx_a = 0, rx_s = 0, rxyz_a = 0, rxyz_s = 0;

    for (int r = 0; r < reps; r++) {
        double t0 = now();
        rx_a = sum_x_aos(aos, n);
        double dt = now() - t0;
        if (dt < best_xa) best_xa = dt;
        sink += rx_a;
    }
    for (int r = 0; r < reps; r++) {
        double t0 = now();
        rx_s = sum_x_soa(&soa, n);
        double dt = now() - t0;
        if (dt < best_xs) best_xs = dt;
        sink += rx_s;
    }
    for (int r = 0; r < reps; r++) {
        double t0 = now();
        rxyz_a = sum_xyz_aos(aos, n);
        double dt = now() - t0;
        if (dt < best_xyza) best_xyza = dt;
        sink += rxyz_a;
    }
    for (int r = 0; r < reps; r++) {
        double t0 = now();
        rxyz_s = sum_xyz_soa(&soa, n);
        double dt = now() - t0;
        if (dt < best_xyzs) best_xyzs = dt;
        sink += rxyz_s;
    }

    double mb_xa = (double)(n * sizeof(PointAoS)) / 1e6;
    double mb_xs = (double)(n * sizeof(float)) / 1e6;
    double mb_xyz = (double)(n * sizeof(PointAoS)) / 1e6;

    FILE *csv = fopen("aos_soa.csv", "w");
    fprintf(csv, "# mode ms bytes_per_op eff_gbs\n");

    printf("sum_x_aos   %.3f ms | %.1f B/op | %.2f GB/s | res=%.1f\n",
           best_xa * 1e3, 12.0, (mb_xa / 1e3) / best_xa, rx_a);
    printf("sum_x_soa   %.3f ms | %.1f B/op | %.2f GB/s | res=%.1f (speedup=%.2fx)\n",
           best_xs * 1e3, 4.0, (mb_xs / 1e3) / best_xs, rx_s, best_xa / best_xs);
    printf("sum_xyz_aos %.3f ms | %.1f B/op | %.2f GB/s | res=%.1f\n",
           best_xyza * 1e3, 4.0, (mb_xyz / 1e3) / best_xyza, rxyz_a);
    printf("sum_xyz_soa %.3f ms | %.1f B/op | %.2f GB/s | res=%.1f (ratio=%.2fx)\n",
           best_xyzs * 1e3, 4.0, (mb_xyz / 1e3) / best_xyzs, rxyz_s, best_xyza / best_xyzs);

    fprintf(csv, "sum_x_aos %.3f 12.0 %.2f\n", best_xa * 1e3, (mb_xa / 1e3) / best_xa);
    fprintf(csv, "sum_x_soa %.3f 4.0 %.2f\n", best_xs * 1e3, (mb_xs / 1e3) / best_xs);
    fprintf(csv, "sum_xyz_aos %.3f 4.0 %.2f\n", best_xyza * 1e3, (mb_xyz / 1e3) / best_xyza);
    fprintf(csv, "sum_xyz_soa %.3f 4.0 %.2f\n", best_xyzs * 1e3, (mb_xyz / 1e3) / best_xyzs);
    fclose(csv);

    (void)sink;
    free(aos); free(soa.x); free(soa.y); free(soa.z);
    return 0;
}
