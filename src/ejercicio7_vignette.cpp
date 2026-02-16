#include "ejercicios.h"

void ejercicio7_vignette(double k) {
    Mat img_bgr = imread("imagen.jpg");
    if (img_bgr.empty()) {
        cout << "Error: No se pudo cargar 'imagen.jpg'" << endl;
        return;
    }

    int rows = img_bgr.rows;
    int cols = img_bgr.cols;

    // PASO 1 - Calcular centro de la imagen
    double cx = cols / 2.0;
    double cy = rows / 2.0;

    // PASO 2 - Calcular distancia máxima (a la esquina)
    double d_max = sqrt(pow(cx, 2) + pow(cy, 2));

    // PASO 3 - Aplicar corrección píxel por píxel
    Mat img_resultado(rows, cols, CV_8UC3);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            double dy = i - cy;
            double dx = j - cx;
            double d = sqrt(dx * dx + dy * dy);
            double d_norm = d / d_max;

            // Factor f = 1 / (1 - k * d_norm^2)
            double f = 1.0 / (1.0 - k * pow(d_norm, 2));

            Vec3b p = img_bgr.at<Vec3b>(i, j);
            img_resultado.at<Vec3b>(i, j) = Vec3b(
                (uchar)min(p[0] * f, 255.0),
                (uchar)min(p[1] * f, 255.0),
                (uchar)min(p[2] * f, 255.0)
            );
        }
    }

    if (imwrite("results/ejercicio7_resultado.jpg", img_resultado)) {
        cout << "Resultado guardado en: results/ejercicio7_resultado.jpg" << endl;
    }

    // imshow("Original", img_bgr);
    // imshow("Viñeteo Corregido k=" + to_string(k), img_resultado);
    // waitKey(0);
    // destroyAllWindows();
}
