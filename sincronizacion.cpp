#include <iostream>
#include <thread>
#include <vector>
#include <semaphore.h>

using namespace std;

int variableCompartida = 0;
sem_t semaforo;

// Función que ejecutará cada hilo
void incrementar(int idHilo) {

    for(int i = 0; i < 1000; i++) {

        // Espera acceso al recurso compartido
        sem_wait(&semaforo);

        // Sección crítica
        variableCompartida++;

        // Liberar acceso
        sem_post(&semaforo);
    }

    cout << "Hilo " << idHilo
         << " finalizo." << endl;
}

int main() {

    vector<thread> hilos;

    // Inicializar semáforo (1 = exclusión mutua)
    sem_init(&semaforo, 0, 1);

    // Crear 5 hilos
    for(int i = 0; i < 5; i++) {
        hilos.push_back(thread(incrementar, i + 1));
    }

    // Esperar a todos los hilos
    for(auto &hilo : hilos) {
        hilo.join();
    }

    // Mostrar resultado final
    cout << endl;
    cout << "Valor final de la variable compartida: "
         << variableCompartida
         << endl;

    sem_destroy(&semaforo);

    return 0;
}
