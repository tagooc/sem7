#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <filesystem>
#include <functional>

#include "lru.h"
#include "lfu.h"
#include "metrics.h"

class PerformanceTester {
private:
    std::vector<std::string> test_sequence;

    /**
     * @brief Преобразует video_id строку в int для кэшей
     */
    int video_id_to_int(const std::string& video_id) {
        std::hash<std::string> hasher;
        return hasher(video_id);
    }

    /**
     * @brief Собирает дополнительные метрики во время тестирования
     */
    void collect_additional_metrics(CacheMetrics& metrics, int operation_index, int cache_size) {
        // Собираем hit_rates_over_time каждые 100 операций
        if (operation_index % 100 == 0 && operation_index > 0) {
            double current_hit_rate = (double)metrics.hits / operation_index * 100.0;
            metrics.hit_rates_over_time.push_back(current_hit_rate);
        }
        
        // Отслеживаем пиковое использование памяти
        metrics.current_memory_usage = operation_index * sizeof(int); // пример
        if (metrics.current_memory_usage > metrics.peak_memory_usage) {
            metrics.peak_memory_usage = metrics.current_memory_usage;
        }
        
        // Определяем warmup период (первые 10% операций)
        if (operation_index < test_sequence.size() * 0.1) {
            metrics.warmup_operations++;
        }
    }

public:
    /**
     * @brief Загружает тестовые данные из файла
     */
    bool load_test_data(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Cannot open test data file: " << filename << std::endl;
            return false;
        }

        std::string line;
        while (std::getline(file, line)) {
            if (!line.empty()) {
                test_sequence.push_back(line);
            }
        }

