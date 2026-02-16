#include "ejercicios.h"

void ejercicio6_gamma(double gamma) {
    Mat img_bgr = imread("imagen.jpg");
    if (img_bgr.empty()) {
        cout << "Error: No se pudo cargar 'imagen.jpg'" << endl;
        return;
    }

    int rows = img_bgr.rows;
    int cols = img_bgr.cols;

    // PASO 1 - Crear tabla de lookup (para eficiencia)
    uchar lut[256];
    for (int i = 0; i < 256; i++) {
        lut[i] = (uchar)saturate_cast<uchar>(pow(i / 255.0, gamma) * 255.0);
    }

    // PASO 2 - Aplicar transformación a cada píxel
    Mat img_resultado(rows, cols, CV_8UC3);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b p = img_bgr.at<Vec3b>(i, j);
            img_resultado.at<Vec3b>(i, j) = Vec3b(
                lut[p[0]],
                lut[p[1]],
                lut[p[2]]
            );
        }
    }

    if (imwrite("results/ejercicio6_resultado.jpg", img_resultado)) {
        cout << "Resultado guardado en: results/ejercicio6_resultado.jpg" << endl;
    }

    // imshow("Original", img_bgr);
    // imshow("Gamma = " + to_string(gamma), img_resultado);
    // waitKey(0);
    // destroyAllWindows();
}
