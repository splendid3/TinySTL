#include "vector.h"
#include <iostream>
#include <string>
#include <utility>

using std::cout;
using std::endl;

// 辅助函数：打印 vector 内容
template<class T>
void print_vector(const char* name, vector<T>& vec) {
    cout << name << " [size=" << vec.size() << ", cap=" << vec.capacity() << "]: ";
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
}

// 测试构造函数
void test_constructors() {
    cout << "========== 测试构造函数 ==========" << endl;
    
    // 默认构造
    vector<int> v1;
    cout << "默认构造 v1: size=" << v1.size() << ", empty=" << v1.empty() << endl;
    
    // 指定大小构造
    vector<int> v2(5);
    print_vector("v2(5)", v2);
    
    // 指定大小和值构造
    vector<int> v3(5, 42);
    print_vector("v3(5, 42)", v3);
    
    // 迭代器范围构造
    int arr[] = {1, 2, 3, 4, 5};
    vector<int> v4(arr, arr + 5);
    print_vector("v4(arr, arr+5)", v4);
    
    // 拷贝构造
    vector<int> v5(v4);
    print_vector("v5(v4) 拷贝构造", v5);
    
    cout << endl;
}

// 测试赋值运算符
void test_assignment() {
    cout << "========== 测试赋值运算符 ==========" << endl;
    
    vector<int> v1(3, 10);
    vector<int> v2;
    
    // 拷贝赋值
    v2 = v1;
    print_vector("v2 = v1 (拷贝赋值)", v2);
    
    // 移动赋值
    vector<int> v3;
    v3 = vector<int>(4, 99);
    print_vector("v3 = vector(4,99) (移动赋值)", v3);

    vector<int> v4(2, 7);
    vector<int> v5;
    v5 = std::move(v4);
    cout << "v5 = std::move(v4): ";
    print_vector("v5", v5);
    cout << "v4 (被移走) size=" << v4.size() << ", empty=" << v4.empty() << endl;
    
    cout << endl;
}

