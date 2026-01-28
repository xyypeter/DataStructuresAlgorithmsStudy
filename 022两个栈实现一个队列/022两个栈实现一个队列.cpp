// 022两个栈实现一个队列
#include <iostream>
#include <stack>
using namespace std;

class MyQueue {
private:
    stack<int> inStack, outStack;
    void in2out() {
        while (!inStack.empty()) {
            outStack.push(inStack.top());//将inStack的栈顶元素压入outStack中
            inStack.pop();                 //移除inStack的栈顶元素
        }
    }
public:
    MyQueue() {}
    //入队
    void push(int x) {
        inStack.push(x);
    }
    //出队
    int pop() {
        if (outStack.empty()) {
            in2out();
        }
        int x = outStack.top();
        outStack.pop();
        return x;
    }
    //查看队首元素
    int peek() {
        if (outStack.empty()) {
            in2out();
        }
        return outStack.top();
    }
    //检查队空
    bool empty() {
        return inStack.empty() && outStack.empty();
    }
};

int main() {
    // 创建一个队列对象
    MyQueue queue;
    // 测试入队操作
    queue.push(1);
    queue.push(2);
    queue.push(3);
    // 测试队列是否为空
    cout << "Is queue empty? " << (queue.empty() ? "Yes" : "No") << endl;
    // 测试队首元素
    cout << "Peek front: " << queue.peek() << endl;
    // 测试出队操作
    cout << "Pop front: " << queue.pop() << endl;
    // 测试出队后的队首元素
    cout << "Peek front after pop: " << queue.peek() << endl;
    // 出队剩余元素
    cout << "Pop front: " << queue.pop() << endl;
    cout << "Pop front: " << queue.pop() << endl;
    // 再次测试队列是否为空
    cout << "Is queue empty? " << (queue.empty() ? "Yes" : "No") << endl;
    return 0;
}

