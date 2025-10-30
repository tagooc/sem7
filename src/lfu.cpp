#include "lfu.h"
#include <iostream>

/**
 * @brief Конструктор LFU итерационной версии
 */
LFUIterative::LFUIterative(int cap) : min_frequency(1) {
    capacity = cap;
    size = 0;
}

/**
 * @brief Итерационная версия получения значения из LFU кэша
 */
int lfu_iterative_get(LFUIterative* cache, int key) {
    if (cache->hashmap.find(key) == cache->hashmap.end()) {
        return -1;
    }
    
    LFUNode* node = static_cast<LFUNode*>(cache->hashmap[key]);
    lfu_update_frequency(cache, node);
    return node->value;
}

/**
 * @brief Обновляет частоту использования узла в LFU кэше
 */
void lfu_update_frequency(LFUIterative* cache, LFUNode* node) {
    int old_freq = node->frequency;
    cache->freq_map[old_freq].remove(node);
    
    if (cache->freq_map[old_freq].empty()) {
        cache->freq_map.erase(old_freq);
        if (old_freq == cache->min_frequency) {
            cache->min_frequency++;
        }
    }
    
    node->frequency++;
    cache->freq_map[node->frequency].push_back(node);
}

/**
 * @brief Итерационная версия добавления значения в LFU кэш
 */
void lfu_iterative_put(LFUIterative* cache, int key, int value) {
    if (cache->capacity == 0) return;

    if (cache->hashmap.find(key) != cache->hashmap.end()) {
        LFUNode* node = static_cast<LFUNode*>(cache->hashmap[key]);
        node->value = value;
        lfu_update_frequency(cache, node);
    } else {
        if (cache->size >= cache->capacity) {
            auto& min_freq_list = cache->freq_map[cache->min_frequency];
            LFUNode* node_to_remove = min_freq_list.front();
            min_freq_list.pop_front();
            cache->hashmap.erase(node_to_remove->key);
            delete node_to_remove;
            cache->size--;

            if (min_freq_list.empty()) {
                cache->freq_map.erase(cache->min_frequency);
            }
        }

        LFUNode* newNode = new LFUNode(key, value);
        cache->hashmap[key] = newNode;
        cache->freq_map[1].push_back(newNode);
        cache->min_frequency = 1;
        cache->size++;
    }
}

//------------------------------------------------------------------------------------------------------------------------

/**
 * @brief Конструктор LFU рекурсивной версии
 */
LFURecursive::LFURecursive(int cap) : min_frequency(1) {
    capacity = cap;
    size = 0;
}

/**
 * @brief Рекурсивная версия получения значения из LFU кэша
 */
int lfu_recursive_get(LFURecursive* cache, int key) {
    if (cache->hashmap.find(key) == cache->hashmap.end()) {
        return -1;
    }
    
    LFUNode* node = static_cast<LFUNode*>(cache->hashmap[key]);
    lfu_recursive_update_frequency(cache, node, node->frequency);
    return node->value;
}

/**
 * @brief Рекурсивно обновляет частоту использования узла
 */
void lfu_recursive_update_frequency(LFURecursive* cache, LFUNode* node, int old_freq) {
    auto& old_list = cache->freq_map[old_freq];
    old_list.remove(node);
    
    if (old_list.empty()) {
        cache->freq_map.erase(old_freq);
        if (old_freq == cache->min_frequency) {
            cache->min_frequency = lfu_recursive_find_min_frequency(cache, old_freq + 1);
        }
    }
    
    node->frequency++;
    cache->freq_map[node->frequency].push_back(node);
}

/**
 * @brief Рекурсивно находит минимальную частоту в кэше
 */
int lfu_recursive_find_min_frequency(LFURecursive* cache, int current_freq) {
    if (cache->freq_map.find(current_freq) != cache->freq_map.end()) {
        return current_freq;
    }
    return lfu_recursive_find_min_frequency(cache, current_freq + 1);
}

/**
 * @brief Рекурсивная версия добавления значения в LFU кэш
 */
void lfu_recursive_put(LFURecursive* cache, int key, int value) {
    if (cache->capacity == 0) return;

    if (cache->hashmap.find(key) != cache->hashmap.end()) {
        LFUNode* node = static_cast<LFUNode*>(cache->hashmap[key]);
        node->value = value;
        lfu_recursive_update_frequency(cache, node, node->frequency);
    } else {
        if (cache->size >= cache->capacity) {
            lfu_recursive_evict(cache, cache->min_frequency);
        }

        LFUNode* newNode = new LFUNode(key, value);
        cache->hashmap[key] = newNode;
        cache->freq_map[1].push_back(newNode);
        cache->min_frequency = 1;
        cache->size++;
    }
}

/**
 * @brief Рекурсивно удаляет узел с минимальной частотой
 */
void lfu_recursive_evict(LFURecursive* cache, int freq) {
    if (cache->freq_map.find(freq) != cache->freq_map.end() && 
        !cache->freq_map[freq].empty()) {
        
        auto& min_freq_list = cache->freq_map[freq];
        LFUNode* node_to_remove = min_freq_list.front();
        min_freq_list.pop_front();
        cache->hashmap.erase(node_to_remove->key);
        delete node_to_remove;
        cache->size--;

        if (min_freq_list.empty()) {
            cache->freq_map.erase(freq);
        }
        return;
    }

    lfu_recursive_evict(cache, freq + 1);
}