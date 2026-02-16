#include "ejercicios.h"

void ejercicio1_rgb_hsv() {
    Mat img_bgr = imread("imagen.jpg");
    if (img_bgr.empty()) {
        cout << "Error: No se pudo cargar 'imagen.jpg'" << endl;
        return;
    }

    int rows = img_bgr.rows;
    int cols = img_bgr.cols;
    Mat img_hsv(rows, cols, CV_8UC3);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            // Nota: OpenCV usa BGR por defecto
            Vec3b pixel_bgr = img_bgr.at<Vec3b>(i, j);
            
            // Obtener valores BGR y normalizar
            double b = pixel_bgr[0] / 255.0;
            double g = pixel_bgr[1] / 255.0;
            double r = pixel_bgr[2] / 255.0;

            // Calcular Cmax, Cmin, Delta
            double cmax = max({r, g, b});
            double cmin = min({r, g, b});
            double delta = cmax - cmin;

            // Calcular Hue (H)
            double h = 0;
            if (delta == 0) {
                h = 0;
            } else if (cmax == r) {
                h = 60 * fmod(((g - b) / delta), 6);
            } else if (cmax == g) {
                h = 60 * (((b - r) / delta) + 2);
            } else if (cmax == b) {
                h = 60 * (((r - g) / delta) + 4);
            }

            if (h < 0) h += 360;

            // Calcular Saturation (S)
            double s = (cmax == 0) ? 0 : (delta / cmax);

            // Calcular Value (V)
            double v = cmax;

            // Asignar valores HSV al píxel (escalado para OpenCV)
            // H: [0, 180], S: [0, 255], V: [0, 255]
            img_hsv.at<Vec3b>(i, j) = Vec3b((uchar)(h / 2.0), (uchar)(s * 255.0), (uchar)(v * 255.0));
        }
    }
    if (imwrite("results/ejercicio1_resultado.jpg", img_hsv)) {
        cout << "Resultado guardado en: results/ejercicio1_resultado.jpg" << endl;
    } else {
        cout << "Error al guardar 'results/ejercicio1_resultado.jpg'. Verifique la carpeta 'results'." << endl;
    }

    // imshow("Original BGR", img_bgr);
    // imshow("HSV (Manual)", img_hsv);
    // waitKey(0);
    // destroyAllWindows();
}
