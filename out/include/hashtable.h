/**
 * @file hashtable.h
 * @brief 哈希表实现 - 使用开链法(separate chaining)解决哈希冲突
 * 
 * 哈希表结构示意图：
 *   buckets[0] -> node -> node -> nullptr
 *   buckets[1] -> nullptr
 *   buckets[2] -> node -> nullptr
 *   ...
 *   buckets[n] -> node -> node -> node -> nullptr
 * 
 * 每个 bucket 是一个链表的头指针，相同哈希值的元素串成链表
 */

#include "vector.h"
#include <iostream>
#include "alloc.h"

/**
 * @brief 哈希表使用的素数列表
 * 
 * 为什么用素数作为桶的数量？
 * - 素数可以减少哈希冲突，因为 hash % prime 的分布更均匀
 * - 如果桶数量是合数，某些哈希值模式会导致聚集
 * - 例如：如果桶数=100，所有末尾为00的数都会落在同一个桶
 * 
 * 增长策略：大约每次翻倍，确保 rehash 不会太频繁
 */
static const unsigned long __stl_prime_list[28] = {
    53, 97, 193, 389, 769,
    1543, 3079, 6151, 12289, 24593,
    49157, 98317, 196613, 393241, 786433,
    1572869, 3145739, 6291469, 12582917, 25165843,
    50331653, 100663319, 201326611, 402653189, 805306457,
    1610612741, 3221225473ul, 4294967291ul};

/**
 * @brief 获取大于等于 n 的最小素数
 * @param n 期望的最小桶数量
 * @return 素数列表中第一个 >= n 的素数
 * 
 * 用于确定哈希表的桶数量，保证桶数量总是素数
 */
static inline unsigned long next_prime(unsigned long n)
{
    const unsigned long *first = __stl_prime_list;
    const unsigned long *last = __stl_prime_list + 28;
    const unsigned long *pos = first;
    while (pos < last)
    {
        unsigned long prime = *pos;
        if (prime >= n)
            return prime;
        ++pos;
    }
    return *(last - 1);  // 超出范围则返回最大素数
}

/**
 * @brief 默认哈希函数对象
 * @tparam T 键类型（必须能转换为 size_t）
 * 
 * 对于自定义类型，需要特化此模板或提供自定义哈希函数
 * 例如：对于 std::string，标准库有专门的 std::hash<std::string>
 */
template <class T>
struct hash
{
    size_t operator()(const T &key) const
    {
        return static_cast<size_t>(key);
    }
};

/**
 * @brief 默认相等比较函数对象
 * @tparam T 键类型（必须支持 == 运算符）
 * 
 * 用于判断两个键是否相等，处理哈希冲突时需要精确比较
 */
template <class T>
struct equal
{
    bool operator()(const T &key1, const T &key2) const
    {
        return key1 == key2;
    }
}; 

/**
 * @brief 恒等函数对象 - 从 Value 中提取 Key
 * @tparam T 值类型
 * 
 * 用途：
 * - 对于 unordered_set：Key == Value，直接返回自身
 * - 对于 unordered_map：需要从 pair<Key,Value> 中提取 Key
 *   此时应该用 select1st 而不是 identity
 */
template <class T>
struct identity
{
    const int &operator()(const T &key) const
    {
        return key;
    }
};

/**
 * @brief 哈希表节点结构
 * @tparam Value 存储的值类型
 * 
 * 内存布局：
 *   +--------+------------------+
 *   |  next  |       val        |
 *   | 8字节  |  sizeof(Value)   |
 *   +--------+------------------+
 * 
 * 使用单向链表处理哈希冲突（开链法）
 */
template <class Value>
struct hash_node
{
    hash_node *next;  // 指向同一个桶中的下一个节点
    Value val;        // 存储的实际值
};

/**
 * @brief 哈希表前向声明
 * 
 * 模板参数说明：
 * @tparam Value     存储的值类型
 * @tparam Key       键类型（用于查找）
 * @tparam HashFun   哈希函数对象类型，将 Key 映射到 size_t
 * @tparam EqualFun  相等比较函数对象类型
 * @tparam value_to_key  从 Value 提取 Key 的函数对象类型
 * @tparam Alloc     内存分配器类型
 * 
 * 注意：默认参数只能在第一次声明时指定
 */
