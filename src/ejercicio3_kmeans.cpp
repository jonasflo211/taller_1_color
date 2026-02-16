#include "ejercicios.h"

struct Pixel {
    double r, g, b;
    Pixel() : r(0), g(0), b(0) {}
    Pixel(double r_, double g_, double b_) : r(r_), g(g_), b(b_) {}
};

double distancia_euclidiana(const Pixel& p1, const Pixel& p2) {
    return sqrt(pow(p1.r - p2.r, 2) + pow(p1.g - p2.g, 2) + pow(p1.b - p2.b, 2));
}

void ejercicio3_kmeans(int K) {
    Mat img_bgr = imread("imagen.jpg");
    if (img_bgr.empty()) {
        cout << "Error: No se pudo cargar 'imagen.jpg'" << endl;
        return;
    }

    Mat img_small;
    resize(img_bgr, img_small, Size(160, 120));

    int rows = img_small.rows;
    int cols = img_small.cols;
    int total_pixels = rows * cols;

    cout << "Procesando " << total_pixels << " pixeles con K=" << K << endl;

    // PASO 1 - Crear array de pixeles
    vector<Pixel> data;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            Vec3b p = img_small.at<Vec3b>(i, j);
            data.push_back(Pixel(p[2], p[1], p[0]));
        }
    }

    // PASO 2 - Inicializar K centroides aleatorios
    vector<Pixel> centroides(K);
    for (int k = 0; k < K; k++) {
        centroides[k] = data[rand() % total_pixels];
    }

    // PASO 3 - Array para almacenar asignaciones
    vector<int> asignaciones(total_pixels);

    // PASO 4 - Iterar K-Means
    int max_iteraciones = 20;
    for (int iter = 0; iter < max_iteraciones; iter++) {
        // PASO 4a: Asignar cada pixel al centroide más cercano
        for (int i = 0; i < total_pixels; i++) {
            double dist_min = 1e18;
            int cluster_cercano = 0;
            for (int k = 0; k < K; k++) {
                double d = distancia_euclidiana(data[i], centroides[k]);
                if (d < dist_min) {
                    dist_min = d;
                    cluster_cercano = k;
                }
            }
            asignaciones[i] = cluster_cercano;
        }

        // PASO 4b: Recalcular centroides
        vector<double> sum_r(K, 0), sum_g(K, 0), sum_b(K, 0);
        vector<int> count(K, 0);

        for (int i = 0; i < total_pixels; i++) {
            int k = asignaciones[i];
            sum_r[k] += data[i].r;
            sum_g[k] += data[i].g;
            sum_b[k] += data[i].b;
            count[k]++;
        }

        for (int k = 0; k < K; k++) {
            if (count[k] > 0) {
                centroides[k].r = sum_r[k] / count[k];
                centroides[k].g = sum_g[k] / count[k];
                centroides[k].b = sum_b[k] / count[k];
            }
        }
    }

    // PASO 5 - Crear imagen cuantizada
    Mat img_quantized(rows, cols, CV_8UC3);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int k = asignaciones[i * cols + j];
            img_quantized.at<Vec3b>(i, j) = Vec3b(
                (uchar)centroides[k].b,
                (uchar)centroides[k].g,
                (uchar)centroides[k].r
            );
        }
    }

    if (imwrite("results/ejercicio3_resultado.jpg", img_quantized)) {
        cout << "Resultado guardado en: results/ejercicio3_resultado.jpg" << endl;
    }

    // PASO 6 - Crear paleta de colores
    int block_size = 100;
    Mat paleta(block_size, K * block_size, CV_8UC3);
    for (int k = 0; k < K; k++) {
        Rect r(k * block_size, 0, block_size, block_size);
        paleta(r).setTo(Scalar(centroides[k].b, centroides[k].g, centroides[k].r));
    }

    // imshow("Original (Small)", img_small);
    // imshow("K-Means Manual K=" + to_string(K), img_quantized);
    // imshow("Paleta", paleta);
    // waitKey(0);
    // destroyAllWindows();
}
