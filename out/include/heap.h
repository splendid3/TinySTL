
//堆push算法
template<class iterator,class Distance,class T,class compare>
void push_heap(iterator first,Disetance initindex,Distance toindex,T value,compare c){
    Distance parent=(initindex-1)/2;
    while(parent>toindex && c(*(first+parent),value)){
        *(first+initindex)=*(first+parent);
        initindex=parent;
        parent=(initindex-1)/2;
    }
    *(first+initindex)=value;
}

//堆pop算法
template<class iterator,class Distance,class T>
void adjust_heap(iterator first,Distance initindex,Distance len,T value){
    Distance toindex=initindex;
    Distance secondchild=2*initindex+2;
    while(secondchild<len){
        if(*(first+secondchild)<*(first+ssecondchild-1)){
            secondchild--;
        }
        *(first+initindex)=*(first+secondchild);
        initindex=seconchild;
        secondchild=2*(initindex+1);

    }
    if(secondindex==len){
        *(frist+initindex)=*(first+secondchild-1);
        initindex=secondchild-1;   
    }
    *(first+initindex)=value;
}