template <class Value, class Key, class HashFun = hash<Value>, class EqualFun = equal<Key>, class value_to_key = identity<Value>, class Alloc = simple_alloc<0>>
class hashtable;

// 迭代器前向声明
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
struct hashtable_iterator;

/**
 * @brief 哈希表迭代器
 * 
 * 迭代器类型：前向迭代器（Forward Iterator）
 * - 支持 ++，不支持 --
 * - 支持 == 和 !=
 * - 支持 * 解引用
 * 
 * 遍历顺序：
 * 1. 先遍历当前节点所在链表
 * 2. 链表遍历完后，跳到下一个非空桶
 * 3. 直到所有桶都遍历完
 * 
 * 注意：哈希表的遍历顺序与插入顺序无关！
 */
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
struct hashtable_iterator
{
    // ========== 类型别名 ==========
    typedef hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc> _hashtable;
    typedef hashtable_iterator<Value, Key, HashFun, EqualFun, value_to_key, Alloc> _iterator;
    typedef hash_node<Value> _node;
    
    // 标准迭代器类型定义（用于 iterator_traits）
    typedef Value value_type;
    typedef ptrdiff_t difference_type;
    typedef size_t size_type;
    typedef Value &reference;
    typedef Value *pointer;

    // ========== 成员变量 ==========
    _node *_cur;           // 当前指向的节点
    _hashtable *cur_table; // 指向所属的哈希表（用于跨桶遍历）

    // ========== 构造函数 ==========
    hashtable_iterator(_node *_n, _hashtable *_tab) : _cur(_n), cur_table(_tab) {}
    hashtable_iterator() = default;

    // ========== 迭代器操作 ==========
    
    /** @brief 解引用，返回节点中存储的值 */
    reference operator*()
    {
        return _cur->val;
    }
    
    /** @brief 前置递增 */
    _iterator &operator++();
    
    /** @brief 后置递增 */
    _iterator operator++(int);
    
    /** @brief 相等比较 - 只需比较节点指针 */
    bool operator==(const _iterator &other) const
    {
        return _cur == other._cur;
    }
    
    bool operator!=(const _iterator &other) const
    {
        return !(*this == other);
    }
};

/**
 * @brief 前置递增运算符实现
 * 
 * 遍历策略：
 * 1. 首先尝试移动到当前链表的下一个节点
 * 2. 如果链表结束（next == nullptr），则查找下一个非空桶
 * 3. 如果所有桶都遍历完，_cur 变为 nullptr（等于 end()）
 */
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
hashtable_iterator<Value, Key, HashFun, EqualFun, value_to_key, Alloc> &
hashtable_iterator<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::operator++()
{
    const _node *old = _cur;
    _cur = _cur->next;  // 尝试移动到链表下一个节点
    
    if (!_cur)  // 当前链表遍历完毕
    {
        // 计算当前节点所在的桶索引
        size_type buckets = cur_table->bkt_num_key(old->val);
        
        // 查找下一个非空桶
        while (!_cur && ++buckets < cur_table->buckets.size())
        {
            _cur = cur_table->buckets[buckets];
        }
    }
    return *this;
}

/**
 * @brief 后置递增运算符实现
 * @return 递增前的迭代器副本
 * 
 * 注意：后置递增需要返回值，所以比前置递增多一次拷贝
 * 性能敏感场景应优先使用 ++it 而非 it++
 */
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
hashtable_iterator<Value, Key, HashFun, EqualFun, value_to_key, Alloc>
hashtable_iterator<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::operator++(int)
{
    _iterator old = *this;  // 保存当前状态
    ++*this;                // 调用前置递增
    return old;             // 返回原来的值
}

// 这个函数定义为友元主要是为了保持对称性以及方便隐式转换和适配更多的算法
// 写为成员函数回合局限，比如只允许==右边进行隐式转换，左边需要完全匹配
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
bool operator==(const hashtable<Val, Key, HF, EF, VTK, Alloc> &_ht1, const hashtable<Val, Key, HF, EF, VTK, Alloc> &_ht2);

template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
class hashtable
{
    template <class V, class K, class H, class E, class VK, class A>
    friend bool operator==(const hashtable<V, K, H, E, VK, A> &_ht1, const hashtable<V, K, H, E, VK, A> &_ht2);

