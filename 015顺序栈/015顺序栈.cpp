// 015顺序栈.cpp
#include <iostream>
using namespace std;

//一般直接使用C++容器适配器 stack
class SeqStack {
public:
    SeqStack(int size = 10) :m_top(0), m_cap(size) {
        m_pStack = new int[m_cap];
    }
    ~SeqStack() {
        delete[] m_pStack;
        m_pStack = nullptr;
    }
public:
    // 入栈
    void push(int val) {
        if (m_top == m_cap) {
            expand(2 * m_cap);
        }
        m_pStack[m_top++] = val;
    }
    // 出栈
    void pop() {
        if (m_top == 0)
            throw "Stack is empty!";//表示栈空触发异常
        m_top--;
    }
    // 获取栈顶元素
    int top() const {
        if (m_top == 0) 
            throw "Stack is empty!";
        return m_pStack[m_top - 1];
    }
    // 判断栈是否为空
    bool empty() const {
        return m_top == 0;
    }
    // 获取栈的大小
    int size() const { 
        return m_top; 
    }
private:
    void expand(int size) {
        int* p = new int[size];
        memcpy(p, m_pStack, m_top * sizeof(int));
        //将 m_pStack 中的数据（当前栈中的所有元素）拷贝到新创建的数组 p 中
        delete[] m_pStack;
        m_pStack = p;//指向新内存
        m_cap = size;
    }
private:
    int* m_pStack;
    int m_top;    // 栈顶位置
    int m_cap;    // 栈空间大小
};

int main()
{
    int arr[] = { 12,4,56,7,89,31,53,75 };
    SeqStack s;
    for (int v : arr) {
        s.push(v);
    }
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
}

