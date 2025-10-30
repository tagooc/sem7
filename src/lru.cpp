#include "lru.h"
#include <iostream>

// Конструктор LRU итерационного
LRUIterative::LRUIterative(int cap) : head(nullptr), tail(nullptr) {
    capacity = cap;
    size = 0;
}

// Конструктор LRU рекурсивной версии  
LRURecursive::LRURecursive(int cap) : head(nullptr), tail(nullptr) {
    capacity = cap;
    size = 0;
}

/**
 * @brief Итерационная версия получения значения из LRU кэша
 * @param cache Указатель на LRU кэш
 * @param key Ключ для поиска
 * @return Значение ключа или -1 если не найден
 */
int lru_iterative_get(LRUIterative* cache, int key) {
    if (cache->hashmap.find(key) == cache->hashmap.end()) {
        return -1; // not found
    }
    
    CacheNode* node = cache->hashmap[key];
    // Перемещаем узел в голову (самый новый)
    lru_move_to_head(cache, node);
    return node->value;
}

/**
 * @brief Перемещает узел в начало списка (делает его самым новым)
 * @param cache Указатель на LRU кэш
 * @param node Узел для перемещения
 */
void lru_move_to_head(LRUIterative* cache, CacheNode* node) {
    if (node == cache->head) return;
    
    // Удаляем узел из текущей позиции
    lru_remove_node(cache, node);
    
    // Вставляем в голову
    node->next = cache->head;
    node->prev = nullptr;
    
    if (cache->head != nullptr) {
        cache->head->prev = node;
    }
    cache->head = node;
    
    if (cache->tail == nullptr) {
        cache->tail = node;
    }
}

/**
 * @brief Итерационная версия добавления значения в LRU кэш
 * @param cache Указатель на LRU кэш
 * @param key Ключ для добавления
 * @param value Значение для добавления
 */
void lru_iterative_put(LRUIterative* cache, int key, int value) {
    if (cache->hashmap.find(key) != cache->hashmap.end()) {
        // Ключ уже существует - обновляем значение и перемещаем в голову
        CacheNode* node = cache->hashmap[key];
        node->value = value;
        lru_move_to_head(cache, node);
    } else {
        // Новый ключ
        CacheNode* newNode = new CacheNode(key, value);
        
        if (cache->size >= cache->capacity) {
            // Удаляем самый старый элемент (хвост)
            CacheNode* tailNode = cache->tail;
            cache->hashmap.erase(tailNode->key);
            lru_remove_node(cache, tailNode);
            delete tailNode;
            cache->size--;
        }
        
        // Добавляем новый элемент в голову
        cache->hashmap[key] = newNode;
        lru_move_to_head(cache, newNode);
        cache->size++;
    }
}

/**
 * @brief Удаляет узел из двусвязного списка
 * @param cache Указатель на LRU кэш
 * @param node Узел для удаления
 */
void lru_remove_node(LRUIterative* cache, CacheNode* node) {
    if (node->prev != nullptr) {
        node->prev->next = node->next;
    } else {
        cache->head = node->next;
    }
    
    if (node->next != nullptr) {
        node->next->prev = node->prev;
    } else {
        cache->tail = node->prev;
    }
}

//------------------------------------------------------------------------------------------------------------------------------------


/**
 * @brief Рекурсивно перемещает узел в начало списка
 * @param cache Указатель на LRU кэш
 * @param node Узел для перемещения
 * @param current Текущий узел при обходе списка
 */
void lru_recursive_move_to_head(LRURecursive* cache, CacheNode* node, CacheNode* current) {
    // Базовый случай - узел уже в голове
    if (node == cache->head) return;
    
    // Базовый случай - нашли узел для перемещения
    if (current == node) {
        // Сначала удаляем узел из текущей позиции
        if (node->prev) node->prev->next = node->next;
        if (node->next) node->next->prev = node->prev;
        
        // Обновляем хвост если нужно
        if (node == cache->tail) cache->tail = node->prev;
        
        // Вставляем в голову
        node->next = cache->head;
        node->prev = nullptr;
        if (cache->head) cache->head->prev = node;
        cache->head = node;
        if (!cache->tail) cache->tail = node;
        return;
    }
    
    // Рекурсивный случай - продолжаем поиск
    if (current && current->next) {
        lru_recursive_move_to_head(cache, node, current->next);
    }
}

/**
 * @brief Рекурсивная версия получения значения из LRU кэша
 * @param cache Указатель на LRU кэш
 * @param key Ключ для поиска
 * @return Значение ключа или -1 если не найден
 */
int lru_recursive_get(LRURecursive* cache, int key) {
    if (cache->hashmap.find(key) == cache->hashmap.end()) {
        return -1;
    }
    
    CacheNode* node = cache->hashmap[key];
    lru_recursive_move_to_head(cache, node, cache->head);
    return node->value;
}

/**
 * @brief Рекурсивная версия добавления значения в LRU кэш
 * @param cache Указатель на LRU кэш
 * @param key Ключ для добавления
 * @param value Значение для добавления
 */
void lru_recursive_put(LRURecursive* cache, int key, int value) {
    if (cache->hashmap.find(key) != cache->hashmap.end()) {
        CacheNode* node = cache->hashmap[key];
        node->value = value;
        lru_recursive_move_to_head(cache, node, cache->head);
    } else {
        CacheNode* newNode = new CacheNode(key, value);
        
        if (cache->size >= cache->capacity) {
            // Удаляем хвостовой элемент
            CacheNode* tailToRemove = cache->tail;
            cache->hashmap.erase(tailToRemove->key);
            
            // Удаляем узел из списка
            if (tailToRemove->prev) tailToRemove->prev->next = nullptr;
            cache->tail = tailToRemove->prev;
            if (cache->tail == nullptr) cache->head = nullptr;
            
            delete tailToRemove;
            cache->size--;
        }
        
        cache->hashmap[key] = newNode;
        
        // Вставляем в голову
        newNode->next = cache->head;
        newNode->prev = nullptr;
        if (cache->head) cache->head->prev = newNode;
        cache->head = newNode;
        if (!cache->tail) cache->tail = newNode;
        cache->size++;
    }
}