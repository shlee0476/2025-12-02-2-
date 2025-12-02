#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>

// M_PI가 math.h에 정의되지 않았을 경우를 대비하여 직접 정의
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define G 9.81
#define DT 0.01
#define V0 15.0
#define THETA_DEG 75.0

void CalculateFlight(double V0_x, double V0_y,
    double* tof_ptr, double* max_h_ptr, double* range_ptr) {

    double t = 0.0;
    double x = 0.0;
    double y = 0.0;
    double Vy = V0_y;
    double Vx = V0_x;
    double y_max = 0.0;

    double y_old = 0.0;
    double t_old = 0.0;

    while (y >= 0.0) {
        y_old = y;
        t_old = t;

        if (y > y_max) {
            y_max = y;
        }

        x = x + Vx * DT;
        y = y + Vy * DT;

        Vy = Vy - G * DT;

        t = t + DT;
    }

    double interpolation_factor = y_old / (y_old - y);

    double tof = t_old + interpolation_factor * DT;
    double range = Vx * tof;

    *tof_ptr = tof;
    *max_h_ptr = y_max;
    *range_ptr = range;
}

int main() {
    double theta_rad;
    double V0_x, V0_y;

    double results[3];

    theta_rad = THETA_DEG * M_PI / 180.0;
    V0_x = V0 * cos(theta_rad);
    V0_y = V0 * sin(theta_rad);

    CalculateFlight(V0_x, V0_y,
        &results[0], &results[1], &results[2]);

    printf("======================================\n");
    printf("       :: 물로켓 비행 시뮬레이션 ::      \n");
    printf("======================================\n");
    printf("  초기 속도 (V0)  : %.2f [m/s]\n", V0);
    printf("  발사 각도 (Theta): %.2f [deg]\n", THETA_DEG);
    printf("  시간 간격 (dt)  : %.2f [sec]\n", DT);
    printf("  중력 가속도 (g) : %.2f [m/s^2]\n", G);
    printf("--------------------------------------\n");
    printf("  [1] 체공 시간 (Time of Flight)  : %.4f [sec]\n", results[0]);
    printf("  [2] 최고 도달 높이 (Max Height) : %.4f [m]\n", results[1]);
    printf("  [3] 수평 사거리 (Range)         : %.4f [m]\n", results[2]);
    printf("======================================\n");

    return 0;
}