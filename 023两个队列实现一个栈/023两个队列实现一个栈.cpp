// 023两个队列实现一个栈
#include <iostream>
#include <queue>
using namespace std;

class MyStack {
public:
    queue<int> queue1;
    queue<int> queue2;
    MyStack() {}
    void push(int x) {
        queue2.push(x);                  // 把元素压入 queue2
        while (!queue1.empty()) {
            queue2.push(queue1.front()); // 把 queue1 中的所有元素依次放入 queue2
            queue1.pop();                // 删除 queue1 中的元素
        }
        swap(queue1, queue2);            // 交换 queue1 和 queue2，queue1 中保存的是栈中的元素,queue2变空
    }
    int pop() {
        int r = queue1.front();          // 获取queue1的对头元素，即栈顶元素
        queue1.pop();                    // 移除queue1的队友元素
        return r;
    }
    int top() {
        int r = queue1.front();          // 获取 queue1 的队头元素，即栈顶元素
        return r;
    }
    bool empty() {
        return queue1.empty();           // 如果 queue1 为空，则栈为空
    }
};

int main() {
    // 创建一个栈对象
    MyStack stack;
    // 测试 push 操作
    stack.push(10);
    stack.push(20);
    stack.push(30);
    // 测试 top 操作
    cout << "Top element: " << stack.top() << endl; // 期望输出 30
    // 测试 pop 操作
    cout << "Popped element: " << stack.pop() << endl; // 期望输出 30
    cout << "Top element after pop: " << stack.top() << endl; // 期望输出 20
    // 测试 push 操作
    stack.push(40);
    cout << "Top element after pushing 40: " << stack.top() << endl; // 期望输出 40
    // 测试 empty 操作
    cout << "Is the stack empty? " << (stack.empty() ? "Yes" : "No") << endl; // 期望输出 No
    // 测试 pop 操作
    cout << "Popped element: " << stack.pop() << endl; // 期望输出 40
    cout << "Popped element: " << stack.pop() << endl; // 期望输出 20
    cout << "Popped element: " << stack.pop() << endl; // 期望输出 10
    // 测试 empty 操作
    cout << "Is the stack empty after popping all elements? " << (stack.empty() ? "Yes" : "No") << endl; // 期望输出 Yes
    return 0;
}