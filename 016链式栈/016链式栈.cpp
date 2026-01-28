// 016链式栈.cpp
#include <iostream>
using namespace std;

class LinkStack {
public:
    LinkStack() :m_size(0) {
        m_head = new Node;
    }
    ~LinkStack() {
        Node* p = m_head;
        while (p != nullptr) {
            m_head = m_head->m_next;
            delete p;
            p = m_head;
        }
    }
public:
    // 入栈O(1)<==>类似于头插法，把链表头节点后面的第一个有效节点（m_head->m_next）的位置，当作栈顶位置
    void push(int val) {
        Node* node = new Node(val);
        node->m_next = m_head->m_next;
        m_head->m_next = node;
        //模拟如下
        //head->1
        //head->2->1
        m_size++;
    }
    // 出栈O(1)
    void pop() {
        if (m_head->m_next == nullptr)
            throw "Stack is empty!";
        Node* p = m_head->m_next;
        m_head->m_next = p->m_next;
        delete p;
        m_size--;
    }
    // 获取栈顶元素
    int top() const{
        if (m_head->m_next == nullptr)
            throw "Satck is empty!";
        return m_head->m_next->m_data;
    }
    // 链栈判空
    bool empty() const {
        return m_head->m_next == nullptr;
    }
    // 返回栈元素个数
    int size() const {
        return m_size;
    }
private:
    struct Node {
        Node(int data = 0) :m_data(data), m_next(nullptr) {}
        int m_data;
        Node* m_next;
    };
    Node* m_head;
    int m_size;  //用于返回栈元素个数，因为过程中没有记录元素个数，最终返回需要遍历链表时间复杂度为O(n)，有此变量O(1)
};

int main()
{
    int arr[] = { 12,4,56,7,89,31,53,75 };
    LinkStack s;
    for (int v : arr) { 
        s.push(v);
    }
    cout << s.size() << endl;
    while (!s.empty()) {
        cout << s.top() << " ";
        s.pop();
    }
    cout << endl;
    cout << s.size() << endl;
}
