#ifndef EJERCICIOS_H
#define EJERCICIOS_H

#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace cv;
using namespace std;

// Ejercicio 1
void ejercicio1_rgb_hsv();

// Ejercicio 2
void ejercicio2_saturacion();

// Ejercicio 3
void ejercicio3_kmeans(int K = 5);

// Ejercicio 4
void ejercicio4_grayworld();

// Ejercicio 6
void ejercicio6_gamma(double gamma = 1.5);

// Ejercicio 7
void ejercicio7_vignette(double k = 0.4);

#endif
