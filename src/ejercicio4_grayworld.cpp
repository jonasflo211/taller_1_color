#include "ejercicios.h"

void ejercicio4_grayworld() {
    Mat img_bgr = imread("imagen.jpg");
    if (img_bgr.empty()) {
        cout << "Error: No se pudo cargar 'imagen.jpg'" << endl;
        return;
    }

    int rows = img_bgr.rows;
    int cols = img_bgr.cols;
    double total_pixels = (double)rows * cols;

    // PASO 1 - Calcular suma de cada canal
    double sum_b = 0, sum_g = 0, sum_r = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b p = img_bgr.at<Vec3b>(i, j);
            sum_g += p[1];
            sum_r += p[2];
        }
    }

    // PASO 2 - Calcular promedios
    double avg_b = sum_b / total_pixels;
    double avg_g = sum_g / total_pixels;
    double avg_r = sum_r / total_pixels;

    // PASO 3 - Calcular promedio gris
    double gray_avg = (avg_b + avg_g + avg_r) / 3.0;

    // PASO 4 - Calcular factores de escala
    double scale_b = gray_avg / avg_b;
    double scale_g = gray_avg / avg_g;
    double scale_r = gray_avg / avg_r;

    // PASO 5 - Crear imagen corregida
    Mat img_resultado(rows, cols, CV_8UC3);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b p = img_bgr.at<Vec3b>(i, j);
            img_resultado.at<Vec3b>(i, j) = Vec3b(
                (uchar)min(p[0] * scale_b, 255.0),
                (uchar)min(p[1] * scale_g, 255.0),
                (uchar)min(p[2] * scale_r, 255.0)
            );
        }
    }

    if (imwrite("results/ejercicio4_resultado.jpg", img_resultado)) {
        cout << "Resultado guardado en: results/ejercicio4_resultado.jpg" << endl;
    }

    // imshow("Original", img_bgr);
    // imshow("Gray World", img_resultado);
    // waitKey(0);
    // destroyAllWindows();
}