    template <class V, class K, class H, class E, class VK, class A>
    friend struct hashtable_iterator;

public:
    typedef Key key_type;
    typedef Value value_type;
    typedef HashFun hasher;
    typedef EqualFun key_equal;
    typedef Alloc alloc_type;
    typedef value_to_key ExtractKey;

    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    typedef value_type *pointer;
    typedef const value_type *const_pointer;
    typedef value_type &reference;
    typedef const value_type &const_reference;

    typedef Alloc alloctor;

    hasher hash_function_ret() { return hash_function; } // 为啥要包装一层
    key_equal key_equal_ret() { return key_equal_function; }

private:
    typedef hash_node<value_type> _node;

public:
    // 节点的配置和回收
    _node *get_node();
    void put_node(_node *n);

private:
    size_type n;
    hasher hash_function;
    key_equal key_equal_function;
    ExtractKey extractkey;
    vector<_node *> buckets; // hash桶
    size_type elements_size;

public:
    typedef hashtable_iterator<Value, Key, HashFun, EqualFun, value_to_key, Alloc> iterator;

public:
    hashtable(size_type n, const HashFun &hf, const EqualFun &ef, const alloc_type &a = alloc_type())
        : hash_function(hf), key_equal_function(ef), elements_size(0)
    {
        init_buckets(n, a);
    }

    hashtable(const hashtable &_ht) : hash_function(_ht.hash_function), key_equal_function(_ht.key_equal_function), elements_size(_ht.elements_size)
    {
        copy_from(_ht);
    }

    // forward和move还没弄懂
    hashtable(hashtable &&other) noexcept
        : hash_function(std::move(other.hash_function)),
          key_equal_function(std::move(other.key_equal_function)),
          extractkey(std::move(other.extractkey)),
          buckets(std::move(other.buckets)),
          elements_size(other.elements_size)
    {
        other.elements_size = 0;
    }

    hashtable &operator=(const hashtable &_ht)
    {
        if (&_ht != this)
        {
            clear();
            hash_function = _ht.hash_function;
            key_equal_function = _ht.key_equal_function;
            elements_size = _ht.elements_size;
            copy_from(_ht);
        }
        return *this; // 这个return返回啥啊
    }

    ~hashtable() { clear(); }

    size_type size() const { return elements_size; }
    size_type max_size() const { return size_type(-1); }
    bool empty() const { return size() == 0; }

    iterator begin()
    {
        for (size_type i = 0; i < buckets.size(); ++i)
        {
            if (buckets[i])
            {
                return iterator(buckets[i], this);
            }
        }
        return end();
    }

    iterator end()
    {
        return iterator(0, this);
    }

    size_type bucket_count() const { return buckets.size(); }

    // 插入函数，扩展的话还可以写连续插入一段范围或插入迭代器所指示一段范围
    std::pair<iterator, bool> insert_unique(const value_type &_obj)
    {
        resize(elements_size + 1);
        return insert_unique_noresize(_obj);
    }
    iterator insert_equal(const value_type &_obj)
    {
        resize(elements_size + 1);
        return insert_equal_noresize(_obj);
    }

    std::pair<iterator, bool> insert_unique_noresize(const value_type &_obj);
    iterator insert_equal_noresize(const value_type &_obj);

    // 插入不相等的
    template <class... Arg>
    std::pair<iterator, bool> emplace(Arg &&...args);

    iterator find(const key_type &__key)
    {
        size_type n = bkt_num_key(__key);
        _node *first;
        for (first = buckets[n]; first && !key_equal_function(extractkey(first->val), __key); first = first->next)
        {
        }
        return iterator(first, this);
    }

    size_type count(const key_type &key) const
    {
        const size_type n = bkt_num_key(key);
        size_type ret = 0;
        for (_node *tmp = buckets[n]; tmp; tmp = tmp->next)
        {
            if (key_equal_function(extractkey(tmp->val), key))
            {
                ret++;
            }
        }
        return ret;
    }

    // 返回相等键值的区间
    std::pair<iterator, iterator> equal_range(const key_type &key);

    size_type erase(const key_type &key);
    void resize(size_type num);
    void clear();

private:
    void init_buckets(size_type, const alloc_type &alloctor);