// 测试迭代器
void test_iterators() {
    cout << "========== 测试迭代器 ==========" << endl;
    
    vector<int> v(5, 0);
    for (int i = 0; i < 5; ++i) {
        v[i] = i + 1;
    }
    
    cout << "使用 iterator 遍历: ";
    for (vector<int>::iterator it = v.begin(); it != v.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
    
    cout << "使用 const_iterator 遍历: ";
    const vector<int>& cv = v;
    for (vector<int>::const_iterator it = cv.begin(); it != cv.end(); ++it) {
        cout << *it << " ";
    }
    cout << endl;
    
    cout << endl;
}

// 测试容量操作
void test_capacity() {
    cout << "========== 测试容量操作 ==========" << endl;
    
    vector<int> v;
    cout << "初始: size=" << v.size() << ", capacity=" << v.capacity() << ", empty=" << v.empty() << endl;
    
    // reserve
    v.reserve(10);
    cout << "reserve(10): size=" << v.size() << ", capacity=" << v.capacity() << endl;
    
    // push_back 观察扩容
    for (int i = 0; i < 5; ++i) {
        v.push_back(i);
    }
    cout << "push_back 5次: size=" << v.size() << ", capacity=" << v.capacity() << endl;
    
    // resize 扩大   ///这里有问题
    v.resize(8, 100);
    print_vector("resize(8, 100)", v);
    
    // resize 缩小
    v.resize(3);
    print_vector("resize(3)", v);

    v.clear();
    cout << "clear 后: size=" << v.size() << ", capacity=" << v.capacity() << ", empty=" << v.empty() << endl;
    
    cout << endl;
}

// 测试元素访问
void test_access() {
    cout << "========== 测试元素访问 ==========" << endl;
    
    vector<int> v(5, 0);
    for (int i = 0; i < 5; ++i) {
        v[i] = (i + 1) * 10;
    }
    print_vector("v", v);
    
    cout << "v[2] = " << v[2] << endl;
    cout << "v.at(3) = " << v.at(3) << endl;
    cout << "v.front() = " << v.front() << endl;
    cout << "v.back() = " << v.back() << endl;
    
    // 修改元素
    v.front() = 999;
    v.back() = 888;
    print_vector("修改 front 和 back 后", v);
    
    cout << endl;
}

// 测试修改操作
void test_modifiers() {
    cout << "========== 测试修改操作 ==========" << endl;
    
    vector<int> v;
    
    // push_back
    cout << "push_back 测试:" << endl;
    for (int i = 1; i <= 5; ++i) {
        v.push_back(i * 10);
        cout << "  push_back(" << i * 10 << "): size=" << v.size() << ", cap=" << v.capacity() << endl;
    }
    print_vector("push_back 后", v);
    
    // pop_back
    v.pop_back();
    v.pop_back();
    print_vector("pop_back 2次后", v);
    
    // insert 单个元素
    v.insert(v.begin() + 1, 999);
    print_vector("insert(begin+1, 999)", v);
    
    // insert 多个元素
    v.insert(v.begin(), 3, 111);
    print_vector("insert(begin, 3, 111)", v);
    
    // erase 单个
    v.erase(v.begin() + 2);
    print_vector("erase(begin+2)", v);

    // erase 范围
    if (v.size() >= 3) {
        v.erase(v.begin() + 1, v.begin() + 3);
        print_vector("erase(begin+1, begin+3)", v);
    }

    // clear
    v.clear();
    cout << "clear 后: size=" << v.size() << ", capacity=" << v.capacity() << ", empty=" << v.empty() << endl;
    
    cout << endl;
}

// 测试 assign
void test_assign() {
    cout << "========== 测试 assign ==========" << endl;
    
    vector<int> v(3, 10);
    print_vector("初始 v", v);
    
    // assign(n, value)
    v.assign(5, 42);
    print_vector("assign(5, 42)", v);
    
    // assign(first, last)
    int arr[] = {1, 2, 3};
    v.assign(arr, arr + 3);
    print_vector("assign(arr, arr+3)", v);

    // assign 使用迭代器区间
    vector<int> other(4, 8);
    v.assign(other.begin() + 1, other.end());
    print_vector("assign(other.begin()+1, other.end())", v);
    
    cout << endl;
}

void test_emplace() {
    cout << "========== 测试 emplace ==========" << endl;

    vector<std::string> words;
    words.emplace_back("hello");
    words.emplace(words.begin(), "world");
    words.emplace_back(5, '!');
    print_vector("words", words);

    vector<int> numbers;
    numbers.reserve(4);
    numbers.emplace_back(1);
    numbers.emplace(numbers.begin() + 1, 2);
    numbers.emplace_back(3);
    numbers.emplace(numbers.begin(), 0);
    print_vector("numbers", numbers);

    cout << endl;
}

void test_swap_and_copy() {
    cout << "========== 测试 swap / 拷贝 ==========" << endl;

    vector<int> a;
    for (int i = 0; i < 4; ++i) {
        a.push_back(i + 1);
    }
    vector<int> b(3, 99);

    cout << "交换前:" << endl;
    print_vector("a", a);
    print_vector("b", b);

    a.swap(b);
    cout << "交换后:" << endl;
    print_vector("a", a);
    print_vector("b", b);

    vector<int> c(a);
    print_vector("c 拷贝自 a", c);

    cout << endl;
}

// 综合测试
void test_comprehensive() {
    cout << "========== 综合测试 ==========" << endl;
    
    vector<int> v;
    
    // 混合操作
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);
    print_vector("初始", v);
    
    v.insert(v.begin(), 0);
    print_vector("头部插入 0", v);
    
    v.insert(v.end(), 4);
    print_vector("尾部插入 4", v);
    
    v.pop_back();
    print_vector("pop_back", v);
    
    v.resize(6, 99);
    print_vector("resize(6, 99)", v);
    
    v.reserve(20);
    cout << "reserve(20): capacity=" << v.capacity() << endl;
    
    vector<int> v2 = v;
    print_vector("v2 = v (拷贝)", v2);
    
    v2.clear();
    v2.assign(3, 77);
    print_vector("v2 clear 后 assign(3, 77)", v2);
    
    cout << endl;
}

int main() {
    cout << "=====================================" << endl;
    cout << "       MYSTL Vector 测试程序         " << endl;
    cout << "=====================================" << endl << endl;
    
    test_constructors();
    test_assignment();
    test_iterators();
    test_capacity();
    test_access();
    test_modifiers();
    test_assign();
    test_emplace();
    test_swap_and_copy();
    test_comprehensive();
    
    cout << "=====================================" << endl;
    cout << "           测试完成！                " << endl;
    cout << "=====================================" << endl;
    
    return 0;
}
