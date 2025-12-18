#include "hashtable.h"
#include <iostream>
#include <cassert>

using std::cout;
using std::endl;

// 使用默认模板参数的 int hashtable
using int_hashtable = hashtable<int, int>;

void print_table(const char* name, int_hashtable& ht) {
    cout << name << " [size=" << ht.size() << ", buckets=" << ht.bucket_count() << "]: ";
    for (auto it = ht.begin(); it != ht.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
}

// 测试构造函数
void test_constructors() {
    cout << "========== 测试构造函数 ==========" << endl;
    
    // 默认构造
    int_hashtable ht1(10, hash(), equal());
    cout << "ht1 构造完成: size=" << ht1.size() << ", empty=" << ht1.empty() << endl;
    
    // 插入一些数据后拷贝构造
    ht1.insert_unique(1);
    ht1.insert_unique(2);
    ht1.insert_unique(3);
    
    int_hashtable ht2(ht1);  // 拷贝构造
    print_table("ht2 (拷贝自 ht1)", ht2);
    
    // 赋值运算符
    int_hashtable ht3(5, hash(), equal());
    ht3 = ht1;
    print_table("ht3 (赋值自 ht1)", ht3);
    
    cout << endl;
}

// 测试 insert_unique
void test_insert_unique() {
    cout << "========== 测试 insert_unique ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    
    // 插入不重复元素
    auto r1 = ht.insert_unique(10);
    cout << "insert_unique(10): 成功=" << r1.second << ", 值=" << *r1.first << endl;
    
    auto r2 = ht.insert_unique(20);
    cout << "insert_unique(20): 成功=" << r2.second << ", 值=" << *r2.first << endl;
    
    // 插入重复元素
    auto r3 = ht.insert_unique(10);
    cout << "insert_unique(10) 重复: 成功=" << r3.second << ", 值=" << *r3.first << endl;
    
    print_table("ht", ht);
    cout << endl;
}

// 测试 insert_equal
void test_insert_equal() {
    cout << "========== 测试 insert_equal ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    
    ht.insert_equal(5);
    ht.insert_equal(5);  // 允许重复
    ht.insert_equal(5);
    ht.insert_equal(10);
    
    print_table("ht (含重复)", ht);
    cout << "count(5) = " << ht.count(5) << endl;
    cout << "count(10) = " << ht.count(10) << endl;
    
    cout << endl;
}

// 测试 find
void test_find() {
    cout << "========== 测试 find ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    ht.insert_unique(1);
    ht.insert_unique(2);
    ht.insert_unique(3);
    
    auto it1 = ht.find(2);
    if (it1 != ht.end()) {
        cout << "find(2): 找到 " << *it1 << endl;
    } else {
        cout << "find(2): 未找到" << endl;
    }
    
    auto it2 = ht.find(99);
    if (it2 != ht.end()) {
        cout << "find(99): 找到 " << *it2 << endl;
    } else {
        cout << "find(99): 未找到" << endl;
    }
    
    cout << endl;
}

// 测试 count
void test_count() {
    cout << "========== 测试 count ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    ht.insert_equal(7);
    ht.insert_equal(7);
    ht.insert_equal(7);
    ht.insert_equal(8);
    ht.insert_equal(9);
    
    cout << "count(7) = " << ht.count(7) << endl;
    cout << "count(8) = " << ht.count(8) << endl;
    cout << "count(100) = " << ht.count(100) << endl;
    
    cout << endl;
}

// 测试 erase
void test_erase() {
    cout << "========== 测试 erase ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    ht.insert_equal(1);
    ht.insert_equal(1);
    ht.insert_equal(2);
    ht.insert_equal(3);
    
    print_table("erase 前", ht);
    
    size_t erased = ht.erase(1);
    cout << "erase(1): 删除了 " << erased << " 个元素" << endl;
    print_table("erase(1) 后", ht);
    
    erased = ht.erase(99);
    cout << "erase(99): 删除了 " << erased << " 个元素" << endl;
    
    cout << endl;
}

// 测试 equal_range
void test_equal_range() {
    cout << "========== 测试 equal_range ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    ht.insert_equal(5);
    ht.insert_equal(5);
    ht.insert_equal(5);
    ht.insert_equal(10);
    
    auto range = ht.equal_range(5);
    cout << "equal_range(5): ";
    for (auto it = range.first; it != range.second; ++it) {
        cout << *it << " ";
    }
    cout << endl;
    
    cout << endl;
}

// 测试迭代器
void test_iterators() {
    cout << "========== 测试迭代器 ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    for (int i = 1; i <= 5; ++i) {
        ht.insert_unique(i * 10);
    }
    
    cout << "使用迭代器遍历: ";
    for (auto it = ht.begin(); it != ht.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
    
    // 后置++
    cout << "后置++测试: ";
    auto it = ht.begin();
    while (it != ht.end()) {
        cout << *it++ << " ";
    }
    cout << endl;
    
    cout << endl;
}

// 测试容量函数
void test_capacity() {
    cout << "========== 测试容量函数 ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    
    cout << "初始: size=" << ht.size() << ", empty=" << ht.empty() << ", bucket_count=" << ht.bucket_count() << endl;
    
    for (int i = 0; i < 10000; ++i) {
        ht.insert_unique(i);
    }
    
    cout << "插入20个后: size=" << ht.size() << ", empty=" << ht.empty() << ", bucket_count=" << ht.bucket_count() << endl;
    cout << "max_size=" << ht.max_size() << endl;
    
    cout << endl;
}

// 测试 clear
void test_clear() {
    cout << "========== 测试 clear ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    ht.insert_unique(1);
    ht.insert_unique(2);
    ht.insert_unique(3);
    
    print_table("clear 前", ht);
    
    ht.clear();
    cout << "clear 后: size=" << ht.size() << ", empty=" << ht.empty() << endl;
    
    // clear 后可以继续使用
    ht.insert_unique(100);
    print_table("clear 后再插入", ht);
    
    cout << endl;
}

// 测试 resize (通过大量插入触发)
void test_resize() {
    cout << "========== 测试 resize ==========" << endl;
    
    int_hashtable ht(5, hash(), equal());
    cout << "初始 bucket_count=" << ht.bucket_count() << endl;
    
    for (int i = 0; i < 100; ++i) {
        ht.insert_unique(i);
    }
    
    cout << "插入100个后: size=" << ht.size() << ", bucket_count=" << ht.bucket_count() << endl;
    
    cout << endl;
}

// 测试 operator==
void test_equality() {
    cout << "========== 测试 operator== ==========" << endl;
    
    int_hashtable ht1(10, hash(), equal());
    int_hashtable ht2(10, hash(), equal());
    
    ht1.insert_unique(1);
    ht1.insert_unique(2);
    
    ht2.insert_unique(1);
    ht2.insert_unique(2);
    
    cout << "ht1 == ht2: " << (ht1 == ht2 ? "true" : "false") << endl;
    
    ht2.insert_unique(3);
    cout << "ht2 插入 3 后, ht1 == ht2: " << (ht1 == ht2 ? "true" : "false") << endl;
    
    cout << endl;
}

// 综合测试
void test_comprehensive() {
    cout << "========== 综合测试 ==========" << endl;
    
    int_hashtable ht(10, hash(), equal());
    
    // 混合操作
    for (int i = 0; i < 10; ++i) {
        ht.insert_unique(i);
    }
    print_table("插入 0-9", ht);
    
    ht.erase(5);
    print_table("删除 5", ht);
    
    auto found = ht.find(3);
    cout << "find(3): " << (found != ht.end() ? "找到" : "未找到") << endl;
    
    found = ht.find(5);
    cout << "find(5): " << (found != ht.end() ? "找到" : "未找到") << endl;
    
    // 拷贝并修改
    int_hashtable ht2 = ht;
    ht2.insert_unique(100);
    print_table("ht2 (拷贝并添加 100)", ht2);
    print_table("原 ht 不变", ht);
    
    cout << endl;
}

int main() {
    cout << "=====================================" << endl;
    cout << "      MYSTL Hashtable 测试程序        " << endl;
    cout << "=====================================" << endl << endl;
    
    test_constructors();
    test_insert_unique();
    test_insert_equal();
    test_find();
    test_count();
    test_erase();
    test_equal_range();
    test_iterators();
    test_capacity();
    test_clear();
    test_resize();
    test_equality();
    test_comprehensive();
    
    cout << "=====================================" << endl;
    cout << "           测试完成！                " << endl;
    cout << "=====================================" << endl;
    
    return 0;
}