    size_type bkt_num_key(const key_type &key) const
    {
        return bkt_num_key(key, buckets.size());
    }

    size_type bkt_num_key(const key_type &key, size_type n) const
    {
        return hash_function(key) % n;
    }

    size_type bkt_num_value(const value_type &obj) const
    {
        return bkt_num_key(extractkey(obj));
    }

    size_type bkt_num_value(const value_type &obj, size_type n) const
    {
        return bkt_num_key(extractkey(obj), n);
    }

    /**
     * @brief 创建新节点 - 分配、构造、异常安全
     * @param obj 要构造的值
     * @return 指向新节点的指针
     * 
     * 异常安全保证（基本保证）：
     * - 如果构造失败，会立即释放已分配的内存
     * - 不会泄漏资源
     * 
     * 步骤：
     * 1. 分配原始内存
     * 2. 初始化 next 指针
     * 3. 使用 placement new 在 val 位置原地构造
     * 4. 若异常则释放内存并重抛
     */
    _node *get_new_node(const value_type &obj)
    {
        _node *n = get_node();           // 分配原始内存
        n->next = nullptr;               // 初始化链表指针
        try
        {
            // placement new: 在指定地址构造对象
            new (&n->val) value_type(obj);  // 在 n->val 位置拷贝构造
        }
        catch (...)
        {
            put_node(n);                 // 异常时立即释放内存
            throw;                       // 重新抛出异常
        }
        return n;
    }
    
    /**
     * @brief 删除节点 - 析构、释放、异常安全
     * @param n 要删除的节点
     * 
     * 步骤：
     * 1. 调用析构函数释放值内部资源
     * 2. 释放节点本身占用的内存
     * 
     * 注意：
     * - 如果 Value 包含 std::string、vector 等资源，必须调用析构
     * - 否则会导致资源泄漏
     */
    void delete_node(_node *n)
    {
        n->val.~value_type();  // 调用析构函数释放 val 内部资源
        put_node(n);           // 释放节点内存
    }
    void copy_from(const hashtable &_ht);
};

template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
typename hashtable<Val, Key, HF, EF, VTK, Alloc>::_node *
hashtable<Val, Key, HF, EF, VTK, Alloc>::get_node()
{
    /**
     * @brief 分配原始内存 - 不构造对象
     * 
     * 返回指向未构造对象的内存指针
     * 调用者需要使用 placement new 进行构造
     */
    return (_node *)Alloc::allocate(sizeof(_node));
}

template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
void hashtable<Val, Key, HF, EF, VTK, Alloc>::put_node(_node *n)
{
    /**
     * @brief 释放内存 - 不调用析构
     * 
     * 前提条件：调用者需要先手动调用析构函数销毁对象
     * 否则对象内部资源会泄漏
     */
    Alloc::deallocate((void *)n, sizeof(_node));
}

/**
 * @brief 相等性比较运算符 - 定义为友元函数
 * 
 * 比较逻辑：
 * 1. 首先比较桶数量
 * 2. 如果相等，逐桶逐节点比较所有元素
 * 
 * 注意：
 * - 两个哈希表相等不要求元素存储位置相同，只需元素相同
 * - 对于相同的键值集合，即使桶数不同或排列不同也相等
 */
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
bool operator==(const hashtable<Val, Key, HF, EF, VTK, Alloc> &_ht1, const hashtable<Val, Key, HF, EF, VTK, Alloc> &_ht2)
{
    typedef typename hashtable<Val, Key, HF, EF, VTK, Alloc>::_node *node_ptr;
    
    // 快速判断：桶数量不同则不相等
    if (_ht1.buckets.size() != _ht2.buckets.size())
    {
        return false;
    }
    
    // 逐桶比较
    for (size_t i = 0; i < _ht2.buckets.size(); ++i)
    {
        node_ptr cur1 = _ht1.buckets[i];
        node_ptr cur2 = _ht2.buckets[i];
        
        // 比较该桶中的所有节点
        while (cur1 && cur2 && cur1->val == cur2->val)
        {
            cur1 = cur1->next;
            cur2 = cur2->next;
        }
        
        // 如果任一链表未完全遍历，说明元素数不同
        if (cur1 || cur2)
        {
            return false;
        }
    }
    return true;
}

