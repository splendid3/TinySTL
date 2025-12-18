#pragma once

#include <cstddef>

//迭代器类型
namespace mystl{


struct input_tag{};
struct output_tag{};
struct forward_tag{};
struct bidirectional_tag :public forward_tag {};
struct random_tag:public bidirectional_tag{};

template<class T,class Distance> struct input_iterator {
	typedef input_tag iterator_category;
	typedef T value_type;
	typedef T* pointer;
	typedef T& reference;
	typedef Distance distance_type;
};

template<class T, class Distance> struct output_iterator {
	typedef output_tag iterator_category;
	typedef T value_type;
	typedef T* pointer;
	typedef T& reference;
	typedef Distance distance_type;
};

template<class T, class Distance> struct forward_iterator {
	typedef forward_tag iterator_category;
	typedef T value_type;
	typedef T* pointer;
	typedef T& reference;
	typedef Distance distance_type;
};

template<class T, class Distance> struct bidirectional_iterator {
	typedef bidirectional_tag iterator_category;
	typedef T value_type;
	typedef T* pointer;
	typedef T& reference;
	typedef Distance distance_type;
};

template<class T, class Distance> struct random_iterator {
	typedef random_tag iterator_category;
	typedef T value_type;
	typedef T* pointer;
	typedef T& reference;
	typedef Distance distance_type;
};


template<class _Category, class _Tp, class _Distance=ptrdiff_t,class __Pointer=_Tp*,class _Reference=_Tp&>
struct iterator{
	typedef _Category iterator_category;
	typedef _Tp value_type;
	typedef __Pointer pointer;
	typedef _Reference reference;
	typedef _Distance distance_type;
};



template<class iterator>
struct iterator_traits {
	typedef typename iterator::value_type value_type;
	typedef typename iterator::pointer pointer;
	typedef typename iterator::reference reference;
	typedef typename iterator::distance_type distance;
	typedef typename iterator::iterator_category category;
};


//指针你也当作迭代器来处理
template<class T>struct iterator_traits<T*> {
	typedef random_tag category;
	typedef T value_type;
	typedef T* pointer;
	typedef T& reference;
	typedef ptrdiff_t distance;
};

template<class T>struct iterator_traits<const T*> {
	typedef random_tag category;
	typedef T value_type;
	typedef const T* pointer;
	typedef const T& reference;
	typedef ptrdiff_t distance;
};



template<class iterator>  //这个inline内联的是整个函数，表示这个函数可以在多个翻译单元中定义而不会引起链接错误
inline typename iterator_traits<iterator>::category
iterator_category(const iterator&) {
	typedef typename iterator_traits<iterator>::category  category;
	return category();  //这个返回的是什么
}

template<class iterator>
inline typename iterator_traits<iterator>::pointer
iterator_pointer(const iterator&) {
	return static_cast<typename iterator_traits<iterator>::pointer>(0);
}

template<class iterator>
inline typename iterator_traits<iterator>::reference*
iterator_reference(const iterator&) {
	return static_cast<typename iterator_traits<iterator>::reference*>(0);
}

template<class iterator>
inline typename iterator_traits<iterator>::value_type*
iterator_value(const iterator&){
	return static_cast<typename iterator_traits<iterator>::value_type*>(0);
}

template<class iterator>
inline typename iterator_traits<iterator>::distance
iterator_distance(iterator _first, const iterator& _last, input_tag){
	typename iterator_traits<iterator>::distance d=0;
	while(_first!=_last){
		++_first;
		++d;
	}
	return d;
}

template<class iterator>
inline typename iterator_traits<iterator>::distance
iterator_distance(const iterator& _first, const iterator& _last,random_tag){
	return _last-_first;
}

template<class iterator>
inline typename iterator_traits<iterator>::distance
distance(const iterator& _first, const iterator& _last){
	typedef typename iterator_traits<iterator>::category category;
	return iterator_distance(_first, _last, category());
}

//

template<class iterator, class Distance>
inline void __advance(iterator& it, Distance n, input_tag){
	while(n--) ++it;
}

template<class iterator, class Distance>
inline void __advance(iterator& it, Distance n, bidirectional_tag){
	if(n>=0){
		while(n--) ++it;
	}
	else{
		while(n++) --it;
	}
}

template<class iterator, class Distance>
inline void __advance(iterator& it, Distance n,random_tag){
	it+=n;
}

template<class iterator,class Distance>
inline void advance(iterator& it, Distance n){
	typedef typename iterator_traits<iterator>::category category;
	__advance(it, n, category());
}

//看到别人写的，自己好像还没有实现反向迭代器




//反向迭代器

template <class Iterator>
class reverse_iterator{
	protected:
	Iterator current;

	public:
	typedef typename iterator_traits<Iterator>::iterator_category iterator_category;
	typedef typename iterator_traits<Iterator>::value_type value_type;
	typedef typename iterator_traits<Iterator>::difference_type difference_type;
	typedef typename iterator_traits<Iterator>::pointer pointer;
	typedef typename iterator_traits<Iterator>::reference reference;

	typedef Iterator iterator_type;
	typedef reverse_iterator<Iterator> self;

	public:
	reverse_iterator(){}
	explicit reverse_iterator(Iterator it):current(it){}
	reverse_iterator(const self& rev_it):current(rev_it.current){}

	//取回正向迭代器
	Iterator base() const{
		return current;
	}
	reference operator*() const{
		Iterator tmp=current;
		return *--tmp;  //因为current指向的是下一个位置，这和反向迭代器的设计有关
	}

	pointer operator->() const{
		return &(operator*());
	}

	self& operator++(){
		--current;
		return *this;
	}

	self operator++(int){
		self tmp=*this;
		--current;
		return tmp;
	}
	self& operator--(){
		++current;
		return *this;
	}
	self operator--(int){
		self tmp=*this;
		++current;
		return tmp;
	}
	self operator+(difference_type n) const{
		return self(current-n);
	}
	self& operator+=(difference_type n){
		current-=n;
		return *this;
	}
	self operator-(difference_type n) const{
		return self(current+n);	
	}
	self& operator-=(difference_type n){
		current+=n;
		return *this;	
	}
	reference operator[](difference_type n) const{
		return *(*this+n);	
	}

	};

//stream iterator?????????

template <class T, class Distance=ptrdiff_t>
class istream_iterator{
	protected:
	std::stream* stream;
	T value;
	bool end_marker;
	//这个读取函数是什么意思,????
	void read(){
		end_marker=(*stream)?false:true;
		if(end_marked){
			*stream>>value;
		}
		end_marker=(*stream)?false:true;
	}

	public:
	typedef input_iterator iterator_category;
	typedef T value_type;
	typedef Distance difference_type;
	typedef const T* pointer;
	typedef const T& reference;
	istream_iterator():stream(std::cin),end_marked(false){}
	istream_iterator(std::istream& s)::stream(&s){read();}

	reference operator*() const{
		return value;
	}
	pointer operator->() const{
		return &operator*();
	}

	istream_iterator& operator++(){
		read();
		return *this;
	}

	istream_iterator operator++(int){
		istream_iterator tmp=*this;
		read();
		return tmp;
	}
};


};