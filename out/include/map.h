#include "tree.h"

template <class T1,class T2>
struct pair{
    typedef T1 first_type;
    typedef T2 second_type;
    T1 first;
    T2 second;
    pair():first(),second(){}
    pair(const T1 &a,const T2 &b):first(a),second(b){}
};

template <class Key,class Value,class Comoare=std::less<Key>,class Alloc=simple_alloc<0>>
class map;

template <class Key,class Value,class Compare,class Alloc>
class map{
    public:
    typedef Key key_type;
    typedef Value data_type;
    typedef pair<const Key,Value> value_type;
    typedef Compare key_compare;

    private:
    typedef rb_tree<key_type,value_type,select1st<value_type>,Compare,Alloc> rep_type;
    rep_type t;

    public:
    typedef typename rep_type::iterator iterator;
    typedef typename rep_type::size_type size_type;
    typedef typename rep_type::pointer pointer;
    typedef typename rep_type::reference reference;

//使用这种私有加上friend的方法来实现map的value_compare（限制访问）
//同时可以传递给用户一个可用的函数对象
    class value_compare{
        friend class map<Key,Value,Compare,Alloc>;
        proected:
        Compare comp;
        value_compare(Comapre c):comp(c){}
        public:
        bool operator()(const value_type &x,const value_type &y)const{
            return comp(x.first,y.first);
        }
    }

    map():t(Compare()){}
//防止隐式转换
    explicit map(const Compare &comp):t(comp){}
    
    map(const value_type* first,const value_type* last){
        for(const value_type* it=first;it!=last;++it){
            t.insert_unique(*it);
        }
    }
    map<Key,Value,Compare,Alloc> operator=(const map<Key,Value,Compare,Alloc> &mp){
        t=mp.t;
        return *this;
    }
    
    //后面的所有东西在rb_tree里面已经实现了，所有直接调用就可以了
};