/**
 * @brief 不存在则插入（内部版本）- 不触发 resize
 * 
 * 步骤：
 * 1. 计算元素应该放入的桶位置
 * 2. 遍历该桶中的链表检查是否存在相同 key
 * 3. 若存在，返回 (existing_iterator, false)
 * 4. 若不存在，创建新节点并插入链表头部，返回 (new_iterator, true)
 * 
 * @note 调用者需要在此之前调用 resize() 以维护负载因子
 */
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
std::pair<typename hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::iterator, bool>
hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::insert_unique_noresize(const value_type &_obj)
{
    const size_type n = bkt_num_value(_obj);  // 计算桶位置
    _node *first = buckets[n];                // 获取该桶的链表头
    
    // 检查该桶中是否已存在相同 key 的元素
    for (_node *cur = first; cur; cur = cur->next)
    {
        if (key_equal_function(extractkey(cur->val), extractkey(_obj)))
        {
            // 已存在，返回已有元素迭代器和 false
            return std::pair<iterator, bool>(iterator(cur, this), false);
        }
    }
    
    // 不存在，创建新节点
    _node *tmp = get_new_node(_obj);
    tmp->next = first;      // 新节点指向原来的链表头
    buckets[n] = tmp;       // 新节点成为链表头
    ++elements_size;        // 更新元素计数
    
    return std::pair<iterator, bool>(iterator(tmp, this), true);
}

/**
 * @brief 允许重复则插入（内部版本）- 不触发 resize
 * 
 * 与 insert_unique 的区别：
 * - 即使 key 重复也会插入新元素
 * - 如果找到相同 key，会插入到该节点之后
 * 
 * 步骤：
 * 1. 计算元素应该放入的桶位置
 * 2. 遍历该桶检查是否存在相同 key
 * 3. 若存在，新节点插入到该位置之后
 * 4. 若不存在，新节点成为链表头
 * 5. 返回指向新插入节点的迭代器
 */
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
typename hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::iterator
hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::insert_equal_noresize(const value_type &obj)
{
    const size_type n = bkt_num_value(obj);
    _node *first = buckets[n];
    
    // 查找是否存在相同 key 的节点
    for (_node *cur = first; cur; cur = cur->next)
    {
        if (key_equal_function(extractkey(cur->val), extractkey(obj)))
        {
            // 找到相同 key，插入到该位置之后
            _node *tmp = get_new_node(obj);
            tmp->next = cur->next;
            cur->next = tmp;
            ++elements_size;
            return iterator(tmp, this);
        }
    }
    
    // 未找到相同 key，插入为链表头
    _node *tmp = get_new_node(obj);
    tmp->next = first;
    buckets[n] = tmp;
    ++elements_size;
    return iterator(tmp, this);
}

/**
 * @brief 返回相等键值的迭代器范围
 * 
 * 返回 [first, last) 范围内的所有 key 相等的元素
 * 
 * 特殊情况：
 * - 范围可能跨越多个桶！
 * - last 指向第一个 key 不相等的节点
 * - 如果没找到，返回 (end(), end())
 * 
 * 步骤：
 * 1. 定位 key 对应的桶
 * 2. 在该桶中找到第一个匹配的节点（first）
 * 3. 从 first 之后继续查找第一个不匹配的节点（last）
 * 4. 如果该桶找完还没找到不匹配的，则在后续桶中查找
 */
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
typename std::pair<typename hashtable<Val, Key, HF, EF, VTK, Alloc>::iterator, typename hashtable<Val, Key, HF, EF, VTK, Alloc>::iterator>
hashtable<Val, Key, HF, EF, VTK, Alloc>::equal_range(const key_type &key)
{
    typedef std::pair<iterator, iterator> ret;
    const size_type n = bkt_num_key(key);

    // 在第 n 个桶中查找第一个相等的节点
    for (_node *first = buckets[n]; first; first = first->next)
    {
        if (key_equal_function(extractkey(first->val), key))
        {
            // 找到第一个相等的节点，继续查找末尾
            for (_node *last = first->next; last; last = last->next)
            {
                if (!key_equal_function(extractkey(last->val), key))
                {
                    // 在同一个桶内找到了末尾
                    return ret(iterator(first, this), iterator(last, this));
                }
            }
            
            // 在同一个桶内没找到末尾，查找下一个非空桶作为末尾
            for (size_type m = n + 1; m < buckets.size(); ++m)
            {
                if (buckets[m])
                {
                    return ret(iterator(first, this), iterator(buckets[m], this));
                }
            }
            
            // 后续所有桶都是空的，末尾就是 end()
            return ret(iterator(first, this), end());
        }
    }
    
    // 在第 n 个桶中完全没找到匹配的节点
    return ret(end(), end());
}

