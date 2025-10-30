#ifndef LRU_HPP
#define LRU_HPP

#include "cache_types.h"

struct LRUIterative {
    int capacity;
    int size;
    CacheNode* head;
    CacheNode* tail;
    std::unordered_map<int, CacheNode*> hashmap;
    
    LRUIterative(int capacity);
};

struct LRURecursive {
    int capacity;  
    int size;
    CacheNode* head;
    CacheNode* tail;
    std::unordered_map<int, CacheNode*> hashmap;
    
    LRURecursive(int capacity);
};

// Итерационные функции
void lru_iterative_put(LRUIterative* cache, int key, int value);
int lru_iterative_get(LRUIterative* cache, int key);

// Рекурсивные функции
void lru_recursive_put(LRURecursive* cache, int key, int value);
int lru_recursive_get(LRURecursive* cache, int key);

// Рекурсивные функции
void lru_recursive_move_to_head(LRURecursive* cache, CacheNode* node, CacheNode* current);
void lru_remove_node_recursive(LRURecursive* cache, CacheNode* node, CacheNode* current);

// Вспомогательные функции
void lru_move_to_head(LRUIterative* cache, CacheNode* node);
void lru_remove_node(LRUIterative* cache, CacheNode* node);

#endif