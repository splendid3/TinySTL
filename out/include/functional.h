
//配接器
//容器配接器

template< class T ,class Sequence=deque<T>>
class stack{
    protected:
    Sequence c;
    public:
    typedef typename Sequence::value_type value_type;
    typedef typename Sequence::size_type size_type;
    
    bool empty()const{
        return c.empty();
    }
    
    size_type size()const{
        return c.size();
    }
    
    value_type& top(){
        return c.back();
    }
    
    const value_type& top()const{
        return c.back();
    }
    
    void push(const value_type& x){
        c.push_back(x);
    }
    
    void pop(){
        c.pop_back();
    }
};

template <class T ,class Sequence=deque<T>>
class queue{
    protected:
    Sequence c;
    public:
    typedef typename Sequence::value_type value_type;
    typedef typename Sequence::size_type size_type;
    
    bool empty()const{
        return c.empty();
    }
    
    size_type size()const{
        return c.size();
    }
    
    value_type& front(){
        return c.front();
    }
    
    const value_type& front()const{
        return c.front();
    }
    
    value_type& back(){
        return c.back();
    }
    
    const value_type& back()const{
        return c.back();
    }
    
    void push(const value_type& x){
        c.push_back(x);
    }
    
    void pop(){
        c.pop_front();
    }
};

//迭代器部分
//插入迭代器
//末尾插入迭代器
template <class Container>
class back_insert_iterator{
    protected:
    Container* container;
    public:
    typedef output_iterator iterator_catagory;
    typedef void value_type;
    typedef void difference_type;
    typedef void pointer;
    typedef void reference; 

    explicit back_insert_iterator(Container& x):container(&x){}
    back_insert_iterator<Container>& operator=(const typename Container::value_type& value){
        container->push_back(value);
        return *this;
    }
    back_insert_iterator<Container>& operator*(){
        return *this;
    }
    back_insert_iterator<Container>& operator++(){
        return *this;
    }
    back_insert_iterator<Container>& operator++(int){
        return *this;
    }
};
//辅助函数
template <class Container>
inline back_insert_iterator<Container> back_inserter(Container& x){
    return back_insert_iterator<Container>(x);
}

//头部插入
template <class Container>
class front_insert_iterator{
    protected:
    Container* container;
    public:
    typedef output_iterator iterator_catagory;
    typedef void value_type;
    typedef void difference_type;
    typedef void pointer;
    typedef void reference; 

    explicit front_insert_iterator(Container& x):container(&x){}
    front_insert_iterator<Container>& operator=(const typename Container::value_type& value){
        container->push_front(value);
        return *this;
    }
    front_insert_iterator<Container>& operator*(){
        return *this;
    }
    front_insert_iterator<Container>& operator++(){
        return *this;
    }
    front_insert_iterator<Container>& operator++(int){
        return *this;
    }
};
//辅助函数
template <class Container>
inline front_insert_iterator<Container> front_inserter(Container& x){
    return front_insert_iterator<Container>(x);
}


//通用插入迭代器
template <class Container>
class insert_iterator{
    protected:
    Container* container;
    typename Container::iterator iter;
    public:
    typedef output_iterator iterator_catagory;
    typedef void value_type;
    typedef void difference_type;
    typedef void pointer;
    typedef void reference; 

    insert_iterator(Container& x,typename Container::iterator i):container(&x),iter(i){}
    insert_iterator<Container>& operator=(const typename Container::value_type& value){
        iter=container->insert(iter,value);
        ++iter;  //确保下次插入位置正确
        return *this;
    }
    insert_iterator<Container>& operator*(){
        return *this;
    }
    insert_iterator<Container>& operator++(){
        return *this;
    }
    insert_iterator<Container>& operator++(int){
        return *this;
    }
};
//辅助函数
template <class Container,class Iterator>
inline insert_iterator<Container> inserter(Container& x,Iterator i){
    typedef typename Container::iterator iter_type;
    return insert_iterator<Container>(x,iter_type(i));
}   


//function 适配器
template <class Arg,class Result>
struct unary_function{
    typedef Arg argument_type;
    typedef Result result_type;
};

template <class Arg1,class Arg2,class Result>
struct binary_function{
    typedef Arg1 first_argument_type;
    typedef Arg2 second_argument_type;
    typedef Result result_type;
};

//否定模块
//一元否定
template <class Predicate> //这个Predicate是什么东西
class unary_negate :public unary_function<typename Predicate::argument_type,bool>{
    protected:
    Predicate pred;
    public:
    expilicit unary_negate(const Predicate& x):pred(x){}
    bool operator()(const typename Predicate::argument_type& x)const{
        return !pred(x);
    }
};
template <class T>
struct identity :public unary_function<T,T>{
    const T& operator()(const T& x)const{
        return x;
    }
};



