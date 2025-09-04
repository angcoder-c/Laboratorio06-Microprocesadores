/*
 * ANGEL GABRIEL CHAVEZ OTZOY
 * 24248
 * 31 / 08 / 2025
 */
 
#include <iostream>
#include <pthread.h>
#include <cmath>
#include <iomanip>
#include <mutex>

using namespace std;

// mutex
mutex output_mutex;

// parametros a cada hilo
struct ThreadData {
    // n del hilo
    int n;
    double result;
    int thread_id;
};

// FUNCION DE ENTRADA PARA CADA HILO
// 3 / 2^n
void* calculate_term(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    double denominador = pow(2.0, data->n);
    data->result = 3.0 / denominador;
    lock_guard<mutex> lock(output_mutex);
    cout
    << "Hilo "
    << data -> thread_id
    << ": n="
    << data -> n
    << " -> 3 / 2^"
    << data -> n
    << ") = 3 / "
    << (long long) denominador
    << " = "
    << data -> result
    << endl;
    return nullptr;
}

int main() {
    int max_n;
    
    cout << "BIENVENIDO" << endl;
    cout << "Serie: (n=0 a N) 3/2^n" << endl;
    cout << "Valor maximo de n: ";
    cin >> max_n;
    
    if (max_n < 0) {
        cout << "ERROR: numero negativo" << endl;
        return 1;
    }
    
    int num_threads = max_n + 1; // 0 a max_n
    

    // vectors para hilos
    pthread_t* threads = new pthread_t[num_threads];
    ThreadData* thread_data = new ThreadData[num_threads];
    
    // crear hilos
    for (int i = 0; i <= max_n; i++) {
        thread_data[i].n = i;
        thread_data[i].thread_id = i + 1;
        thread_data[i].result = 0.0;
        
        // lanzar el hilo
        int result = pthread_create(&threads[i], nullptr, calculate_term, &thread_data[i]);
        if (result != 0) {
            cout << "Error al crear el hilo " << i << endl;
            return 1;
        }
    }

    // suma total
    double total_sum = 0.0;
    for (int i = 0; i <= max_n; i++) {
        pthread_join(threads[i], nullptr);
        total_sum += thread_data[i].result;
    }
    
    cout << "\n=========== RESULTADOS ==========" << endl;
    for (int i = 0; i <= max_n; i++) {
        cout << "n=" << i << ": " << thread_data[i].result << endl;
    }
    cout << "CONVERGENCIA DE LA SERIE: " << total_sum << endl;

    // liberar memoria
    delete[] threads;
    delete[] thread_data;
    
    return 0;
}