/**
 * @brief 删除所有指定键的元素
 * 
 * 返回被删除的元素个数
 * 对于 unordered_set，返回值为 0 或 1
 * 对于 unordered_map，同样为 0 或 1
 * 
 * 步骤：
 * 1. 定位 key 对应的桶
 * 2. 遍历该桶的链表
 * 3. 删除所有 key 相等的节点
 * 4. 更新元素计数
 * 
 * 时间复杂度：O(bucket_size)，平均 O(1)
 */
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
typename hashtable<Val, Key, HF, EF, VTK, Alloc>::size_type
hashtable<Val, Key, HF, EF, VTK, Alloc>::erase(const key_type &key)
{
    const size_type n = bkt_num_key(key);
    _node *first = buckets[n];
    size_type ret = 0;
    
    // 处理非链表头的节点
    if (first)
    {
        _node *_cur = first;
        _node *_next = first->next;
        
        while (_next)
        {
            // 如果后继节点的 key 匹配，删除它
            if (key_equal_function(extractkey(_next->val), key))
            {
                _cur->next = _next->next;
                delete_node(_next);
                _next = _cur->next;
                --elements_size;
                ret++;
            }
            else
            {
                _cur = _next;
                _next = _next->next;
            }
        }
    }
    
    // 处理链表头节点（特殊情况）
    if (first && key_equal_function(extractkey(first->val), key))
    {
        buckets[n] = first->next;
        delete_node(first);
        ++ret;
        --elements_size;
    }
    
    return ret;
}

/**
 * @brief 扩容和重新哈希
 * 
 * 当 elements_size 增加时，可能需要增加桶的数量以维持合理的负载因子
 * 
 * 负载因子 = elements_size / bucket_count
 * - 负载因子过高：哈希冲突增多，性能下降
 * - 需要 rehash 重新组织数据
 * 
 * 步骤：
 * 1. 如果 num > buckets.size()，计算新桶数（下一个素数）
 * 2. 创建新的桶数组
 * 3. 遍历旧桶，重新计算每个元素的新桶位置
 * 4. 将所有元素放入新桶
 * 5. 用新桶替换旧桶
 * 
 * 时间复杂度：O(n)，其中 n 是元素总数
 * 摊销时间复杂度：O(1) 均摊
 */
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
void hashtable<Val, Key, HF, EF, VTK, Alloc>::resize(size_type num)
{
    // 只有当需要更多桶时才 resize
    if (num > buckets.size())
    {
        // 计算新的桶数（下一个素数）
        size_type n = next_prime(num);
        
        // 创建新的桶数组
        vector<_node *> new_buckets(n, (_node *)0);
        
        // 重新哈希：遍历旧桶中的所有节点
        for (_node *cur : buckets)
        {
            while (cur)
            {
                _node *next = cur->next;
                
                // 使用新桶数重新计算该节点的桶位置
                size_type new_n = bkt_num_key(cur->val, n);
                
                // 将节点移到新桶（头插法）
                cur->next = new_buckets[new_n];
                new_buckets[new_n] = cur;
                
                cur = next;
            }
        }
        
        // 用新桶替换旧桶（旧桶自动释放）
        buckets.swap(new_buckets);
    }
}

/**
 * @brief 清空哈希表
 * 
 * 删除所有元素并释放所有资源
 * 
 * 步骤：
 * 1. 遍历每个桶
 * 2. 删除该桶中的每个节点
 * 3. 清空所有桶指针
 * 4. 重置元素计数器
 * 
 * 时间复杂度：O(n + m)，其中 n 是元素数，m 是桶数
 */
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
void hashtable<Val, Key, HF, EF, VTK, Alloc>::clear()
{
    // 遍历每个桶
    for (size_type i = 0; i < buckets.size(); ++i)
    {
        _node *cur = buckets[i];
        
        // 删除该桶中的所有节点
        while (cur)
        {
            _node *next = cur->next;
            delete_node(cur);  // 析构对象并释放内存
            cur = next;
        }
        
        buckets[i] = 0;  // 清空桶指针
    }
    
    elements_size = 0;  // 重置元素计数
}

