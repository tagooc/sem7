#ifndef METRICS_H
#define METRICS_H

#include <chrono>
#include <vector>
#include <algorithm>
#include <cmath>
#include <string>

/**
 * @brief Метрики производительности кэша
 */
struct CacheMetrics {
    // Основные метрики
    long long hits = 0;
    long long misses = 0;
    long long total_operations = 0;
    long long total_time_ns = 0;
    long long total_evictions = 0;
    long long useful_evictions = 0;
    long long harmful_evictions = 0;
    
    // Метрики памяти
    size_t theoretical_memory = 0;
    size_t actual_memory = 0;
    size_t overhead_memory = 0;
    
    // Метрики стабильности и времени
    std::vector<double> hit_rates_over_time;
    std::vector<long long> access_times;
    long long warmup_operations = 0;
    long long peak_memory_usage = 0;
    long long current_memory_usage = 0;

    /**
     * @brief Процент попаданий
     */
    double hitRate() const {
        return total_operations > 0 ? (double)hits / total_operations * 100.0 : 0.0;
    }
    
    /**
     * @brief Процент промахов
     */
    double missRate() const {
        return total_operations > 0 ? (double)misses / total_operations * 100.0 : 0.0;
    }
    
    /**
     * @brief Среднее время доступа в наносекундах
     */
    double averageAccessTime() const {
        return total_operations > 0 ? (double)total_time_ns / total_operations : 0.0;
    }
    
    /**
     * @brief Операций в секунду
     */
    double operationsPerSecond() const {
        double total_seconds = total_time_ns / 1e9;
        return total_seconds > 0 ? total_operations / total_seconds : 0.0;
    }
    
    /**
     * @brief Эффективность вытеснения
     */
    double evictionEfficiency() const {
        return total_evictions > 0 ? (double)useful_evictions / total_evictions * 100.0 : 0.0;
    }
    
    /**
     * @brief Эффективность использования памяти
     */
    double memoryEfficiency() const {
        return theoretical_memory > 0 ? (double)actual_memory / theoretical_memory * 100.0 : 0.0;
    }
    
    /**
     * @brief Процент служебной памяти
     */
    double overheadPercentage() const {
        return actual_memory > 0 ? (double)overhead_memory / actual_memory * 100.0 : 0.0;
    }

    /**
     * @brief Время прогрева кэша (% операций)
     */
    double getWarmupTime() const {
        return warmup_operations > 0 ? (double)warmup_operations / total_operations * 100.0 : 0.0;
    }

    /**
     * @brief Стоимость операции (время в микросекундах)
     */
    double getCostPerOperation() const {
        return total_operations > 0 ? (double)total_time_ns / total_operations / 1000.0 : 0.0;
    }

    /**
     * @brief Оценка стабильности (чем выше - тем стабильнее)
     */
    double getStabilityScore() const {
        if (access_times.size() < 2) return 100.0;
        double mean = averageAccessTime();
        double sum_sq = 0.0;
        for (auto time : access_times) {
            sum_sq += (time - mean) * (time - mean);
        }
        double std_dev = std::sqrt(sum_sq / (access_times.size() - 1));
        return 100.0 / (1.0 + std_dev);
    }

    /**
     * @brief Коэффициент вариации (%)
     */
    double getCoefficientOfVariation() const {
        double mean = averageAccessTime();
        if (mean == 0) return 0.0;
        double std_dev = 0.0;
        if (access_times.size() >= 2) {
            double sum_sq = 0.0;
            for (auto time : access_times) {
                sum_sq += (time - mean) * (time - mean);
            }
            std_dev = std::sqrt(sum_sq / (access_times.size() - 1));
        }
        return (std_dev / mean) * 100.0;
    }

    /**
     * @brief Эффективность алгоритма (сводный балл)
     */
    double getOverallEfficiency() const {
        double hit_score = hitRate() / 100.0;
        double speed_score = 1.0 / (1.0 + averageAccessTime() / 1000.0);
        double memory_score = memoryEfficiency() / 100.0;
        double stability_score = getStabilityScore() / 100.0;
        
        return (hit_score * 0.4) + 
               (speed_score * 0.3) + 
               (memory_score * 0.2) + 
               (stability_score * 0.1);
    }

    /**
     * @brief Экономическая эффективность (условная)
     */
    double getCostEffectiveness() const {
        double performance = getOverallEfficiency();
        double cost = getCostPerOperation();
        return cost > 0 ? performance / cost : performance;
    }

    /**
     * @brief Фрагментация памяти (%)
     */
    double getMemoryFragmentation() const {
        return peak_memory_usage > 0 ? 
            (double)(peak_memory_usage - current_memory_usage) / peak_memory_usage * 100.0 : 0.0;
    }

    /**
     * @brief Время до стабилизации Hit Rate
     */
    int getWarmupStabilizationTime() const {
        if (hit_rates_over_time.size() < 2) return 0;
        for (int i = 1; i < hit_rates_over_time.size(); i++) {
            if (std::abs(hit_rates_over_time[i] - hit_rates_over_time[i-1]) < 1.0) {
                return i;
            }
        }
        return hit_rates_over_time.size();
    }
};

/**
 * @brief Метрики сравнения алгоритмов
 */
struct ComparisonMetrics {
    long long recursive_time = 0;
    long long iterative_time = 0;
    long long lru_time = 0;
    long long lfu_time = 0;
    
    /**
     * @brief Коэффициент ускорения рекурсивный/итерационный
     */
    double getRecursiveIterativeRatio() const {
        return iterative_time > 0 ? (double)recursive_time / iterative_time : 0.0;
    }
    
    /**
     * @brief Коэффициент ускорения LRU/LFU
     */
    double getLRULFURatio() const {
        return lfu_time > 0 ? (double)lru_time / lfu_time : 0.0;
    }

    /**
     * @brief Общая оценка эффективности рекурсии vs итерации
     */
    double getRecursiveEfficiencyScore() const {
        double ratio = getRecursiveIterativeRatio();
        return ratio > 1.0 ? 100.0 / ratio : 100.0 * ratio;
    }
};

#endif