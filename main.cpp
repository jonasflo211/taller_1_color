#include "ejercicios.h"

int main() {
    int opcion = -1;
    while (opcion != 0) {
        cout << "\nTaller Color - Cely, Florez, Burbano" << endl;
        cout << "1. Ejercicio 1: BGR a HSV Manual" << endl;
        cout << "2. Ejercicio 2: Saturacion Manual" << endl;
        cout << "3. Ejercicio 3: K-Means Manual" << endl;
        cout << "4. Ejercicio 4: Gray World Manual" << endl;
        cout << "6. Ejercicio 6: Correccion Gamma Manual" << endl;
        cout << "7. Ejercicio 7: Correccion de Vineteo Manual" << endl;
        cout << "0. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion) {
            case 1: ejercicio1_rgb_hsv(); break;
            case 2: ejercicio2_saturacion(); break;
            case 3: ejercicio3_kmeans(5); break;
            case 4: ejercicio4_grayworld(); break;
            case 6: ejercicio6_gamma(1.5); break;
            case 7: ejercicio7_vignette(0.4); break;
            case 0: cout << "Saliendo..." << endl; break;
            default: cout << "Opcion no valida." << endl; break;
        }
    }
    return 0;
}
