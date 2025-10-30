#ifndef LFU_H
#define LFU_H

#include "cache_types.h"

// Узел для LFU с частотой использования
struct LFUNode : CacheNode {
    int frequency;
    LFUNode(int k, int v) : CacheNode(k, v), frequency(1) {}
};

struct LFUIterative {
    int capacity;
    int size;
    int min_frequency;
    std::unordered_map<int, LFUNode*> hashmap;
    std::unordered_map<int, std::list<LFUNode*>> freq_map;
    
    LFUIterative(int capacity);
};

struct LFURecursive {
    int capacity;
    int size;
    int min_frequency;
    std::unordered_map<int, LFUNode*> hashmap;
    std::unordered_map<int, std::list<LFUNode*>> freq_map;
    
    LFURecursive(int capacity);
};
// Итерационные функции LFU
void lfu_update_frequency(LFUIterative* cache, LFUNode* node);

// Итерационные функции
void lfu_iterative_put(LFUIterative* cache, int key, int value);
int lfu_iterative_get(LFUIterative* cache, int key);

// Рекурсивные функции
void lfu_recursive_put(LFURecursive* cache, int key, int value);
int lfu_recursive_get(LFURecursive* cache, int key);

// Рекурсивные функции LFU
void lfu_recursive_update_frequency(LFURecursive* cache, LFUNode* node, int old_freq);
int lfu_recursive_find_min_frequency(LFURecursive* cache, int current_freq);
void lfu_recursive_evict(LFURecursive* cache, int freq);

#endif