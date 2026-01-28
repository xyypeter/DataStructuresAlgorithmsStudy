// 08_环形队列.cpp
#include <iostream>
using namespace std;

class Queue {
public:
    Queue(int size = 10) :m_cap(size), m_front(0), m_rear(0), m_size(0) {
        m_pQue = new int[m_cap];
    }
    ~Queue() {
        delete[] m_pQue;
        m_pQue = nullptr;
    }
public:
    // 入队 O(1)
    void push(int val) {
        if ((m_rear + 1) % m_cap == m_front) {
            expand(2 * m_cap);
        }
        m_pQue[m_rear] = val;
        m_rear = (m_rear + 1) % m_cap;  //环形队列的核心，否则单纯的m_rear++操作无法完成环的操作
        m_size++;
    }
    // 出队O(1)
    void pop() {
        if (m_front == m_rear)
            throw "queue is empty!";
        m_front = (m_front + 1) % m_cap;//环形队列的核心，否则单纯的m_front++操作无法完成环的操作
        m_size--;
    }
    // 队头元素
    int front() const {
        if (m_front == m_rear)          //为了区分队满和队空，刻意留了一个位置(m_rear + 1)和(m_front + 1)
            throw "queue is empty!";
        return m_pQue[m_front];
    }
    // 队尾元素
    int back() const { 
        if (m_front == m_rear)
            throw "queue is empty!";
        return m_pQue[(m_rear - 1 + m_cap) % m_cap];//重要核心
        //因为每添加一个元素，m_rear向后移动一位，所以队尾元素在m_rear的前一位，即m_rear-1
    }
    //队空
    bool empty() const {
        return m_front == m_rear;//对头==队尾
    }
    //队列元素的个数
    int size() const {
        //时间复杂度O(n)
        //int size = 0;
        //for (int i = m_front; i != m_rear; i = (i + 1) % m_cap) {
        //    size++;
        //}
        //return size;
        return m_size;
    }

private:
    void expand(int size) {
        int* p = new int[size];
        int i = 0;
        int j = m_front;
        for (; j != m_rear; i++, j = (j + 1) % m_cap) {
            p[i] = m_pQue[j];
        }
        delete[] m_pQue;
        m_pQue = p;
        m_cap = size;
        m_front = 0;
        m_rear = i;
    }
private:
    int* m_pQue;
    int m_cap;  //空间容量
    int m_size; //队列元素个数
    int m_front;//队头
    int m_rear; //队尾
};

int main()
{
    int arr[] = { 12,4,56,7,89,31,53,75 };
    Queue que;
    for (int v : arr){
        que.push(v);
    }
    cout << que.front() << endl;
    cout << que.back() << endl;
    que.push(100);
    que.push(200);
    que.push(300);
    cout << que.front() << endl;
    cout << que.back() << endl;
    while (!que.empty()){
        cout << "m_front=" << que.front() << " m_rear=" << que.back() <<"m_size="<< que.size()<< endl;
        que.pop();
    }
}