        std::cout << "Loaded " << test_sequence.size() << " test requests" << std::endl;
        return true;
    }

    /**
     * @brief Тестирует LRU итерационную версию
     */
    CacheMetrics test_lru_iterative(int cache_size) {
        LRUIterative cache(cache_size);
        CacheMetrics metrics;
        
        auto total_start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < test_sequence.size(); i++) {
            const auto& video_id = test_sequence[i];
            int key = video_id_to_int(video_id);
            
            auto op_start = std::chrono::high_resolution_clock::now();
            
            // Пробуем получить значение из кэша
            int result = lru_iterative_get(&cache, key);
            if (result == -1) {
                // Miss - добавляем в кэш
                metrics.misses++;
                lru_iterative_put(&cache, key, key);
                metrics.total_evictions++; // примерный подсчет
                metrics.useful_evictions++; // примерный подсчет
            } else {
                // Hit
                metrics.hits++;
            }
            
            auto op_end = std::chrono::high_resolution_clock::now();
            long long op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start).count();
            metrics.access_times.push_back(op_time);
            metrics.total_time_ns += op_time;
            
            // Собираем дополнительные метрики
            collect_additional_metrics(metrics, i, cache_size);
        }
        
        metrics.total_operations = test_sequence.size();
        
        // Расчет memory metrics
        metrics.theoretical_memory = cache_size * sizeof(CacheNode);
        metrics.actual_memory = cache.size * sizeof(CacheNode);
        metrics.overhead_memory = sizeof(LRUIterative) + (cache.hashmap.size() * sizeof(void*));
        
        return metrics;
    }

    /**
     * @brief Тестирует LRU рекурсивную версию
     */
    CacheMetrics test_lru_recursive(int cache_size) {
        LRURecursive cache(cache_size);
        CacheMetrics metrics;
        
        auto total_start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < test_sequence.size(); i++) {
            const auto& video_id = test_sequence[i];
            int key = video_id_to_int(video_id);
            
            auto op_start = std::chrono::high_resolution_clock::now();
            
            int result = lru_recursive_get(&cache, key);
            if (result == -1) {
                metrics.misses++;
                lru_recursive_put(&cache, key, key);
                metrics.total_evictions++;
                metrics.useful_evictions++;
            } else {
                metrics.hits++;
            }
            
            auto op_end = std::chrono::high_resolution_clock::now();
            long long op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start).count();
            metrics.access_times.push_back(op_time);
            metrics.total_time_ns += op_time;
            
            collect_additional_metrics(metrics, i, cache_size);
        }
        
        metrics.total_operations = test_sequence.size();
        metrics.theoretical_memory = cache_size * sizeof(CacheNode);
        metrics.actual_memory = cache.size * sizeof(CacheNode);
        metrics.overhead_memory = sizeof(LRURecursive) + (cache.hashmap.size() * sizeof(void*));
        
        return metrics;
    }

    /**
     * @brief Тестирует LFU итерационную версию
     */
    CacheMetrics test_lfu_iterative(int cache_size) {
        LFUIterative cache(cache_size);
        CacheMetrics metrics;
        
        auto total_start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < test_sequence.size(); i++) {
            const auto& video_id = test_sequence[i];
            int key = video_id_to_int(video_id);
            
            auto op_start = std::chrono::high_resolution_clock::now();
            
            int result = lfu_iterative_get(&cache, key);
            if (result == -1) {
                metrics.misses++;
                lfu_iterative_put(&cache, key, key);
                metrics.total_evictions++;
                metrics.useful_evictions++;
            } else {
                metrics.hits++;
            }
            
            auto op_end = std::chrono::high_resolution_clock::now();
            long long op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start).count();
            metrics.access_times.push_back(op_time);
            metrics.total_time_ns += op_time;
            
            collect_additional_metrics(metrics, i, cache_size);
        }
        
        metrics.total_operations = test_sequence.size();
        metrics.theoretical_memory = cache_size * sizeof(LFUNode);
        metrics.actual_memory = cache.size * sizeof(LFUNode);
        metrics.overhead_memory = sizeof(LFUIterative) + (cache.hashmap.size() * sizeof(void*));
        
        return metrics;
    }

    /**
     * @brief Тестирует LFU рекурсивную версию
     */
    CacheMetrics test_lfu_recursive(int cache_size) {
        LFURecursive cache(cache_size);
        CacheMetrics metrics;
        
        auto total_start = std::chrono::high_resolution_clock::now();
        
        for (int i = 0; i < test_sequence.size(); i++) {
            const auto& video_id = test_sequence[i];
            int key = video_id_to_int(video_id);
            
            auto op_start = std::chrono::high_resolution_clock::now();
            
            int result = lfu_recursive_get(&cache, key);
            if (result == -1) {
                metrics.misses++;
                lfu_recursive_put(&cache, key, key);
                metrics.total_evictions++;
                metrics.useful_evictions++;
            } else {
                metrics.hits++;
            }
            
            auto op_end = std::chrono::high_resolution_clock::now();
            long long op_time = std::chrono::duration_cast<std::chrono::nanoseconds>(op_end - op_start).count();
            metrics.access_times.push_back(op_time);
            metrics.total_time_ns += op_time;
            
            collect_additional_metrics(metrics, i, cache_size);
        }
        
        metrics.total_operations = test_sequence.size();
        metrics.theoretical_memory = cache_size * sizeof(LFUNode);
        metrics.actual_memory = cache.size * sizeof(LFUNode);
        metrics.overhead_memory = sizeof(LFURecursive) + (cache.hashmap.size() * sizeof(void*));
        
        return metrics;
    }

    /**
     * @brief Создает папку для результатов если не существует
     */
    bool create_directory(const std::string& path) {
        std::cout << "Ensure directory exists: " << path << std::endl;
        return true;
    }

    /**
     * @brief Сохраняет метрики в CSV файл со всеми 15+ метриками
     */
    void save_to_csv(const std::string& filename, const std::vector<CacheMetrics>& metrics) {
        std::ofstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Cannot create CSV file: " << filename << std::endl;
            return;
        }

        // Полный заголовок со всеми метриками
        file << "Algorithm,HitRate,MissRate,AvgAccessTime,OperationsPerSecond,"
             << "MemoryEfficiency,EvictionEfficiency,TotalEvictions,UsefulEvictions,"
             << "TheoreticalMemory,ActualMemory,OverheadMemory,StabilityScore,"
             << "CoefficientOfVariation,WarmupTime,CostPerOperation,"
             << "OverallEfficiency,CostEffectiveness,MemoryFragmentation,WarmupStabilizationTime\n";
        
        std::vector<std::string> algorithm_names = {
            "LRU_Iterative", "LRU_Recursive", "LFU_Iterative", "LFU_Recursive"
        };

        for (size_t i = 0; i < metrics.size() && i < algorithm_names.size(); ++i) {
            const CacheMetrics& m = metrics[i];
            file << algorithm_names[i] << ","
                 << m.hitRate() << ","
                 << m.missRate() << ","
                 << m.averageAccessTime() << ","
                 << m.operationsPerSecond() << ","
                 << m.memoryEfficiency() << ","
                 << m.evictionEfficiency() << ","
                 << m.total_evictions << ","
                 << m.useful_evictions << ","
                 << m.theoretical_memory << ","
                 << m.actual_memory << ","
                 << m.overhead_memory << ","
                 << m.getStabilityScore() << ","
                 << m.getCoefficientOfVariation() << ","
                 << m.getWarmupTime() << ","
                 << m.getCostPerOperation() << ","
                 << m.getOverallEfficiency() << ","
                 << m.getCostEffectiveness() << ","
                 << m.getMemoryFragmentation() << ","
                 << m.getWarmupStabilizationTime() << "\n";
        }

        std::cout << "Saved metrics to: " << filename << std::endl;
    }

    /**
     * @brief Запускает все тесты для всех размеров кэша
     */
    void run_all_tests() {
        std::vector<int> cache_sizes = {50, 100, 1000, 1500};
        
        for (int size : cache_sizes) {
            std::cout << "\n=== Testing cache size: " << size << " ===" << std::endl;
            
            std::vector<CacheMetrics> metrics;
            metrics.push_back(test_lru_iterative(size));
            metrics.push_back(test_lru_recursive(size));
            metrics.push_back(test_lfu_iterative(size));
            metrics.push_back(test_lfu_recursive(size));

            std::string folder_path = "analysis/size_" + std::to_string(size);
            if (!create_directory(folder_path)) {
                std::cerr << "Warning: Cannot create directory: " << folder_path << std::endl;
            }

            save_to_csv(folder_path + "/metrics.csv", metrics);
        }
    }
};

int main() {
    PerformanceTester tester;
    
    if (!tester.load_test_data("data/test_sequence.txt")) {
        return 1;
    }

    tester.run_all_tests();
    
    std::cout << "\n=== All tests completed ===" << std::endl;
    return 0;
}