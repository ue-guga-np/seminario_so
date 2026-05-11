#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <semaphore>
#include <atomic>
#include <chrono>

const int NUM_THREADS = 10;
const int ITERACOES = 1000000;

// 1. MUTEX
std::mutex mtx;
long long contador_mutex = 0;

void worker_mutex() {
    for (int i = 0; i < ITERACOES; ++i) {
        std::lock_guard<std::mutex> lock(mtx);
        contador_mutex++;
    }
}

// 2. SEMÁFORO (Binário)
std::counting_semaphore<1> sem(1);
long long contador_sem = 0;

void worker_semaphore() {
    for (int i = 0; i < ITERACOES; ++i) {
        sem.acquire();
        contador_sem++;
        sem.release();
    }
}

// 3. LOCK-FREE
std::atomic<long long> contador_lockfree(0);

void worker_lockfree() {
    for (int i = 0; i < ITERACOES; ++i) {
        // fetch_add é executado diretamente no hardware do processador,
        // sem pedir para o SO bloquear a thread (True Lock-Free).
        contador_lockfree.fetch_add(1, std::memory_order_relaxed);
    }
}

// FUNÇÃO DE BENCHMARK
template <typename Func>
double rodar_benchmark(Func f, std::string nome) {
    auto start = std::chrono::high_resolution_clock::now();
    
    std::vector<std::thread> threads;
    for (int i = 0; i < NUM_THREADS; ++i) {
        threads.push_back(std::thread(f));
    }
    
    for (auto& t : threads) {
        t.join();
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> diff = end - start;
    
    std::cout << nome << " -> Tempo de execucao (segundos): " << diff.count() << "\n";
    return diff.count();
}

int main() {
    std::cout << "Iniciando benchmarks com " << NUM_THREADS << " threads e " 
              << ITERACOES << " iteracoes por thread...\n";
    std::cout << "Total de incrementos esperados por teste: " << (NUM_THREADS * ITERACOES) << "\n\n";

    rodar_benchmark(worker_mutex, "Mutex");
    rodar_benchmark(worker_semaphore, "Semaforo");
    rodar_benchmark(worker_lockfree, "Lock-Free");

    return 0;
}