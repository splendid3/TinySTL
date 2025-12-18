#include <utility>
#include "iterator.h"
#include "alloc.h"

template <class T, class Alloc = simple_alloc<0>>
class vector
{
public:
    typedef size_t size_type;
    typedef T value_type;

    typedef value_type *pointer;
    typedef ptrdiff_t difference_type;
    typedef value_type &reference;
    typedef const value_type &const_reference;

    typedef value_type *iterator;
    typedef const value_type *const_iterator;

private:
    iterator _begin;
    iterator _end;
    iterator _cap;

public:
    vector() : _begin(0), _end(0), _cap(0) {};
    vector(size_type n)
    {
        fill_assgin(n, value_type());
    };
    vector(size_type n, const value_type &value)
    {
        fill_assgin(n, value);
    };
    vector(iterator first, iterator last)
    {
        fill_assgin(first, last);
    };
    vector(const vector &vec)
    {
        fill_assgin(vec.begin(), vec.end());
    };
    ~vector()
    {
        if (_begin) {
            for (iterator it = begin(); it != end(); ++it)
            {
                it->~value_type();
            }
            Alloc::deallocate(_begin, capacity() * sizeof(value_type));
        }
    };

    vector &operator=(const vector &vec);
    vector &operator=(vector &&vec);

    // 迭代器操作
public:
    iterator begin() { return _begin; };
    iterator end() { return _end; };
    const_iterator begin() const { return _begin; };
    const_iterator end() const { return _end; };

    // 容量操作
public:
    size_type size() const { return _end - _begin; };
    bool empty() const { return size() == 0; };
    size_type capacity() const { return _cap - _begin; };

    // 访问元素
public:
    reference operator[](size_type n) { return *(_begin + n); };
    const_reference operator[](size_type n) const { return *(_begin + n); };
    reference at(size_type n) { return *(_begin + n); };
    const_reference at(size_type n) const { return *(_begin + n); };
    reference front() { return *_begin; };
    const_reference front() const { return *_begin; };
    reference back() { return *(_end - 1); };
    const_reference back() const { return *(_end - 1); };

    // 修改容器
public:
    void swap(vector & vec);
    void assign(size_type n, const value_type &value);
    void assign(iterator first, iterator last);
    void reserve(size_type n);
    void clear();
    void resize(size_type n, const value_type &value = value_type());
    template <class... Args>
    iterator emplace(iterator pos, Args &&...args);

    template <class... Args>
    void emplace_back(Args &&...args);
    void push_back(const value_type &value);
    void pop_back();

    iterator insert(iterator pos, const value_type &value);
    iterator insert(iterator pos, size_type n, const value_type &value);
    iterator erase(iterator pos);
    iterator erase(iterator first, iterator last);

    // tool functions
private:
    void fill_assgin(size_type n, const value_type &value);

    template<class InputIt>
    void fill_assgin(InputIt first, InputIt last);
};

template <class T, class Alloc>
typename vector<T,Alloc>::iterator vector<T,Alloc>::insert(iterator pos, size_type n, const value_type &value){
    size_type offset=pos-begin();
    if(size()+n<=capacity()){
        iterator old_end=_end;
        for(iterator it=_end-1;it>=begin()+offset;--it){
            new (it+n) value_type(*it);
        }
        _end+=n;
        for(iterator it=begin()+offset;it!=begin()+offset+n;++it){
            new (it) value_type(value);
        }
        return begin()+offset;
    }else{
        size_type old_size=size();
        size_type new_size=old_size+n;
        if(new_size<2*old_size){
            new_size=2*old_size;
        }
        reserve(new_size);
        iterator new_pos=begin()+offset;
        return insert(new_pos,n,value);
    }
}


template <class T, class Alloc>
typename vector<T,Alloc>::iterator vector<T,Alloc>::insert(iterator pos, const value_type &value){
    size_type offset = pos - begin();
    if(_end != _cap){
        if(empty() || offset == size()){
            // 空 vector 或在末尾插入，直接构造
            new (_end) value_type(value);
            ++_end;
        }else{
            // 非空且非末尾，需要移动元素
            new (_end) value_type(*(_end - 1));
            ++_end;
            for(iterator it = _end - 2; it != begin() + offset; --it){
                *it = *(it - 1);
            }
            *(begin() + offset) = value;
        }
        return begin() + offset;
    }else{
        size_type old_size = size();
        size_type new_size = old_size == 0 ? 1 : 2 * old_size;
        reserve(new_size);                      
        iterator new_pos = begin() + offset;
        return insert(new_pos, value);
    }
}

template <class T, class Alloc>
void vector<T,Alloc>::pop_back(){
    if(!empty()){
        --_end;
        _end->~value_type();
    }
}

template <class T, class Alloc>
void vector<T,Alloc>::push_back(const value_type &value){
    if(_end!=_cap){
        new (_end) value_type(value);
        ++_end;
    }else{
        size_type old_size=size();
        size_type new_size=old_size==0?1:2*old_size;
        reserve(new_size);
        new (_end) value_type(value);
        ++_end;
    }
}

template <class T, class Alloc>
void vector<T,Alloc>::clear(){
    for(iterator it=begin();it!=end();++it){
        it->~value_type();
    }
    _end=_begin;    
}

template <class T, class Alloc>
void vector<T,Alloc>::resize(size_type n,const value_type &value){
    if(n<size()){
        for(iterator it=_begin+n;it!=_end;++it){
            it->~value_type();
        }
    }else{
        if(n>capacity()){
            reserve(n);
        }
        for(iterator it=_end;it!=_begin+n;++it){
            new (it) value_type(value);
        }
    }
    _end=_begin+n;
}

