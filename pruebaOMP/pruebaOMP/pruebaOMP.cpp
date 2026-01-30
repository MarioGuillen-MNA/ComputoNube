#include "pch.h"
#include <random>
#include <iostream>
#include <omp.h>

#define N 1000
#define mostrar 15

void imprimeArreglo(float* d);

using namespace std;

int main()
{
    int pedazos = 100;

    mt19937 gen(12345); 
    uniform_real_distribution<float> dist(0.0f, 100.0f);

    
    float a[N], b[N], c[N];
    int i;

    for (i = 0; i < N; i++)
    {
        a[i] = dist(gen);
        b[i] = dist(gen);
    }

    cout << "Sumando Arreglos en Paralelo!\n";

#pragma omp parallel for schedule(static, pedazos)
    for (i = 0; i < N; i++)
       c[i] = a[i] + b[i];

    cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo a: " << endl;
    imprimeArreglo(a);
    cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo b: " << endl;
    imprimeArreglo(b);
    cout << "Imprimiendo los primeros " << mostrar << " valores del arreglo c: " << endl;
    imprimeArreglo(c);

    cout << "# de threads: " << omp_get_max_threads() << "\n";

    return 0;
}

void imprimeArreglo( float* d)
{
    for (int x = 0; x < mostrar; x++)
        cout << d[x] << " - ";
    cout << endl;
}