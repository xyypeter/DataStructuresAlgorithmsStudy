// 033二叉堆
// 二叉堆就是一颗完全二叉树，分为两种典型的堆，分别是大根堆和小根堆
// 逻辑上是一颗完全二叉树，存储方式上依然是数组进行存储
// 完全二叉树:最后一层的叶子节点都是靠左排列，而且每一层节点都是满的
// 当前节点i,左孩子2*i+1   右孩子2*i+2
// 
// 满足0<=i<=(n-1)/2,n代表的是最后一个元素的下标
// 如果arr[i]<=arr[2*i+1]&&arr[i]<=arr[2*i+2],当前节点小于左孩子且小于右孩子为小根堆(堆顶元素值最小)
// 如果arr[i]>=arr[2*i+1]&&arr[i]>=arr[2*i+2],当前节点大于左孩子且大于右孩子为大根堆(堆顶元素值最大)
// 如果求取父节点，i=(当前下标-1)/2
//

#include <iostream>
#include <functional>
#include <stdlib.h>
#include <time.h>
using namespace std;

// 二叉堆逻辑上是一颗完全二叉树，存储方式上还是用数组进行存储的，
// 每一层节点都是满的，最后一层叶子节点都是靠左排列的
// 当前节点i 左孩子2*i+1   右孩子2*i+2
// 基于二叉堆的基础，规定了当前节点和两个孩子节点值的大小关系
// 求取父节点 i=（n-1）/2,n为当前元素下标 
// 0<=i<=(n-1)/2
// 大根堆 arr[i]>arr[2*i+1]&&arr[i]>arr[2*i+2],堆顶元素值最大
// 小根堆 arr[i]<arr[2*i+1]&&arr[i]<arr[2*i+2],堆顶元素值最小
// 

//优先级队列实现(默认大根堆)   priority_queue(vector)  push pop top empty size
class PriorityQueue
{
public:
    using Comp = function<bool(int, int)>;
    PriorityQueue(int cap = 20, Comp comp = greater<int>()) :size_(0), cap_(cap), comp_(comp) {
        que_ = new int[cap_];
    }
    PriorityQueue(Comp comp) : size_(0) , cap_(20), comp_(comp) {
        que_ = new int[cap_];
    }
    ~PriorityQueue() {
        delete[] que_;
        que_ = nullptr;
    }
private:
    // 入堆上浮调整 O(logn)   O(1)
    void siftUp(int i, int val){
        while (i > 0) {//最多计算到根节点(0号位)
            int father = (i - 1) / 2;  //求取父节点
            if (comp_(val, que_[father])) {
                que_[i] = que_[father];//若插入值大于父节点，将父节点下移
                i = father;
            }
            else {
                break;
            }
        }
        que_[i] = val;//将val放到i的位置
    }
    // 出堆下沉调整 O(logn)    O(1)
    void siftDown(int i, int val) {
        while (i < size_ / 2) {   //i下沉的幅度不能超过，最后一个有孩子的节点
            int child = 2 * i + 1;//第i个节点的左孩子
            if (child + 1 < size_ && comp_(que_[child + 1], que_[child])) {
                child = child + 1;//如果i节点的右孩子的值大于左孩子，child记录右孩子的下标
            }
            if (comp_(que_[child], val)) {
                que_[i] = que_[child];
                i = child;        
            }
            else {
                break;
            }
        }
        que_[i] = val;
    }
public:
    //入堆操作
    void push(int val) {
        //判断扩容
        if (size_ == cap_) {
            int* p = new int[2 * cap_];
            memcpy(p, que_, cap_ * sizeof(int));//将原数组 que_ 中的数据(总共 cap_ 个 int 数据)复制到新数组p中
            delete[] que_;
            que_ = p;
            cap_ *= 2;
        }
        if (size_ == 0) {
            que_[size_] = val;//如果只有一个元素，不用进行堆上浮操作
        }
        else {
            siftUp(size_, val);//堆里面有多个元素,需要进行上浮操作调整
        }
        size_++;
    }
    //出堆操作
    void pop(){
        if (size_ == 0)
            throw "container is empty!";
        size_--;
        if (size_ > 0) {//删除堆顶元素，还有剩余元素，才需要进行堆的下沉调整
            siftDown(0, que_[size_]);
        }
    }
    //获取堆顶元素
    int top() const {
        if (size_ == 0)
            throw "container is empty!";
        return que_[0];
    }
    //堆的判空操作
    bool empty() const { return size_ == 0; }
    //堆的元素个数
    int size() const { return size_; }
private:
    int* que_;  // 指向动态扩容的数组
    int size_;  // 数组元素的个数
    int cap_;   // 数组的总空间大小
    Comp comp_; // 比较器对象
};

int main()
{
    PriorityQueue que([](int a, int b) {return a < b; }); //基于小根堆实现的优先级队列,根据构造参数2，传入小于的函数对象
    //PriorityQueue que; // 基于大根堆实现的优先级队列
    srand(time(NULL));

    for (int i = 0; i < 10; i++){
        que.push(rand() % 100);
    }

    while (!que.empty()){
        cout << que.top() << " ";
        que.pop();
    }
    cout << endl;
}

