// 021链式队列
#include <iostream>
using namespace std;

class LinkQueue {
public:
    LinkQueue() {
        m_head = new Node();
        m_head->m_next = m_head;
        m_head->m_pre = m_head;
    }
    ~LinkQueue() {
        Node* p = m_head->m_next;
        while (p != m_head) {
            m_head->m_next = p->m_next;
            p ->m_next->m_pre = m_head;
            delete p;
            p = m_head->m_next;
        }
        delete m_head;
        m_head = nullptr;
    }
    // 入队操作(队尾进)
    void push(int val) {
        Node* node = new Node(val);
        node->m_next = m_head;
        node->m_pre = m_head->m_pre; //m_head->m_pre表示末尾节点
        m_head->m_pre->m_next = node;//末尾节点的下一个节点尾node
        m_head->m_pre = node;        //head的前一个节点尾node  
    }
    // 出队操作(队头出)
    void pop() {
        Node* p = m_head->m_next;
        m_head->m_next = p -> m_next;
        p->m_next->m_pre = m_head;
        delete p;
    }
    // 获取队头元素
    int front() const {
        if (m_head->m_next == m_head) {
            throw "queue is empty!";
        }
        return m_head->m_next->m_data;
    }
    // 获取队尾元素
    int back() const {
        if (m_head->m_next == m_head) {
            throw "queue is empty!";
        }
        return m_head->m_pre->m_data;
    }
    // 判空
    bool empty() const {
        return m_head->m_next == m_head;
    }

private:
    struct Node {
        Node(int data=0) :m_data(data), m_next(nullptr), m_pre(nullptr) {}
        int m_data;
        Node* m_next;
        Node* m_pre;
    };
    Node* m_head;//指向头结点
};

int main()
{
    int arr[] = { 12,4,56,7,89,31,53,75 };
    LinkQueue que;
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
    while (!que.empty()) {
        cout << "m_front=" << que.front() << " m_rear=" << que.back() <<endl;
        que.pop();
    }
}