/**
 * @brief 深拷贝哈希表（用于赋值和复制构造）
 * 
 * 将 _ht 中的所有节点完全复制到当前对象
 * 
 * 步骤：
 * 1. 清空当前对象
 * 2. 创建与源表相同大小的桶数组
 * 3. 遍历源表每个桶，逐个复制节点
 * 4. 构建新的链表结构
 * 
 * 时间复杂度：O(n)，其中 n 是元素数
 */
template <class Val, class Key, class HF, class EF, class VTK, class Alloc>
void hashtable<Val, Key, HF, EF, VTK, Alloc>::copy_from(const hashtable &_ht)
{
    // 先清空现有数据
    clear();
    
    // 创建与源表相同大小的桶数组
    buckets.resize(_ht.buckets.size(), (_node *)0);
    
    // 逐桶复制
    for (size_type i = 0; i < _ht.buckets.size(); ++i)
    {
        _node *cur = _ht.buckets[i];
        
        if (cur)
        {
            // 复制该桶中的第一个节点
            _node *copy = get_new_node(cur->val);
            buckets[i] = copy;
            _node *copy_cur = copy;
            cur = cur->next;
            
            // 依次复制该桶中的剩余节点
            while (cur)
            {
                copy_cur->next = get_new_node(cur->val);
                copy_cur = copy_cur->next;
                cur = cur->next;
            }
        }
    }
}

/**
 * @brief 初始化桶数组
 * 
 * @param n 期望的初始桶数（会向上取整到最近的素数）
 * @param alloctor 分配器对象
 */
template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
void hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::init_buckets(size_type n, const alloc_type &alloctor)
{
    // 获取大于等于 n 的最小素数
    size_type bucket_size = next_prime(n);
    
    // 创建桶数组，所有指针初始化为 nullptr
    buckets.resize(bucket_size, (_node *)0);
}

template <class Value, class Key, class HashFun, class EqualFun, class value_to_key, class Alloc>
template <class... Arg>
std::pair<typename hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::iterator, bool>
hashtable<Value, Key, HashFun, EqualFun, value_to_key, Alloc>::emplace(Arg &&...args)
{
    /**
     * @brief 原地构造并插入元素 - 完美转发、异常安全
     * 
     * 相比 insert_unique 的优势：
     * - 避免临时对象的构造和拷贝
     * - 直接在分配的内存位置构造
     * - 性能更高
     * 
     * 流程：
     * 1. 分配节点内存
     * 2. 原地构造对象（使用完美转发）
     * 3. 触发 resize（必要时 rehash）
     * 4. 检查是否重复
     * 5. 插入到哈希表
     */
    _node *new_node = get_node();
    // 在 new_node->val 位置原地构造对象
    // std::forward<Arg>(args)... 完美转发参数包，保留参数的左右值属性
    new (&new_node->val) value_type(std::forward<Arg>(args)...);
    
    // 根据新元素数触发 resize（可能 rehash）
    resize(elements_size + 1);
    
    // 计算新元素应该放入的桶
    size_type n = bkt_num_value(new_node->val);
    _node *first = buckets[n];
    
    // 检查该桶中是否已存在相同 key 的元素
    for (; first; first = first->next)
    {
        // 如果找到重复的 key，则返回已存在的元素，新节点被丢弃
        if (key_equal_function(extractkey(first->val), extractkey(new_node->val)))
        {
            new_node->val.~value_type();  // 析构未使用的新元素
            put_node(new_node);           // 释放节点内存
            return std::pair<iterator, bool>(iterator(first, this), false);
        }
    }
    
    // 不存在重复，正式插入到链表头部
    new_node->next = buckets[n];
    buckets[n] = new_node;
    ++elements_size;
    
    return std::pair<iterator, bool>(iterator(new_node, this), true);
}
