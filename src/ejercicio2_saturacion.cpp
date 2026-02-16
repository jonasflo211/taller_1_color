#include "ejercicios.h"

void ejercicio2_saturacion() {
    Mat img_bgr = imread("imagen.jpg");
    if (img_bgr.empty()) {
        cout << "Error: No se pudo cargar 'imagen.jpg'" << endl;
        return;
    }

    int rows = img_bgr.rows;
    int cols = img_bgr.cols;
    Mat img_hsv(rows, cols, CV_64FC3); // Usamos double para mayor precisión intermedia

    // TODO: Copiar código de conversión BGR -> HSV aquí
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b p = img_bgr.at<Vec3b>(i, j);
            double b = p[0] / 255.0;
            double g = p[1] / 255.0;
            double r = p[2] / 255.0;

            double cmax = max({r, g, b});
            double cmin = min({r, g, b});
            double delta = cmax - cmin;

            double h = 0;
            if (delta == 0) h = 0;
            else if (cmax == r) h = 60 * fmod(((g - b) / delta), 6);
            else if (cmax == g) h = 60 * (((b - r) / delta) + 2);
            else if (cmax == b) h = 60 * (((r - g) / delta) + 4);
            if (h < 0) h += 360;

            double s = (cmax == 0) ? 0 : (delta / cmax);
            double v = cmax;

            img_hsv.at<Vec3d>(i, j) = Vec3d(h, s, v);
        }
    }

    // PASO 2: Multiplicar S por 1.5 (sin exceder 1.0 ya que está normalizado)
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3d hsv = img_hsv.at<Vec3d>(i, j);
            hsv[1] = min(hsv[1] * 1.5, 1.0); // S = min(S * 1.5, 1.0)
            img_hsv.at<Vec3d>(i, j) = hsv;
        }
    }

    Mat img_resultado(rows, cols, CV_8UC3);

    // TODO: Implementar conversión HSV -> BGR
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3d hsv = img_hsv.at<Vec3d>(i, j);
            double h = hsv[0];
            double s = hsv[1];
            double v = hsv[2];

            double c = v * s;
            double x = c * (1 - abs(fmod(h / 60.0, 2) - 1));
            double m = v - c;

            double r1, g1, b1;
            if (h >= 0 && h < 60) { r1 = c; g1 = x; b1 = 0; }
            else if (h >= 60 && h < 120) { r1 = x; g1 = c; b1 = 0; }
            else if (h >= 120 && h < 180) { r1 = 0; g1 = c; b1 = x; }
            else if (h >= 180 && h < 240) { r1 = 0; g1 = x; b1 = c; }
            else if (h >= 240 && h < 300) { r1 = x; g1 = 0; b1 = c; }
            else { r1 = c; g1 = 0; b1 = x; }

            img_resultado.at<Vec3b>(i, j) = Vec3b(
                (uchar)((b1 + m) * 255),
                (uchar)((g1 + m) * 255),
                (uchar)((r1 + m) * 255)
            );
        }
    }

    if (imwrite("results/ejercicio2_resultado.jpg", img_resultado)) {
        cout << "Resultado guardado en: results/ejercicio2_resultado.jpg" << endl;
    }

    // imshow("Original", img_bgr);
    // imshow("Saturacion Aumentada", img_resultado);
    // waitKey(0);
    // destroyAllWindows();
}
