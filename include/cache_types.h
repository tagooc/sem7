#ifndef CACHE_TYPES_HPP
#define CACHE_TYPES_HPP

#include <unordered_map>
#include <list>

// Базовый узел кэша
struct CacheNode {
    int key;
    int value;
    CacheNode* next;
    CacheNode* prev;
    
    CacheNode(int k, int v) : key(k), value(v), next(nullptr), prev(nullptr) {}
};

// Базовая структура кэша
struct CacheBase {
    int capacity;
    int size;
    std::unordered_map<int, CacheNode*> hashmap;
    
    CacheBase(int cap) : capacity(cap), size(0) {}
};

#endif