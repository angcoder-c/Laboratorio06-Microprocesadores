/*
 * ANGEL GABRIEL CHAVEZ OTZOY
 * 24248
 * 31 / 08 / 2025
 */

#include <iostream>
#include <pthread.h>
#include <vector>
#include <iomanip>

using namespace std;

// parametros de cada hilo
struct ThreadData {
    int start;
    int end;
    long long sum;
    int thread_id;
};

long long fibonacci(int n) {
    if (n <= 1) return n;

    long long a = 0, b = 1, temp;
    for (int i = 2; i <= n; i++) {
        temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

// funcion de entrada
void* calculate_fibonacci_range(void* arg) {
    ThreadData* data = (ThreadData*)arg;
    data->sum = 0;

    cout
    << "[HILO "
    << data->thread_id
    << "] procesando rango {"
    << data -> start
    << ", "
    << data->end
    << "}"
    << endl;

    // calcuar el numero n de la sucesion
    for (int i = data->start; i <= data->end; i++) {
        long long fib_value = fibonacci(i);
        data->sum += fib_value;

        cout
        << "[HILO "
        << data->thread_id
        << "]: F"
        << i
        << " = "
        << fib_value
        << endl;
    }

    cout
    << "[HILO "
    << data -> thread_id
    << "] terminado. Suma parcial = "
    << data -> sum
    << endl;
    return nullptr;
}

int main() {
    int limit, num_threads;

    cout << "FIBONACCI PARALELO" << endl;
    cout << "Ingresar límite Fibonacci: ";
    cin >> limit;

    cout << "Numero de hilos: ";
    cin >> num_threads;

    if (limit < 0 || num_threads <= 0) {
        cout
        << "ERROR: valores negativos"
        << endl;
        return 1;
    }

    pthread_t* threads = new pthread_t[num_threads];
    ThreadData* thread_data = new ThreadData[num_threads];

    // rango para cada hilo
    int range_per_thread = (limit + 1) / num_threads;
    int remaining = (limit + 1) % num_threads;

    // crear hilos
    for (int i = 0; i < num_threads; i++) {
        thread_data[i].start = i * range_per_thread;
        thread_data[i].end = (i + 1) * range_per_thread - 1;

        // restantes
        if (i == num_threads - 1) {
            thread_data[i].end += remaining;
        }

        if (thread_data[i].end > limit) {
            thread_data[i].end = limit;
        }

        thread_data[i].thread_id = i + 1;
        thread_data[i].sum = 0;

        // crear el hilo
        int result = pthread_create(&threads[i], nullptr, calculate_fibonacci_range, &thread_data[i]);
        if (result != 0) {
            cout << "ERROR al crear el hilo " << i << endl;
            return 1;
        }
    }

    // esperar hilos
    long long total_sum = 0;
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], nullptr);
        total_sum += thread_data[i].sum;
    }

    cout << "\nRESULTADOS" << endl;
    for (int i = 0; i < num_threads; i++) {
        cout
        << "Hilo "
        << thread_data[i].thread_id
        << " - Rango {"
        << thread_data[i].start
        << ", "
        << thread_data[i].end
        << "} - Suma: "
        << thread_data[i].sum
        << endl;
    }

    // suma total
    cout
    << "SUMA TOTAL: "
    << total_sum
    << endl;

    // liberar memoria
    delete[] threads;
    delete[] thread_data;

    return 0;
}