template <class T,class Alloc>
void vector<T,Alloc>::reserve(size_type n){
    if(n<=capacity()){
        return;
    }
    else{
        size_type old_size=size();
        iterator new_begin=(iterator)Alloc::allocate(n*sizeof(value_type));
        iterator new_end=new_begin;
        for(iterator it=_begin;it!=_end;++it,++new_end){
            new (new_end) value_type(*it);
            it->~value_type();
        }
        Alloc::deallocate(_begin,capacity()*sizeof(value_type));
        _begin=new_begin;
        _end=new_begin+old_size;
        _cap=new_begin+n;
    }
}


template <class T, class Alloc>
void vector<T, Alloc>::assign(size_type n, const value_type &value){
    for(iterator it=begin();it!=end();++it){
        it->~value_type();
    }
    Alloc::deallocate(_begin,capacity()*sizeof(value_type));
    fill_assgin(n,value);
}

template <class T, class Alloc>
void vector<T, Alloc>::assign(iterator first, iterator last){
    for(iterator it=begin();it!=end();++it){
        it->~value_type();
    }
    Alloc::deallocate(_begin,capacity()*sizeof(value_type));
    fill_assgin(first,last);
}

template <class T, class Alloc>
vector<T,Alloc> &vector<T,Alloc>::operator=(const vector<T,Alloc> &vec){
    if(this!=&vec){
        for(iterator it=begin();it!=end();++it){
            it->~value_type();
        }
        Alloc::deallocate(_begin,capacity()*sizeof(value_type));
        fill_assgin(vec.begin(),vec.end());
    }
    return *this;
}

//移动构造后我需要销毁这个元素吗
template <class T, class Alloc>
vector<T,Alloc> &vector<T,Alloc>::operator=(vector<T,Alloc> &&vec){
    if(this!=&vec){
        for(iterator it=begin();it!=end();++it){
            it->~value_type();
        }
        Alloc::deallocate(_begin,capacity()*sizeof(value_type));
        _begin=vec._begin;
        _end=vec._end;
        _cap=vec._cap;
        vec._begin=vec._end=vec._cap=0;
    }
    return *this;
}

template <class T, class Alloc>
void vector<T, Alloc>::fill_assgin(size_type n, const value_type &value)
{
    _begin = (iterator)Alloc::allocate(n * sizeof(value_type));
    _end = _begin + n;
    _cap = _end;
    for (iterator it = begin(); it != end(); ++it)
    {
        new (it) value_type(value);
    }
}

// 放在类外定义
template <class T, class Alloc>
template <class InputIt>
void vector<T, Alloc>::fill_assgin(InputIt first, InputIt last) {
    size_type n = last - first;            // 仅当迭代器可随机访问时可用
    _begin = (iterator)Alloc::allocate(n * sizeof(value_type));
    _end   = _begin + n;
    _cap   = _end;
    iterator it = _begin;
    for (; first != last; ++first, ++it) {
        new (it) value_type(*first);
    }
}

template<class T,class Alloc>
template < class... Args>
typename vector<T,Alloc>::iterator vector<T,Alloc>::emplace(iterator pos,Args&& ...args){
    size_type offset=pos-begin();
    if(_end!=_cap){
        if(empty()||offset==size()){
            new (_end) value_type(std::forward<Args>(args)...);
            ++_end;
        }else{
            new (_end) value_type(*(_end-1));
            ++_end;
            for(iterator it=_end-1;it!=begin()+offset;--it){
                *it = *(it-1);
            }
            *(begin()+offset)=value_type(std::forward<Args>(args)...);
        }
        return begin()+offset;
    }else{
        size_type old_size=size();
        size_type new_size=old_size==0?1:2*old_size;
        reserve(new_size);
        iterator new_iterator=begin()+offset;
        return emplace(new_iterator,std::forward<Args>(args)...);
    }
}

template<class T,class Alloc>
template < class... Args>
void vector<T,Alloc>::emplace_back(Args&& ...args){
    emplace(end(),std::forward<Args>(args)...);
}

// 这里的std::forward是为了完美转发参数，保持参数的左值/右值属性，这个forward是怎么实现的啊，这三个点又是怎么实现的啊


template <class T,class Alloc>
void vector<T,Alloc>::swap(vector & vec){
    iterator temp_begin=_begin;
    iterator temp_end=_end; 
    iterator temp_cap=_cap;

    _begin=vec._begin;
    _end=vec._end;
    _cap=vec._cap;

    vec._begin=temp_begin;
    vec._end=temp_end;
    vec._cap=temp_cap;
    return ;
}

template<class T,class Alloc>
typename vector<T,Alloc>::iterator vector<T,Alloc>::erase(iterator pos){
    if(pos+1!=end()){
        for(iterator it=pos;it!=end()-1;++it){
            *it=*(it+1);
        }
    }
    --_end;
    _end->~value_type();
    return pos;
}

template<class T,class Alloc>
typename vector<T,Alloc>::iterator vector<T,Alloc>::erase(iterator first,iterator last){
    size_type n=last-first;
    if(last!=end()){
        for(iterator it=first;it!=end()-n;++it){
            *it=*(it+n);
        }
    }
    for(iterator it=end()-n;it!=end();++it){
        it->~value_type();
    }
    _end=_end-n;
    return first;
}