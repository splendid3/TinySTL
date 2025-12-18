#pragma once
#define ALIGN 8
#define ALLOC_SIZE_MAX 128
#define ALLOC_NUM 16

#include <cstdlib>


template<int inst>
class simple_alloc {
    typedef unsigned long size_t;
private:
    static size_t ROUND_UP(size_t byte) {  
        return ((byte + ALIGN - 1) & ~(ALIGN - 1));
    }

    struct obj {  
        obj* free_list_link;
        char data[1];
    };

    static obj* volatile free_list[ALLOC_NUM];
    static size_t INDEX(size_t byte) {
        return (ROUND_UP(byte) / ALIGN - 1);
    }

    static void* refill(size_t n);
    static char* chunk_alloc(size_t size, size_t& nobjs);

    static char* start;
    static char* end;
    static size_t heap_size;

public:
    static void* allocate(size_t n);
    static void deallocate(void* p, size_t n);
    static void* reallocate(void* p, size_t old_sz, size_t new_sz);

};

template<int inst> 
char* simple_alloc<inst>::start = 0;

template<int inst>
char* simple_alloc<inst>::end = 0;

template<int inst>
typename simple_alloc<inst>::size_t simple_alloc<inst>::heap_size = 0;  

template<int inst>
typename simple_alloc<inst>::obj* volatile
simple_alloc<inst>::free_list[ALLOC_NUM] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0 };

template<int inst>
void* simple_alloc<inst>::allocate(size_t n) {
    if (n > (size_t)ALLOC_SIZE_MAX) {
        return malloc(n);
    }
    obj* volatile* my_free_list;
    obj* result;
    my_free_list = free_list + INDEX(n);
    result = *my_free_list;
    if (result == 0) {
        void* r = refill(ROUND_UP(n));
        return r;
    }
    *my_free_list = result->free_list_link;
    return result;
}

template<int inst>
void simple_alloc<inst>::deallocate(void* p, size_t n) {
    if (p == 0 || n == 0) {
        return;
    }
    if (n > (size_t)ALLOC_SIZE_MAX) {
        free(p);
        return;
    }
    obj* q = (obj*)p;
    obj* volatile* my_free_list;
    my_free_list = free_list + INDEX(n);

    q->free_list_link = *my_free_list;
    *my_free_list = q;
}


template<int inst>
void* simple_alloc<inst>::refill(size_t n) {
    size_t nobjs = 20;
    char* chunk = chunk_alloc(n, nobjs);
    obj* volatile* my_free_list;
    obj* result, *current_obj, *next_obj;

    if (nobjs == 1) {
        return chunk;
    }

    my_free_list = free_list + INDEX(n);
    result = (obj*)chunk;
    *my_free_list = current_obj=(obj*)(chunk+n);
    for (int i = 1;;++i) {
        next_obj = (obj*)((char*)current_obj + n);
        if (nobjs - 1 == i) {
            current_obj->free_list_link = 0;
            break;
        }
        else {
            current_obj->free_list_link = next_obj;
            current_obj = next_obj;
        }
    }
    return result;
}

template<int inst>
char* simple_alloc<inst>::chunk_alloc(size_t size, size_t& nobjs) {
    char* result;
    size_t bytes_total = size * nobjs;
    size_t bytes_left = end - start;

    if (bytes_left > bytes_total) {
        result = start;
        start += bytes_total;
        return result;
    }
    else if (bytes_left >= size) {
        nobjs = bytes_left / size;
        bytes_total = nobjs * size;
        result = start;
        start += bytes_total;
        return result;
    }
    else {
        size_t bytes_get = 2 * bytes_total + ROUND_UP(heap_size >> 4);
        if (bytes_left > 0) {
            obj* volatile* my_free_list = free_list + INDEX(bytes_left);
            ((obj*)start)->free_list_link = *my_free_list;
            *my_free_list = (obj*)start;
        }
        start = (char*)malloc(bytes_get);
        if (start == 0) {
            size_t i;
            obj* volatile* my_free_list, * p;
            for (i = size;i < ALLOC_SIZE_MAX;i += ALIGN) {  
                my_free_list = free_list + INDEX(i);
                p = *my_free_list;
                if (p != 0) {
                    *my_free_list = (*my_free_list)->free_list_link;
                    start = (char*)p;
                    end = start + i;
                    return (chunk_alloc(size, nobjs));    
                }
            }
            end = 0;
            start = (char*)malloc(bytes_get);
        }
        heap_size += bytes_get;  
        end = start + bytes_get;
        return (chunk_alloc(size, nobjs));
    }
};

