#include <iostream>
using namespace std;
//节点类型
struct Node {
    int m_data;
    Node* m_next;
    Node(int data = 0) :m_data(data), m_next(nullptr) {}
};

class Clink {
public:
    Clink() {
        m_head = new Node();//m_head初始化，指向头结点
    }
    ~Clink() {
        Node* p = m_head;
        while (p->m_next != nullptr) {
            m_head = m_head->m_next;
            delete p;
            p = m_head;
        }
        m_head = nullptr;
    }
    //尾插法
    void InsertTail(int val) {
        // 首先需要找到尾节点
        Node* p = m_head;
        while (p->m_next != nullptr) {
            p = p->m_next;
        }
        // 创建新的节点
        Node* node = new Node(val);
        p->m_next = node;
    }
    //头插法
    void InsertHead(int val) {
        Node* node = new Node(val);
        node->m_next = m_head->m_next;
        m_head->m_next = node;
    }
    //链表节点的删除
    void Remove(int val) {
        Node* q = m_head;
        Node* p = m_head->m_next;
        while (p != nullptr) {
            if (p->m_data = val) {
                q->m_next = p->m_next;
                delete p;
                return;
            }
            else {
                q = p;
                p = p->m_next;
            }
        }
    }
    //删除多个节点
    void RemoveAll(int val) {
        Node* q = m_head;
        Node* p = m_head->m_next;
        while (p != nullptr) {
            if (p->m_data == val) {
                q->m_next = p->m_next;
                delete p;
                p = q->m_next;
            }
            else {
                q = p;
                p = p->m_next;
            }
        }
    }
    // 搜索list O(n) 数组的搜索，数组的随机访问arr[i] O(1)
    bool Find(int val) {
        Node* p = m_head->m_next;
        while (p != nullptr) {
            if (p->m_data == val) {
                return true;
            }
            else {
                p = p->m_next;
            }
        }
        return false;
    }
    //链表打印
    void Show() {
        Node* p = m_head->m_next;
        while (p != nullptr) {
            cout << p->m_data << " -> ";
            p = p->m_next;
        }
        cout << endl;
    }
private:
    Node* m_head;
    friend void MergeLink(Clink& link1, Clink& link2);
};

void MergeLink(Clink& link1, Clink& link2) {
    Node* p = link1.m_head->m_next;
    Node* q = link2.m_head->m_next;
    Node* last = link1.m_head;
    link2.m_head->m_next = nullptr;
    while (p != nullptr && q != nullptr) {
        if (p->m_data < q->m_data) {
            last->m_next = p;
            p = p->m_next;
            last = last->m_next;
        }
        else {
            last->m_next = q;
            q = q->m_next;
            last = last->m_next;
        }
    }
    //处理一方先结束的情况
    if (p != nullptr) {
        last->m_next = p;
    }
    else {
        last->m_next = q;
    }
}


int main()
{
    Clink link1;
    Clink link2;
    for (int i = 0; i < 10; i++)
    {
        link1.InsertHead(i);
    }
    cout << endl;
    link1.Show();

    for (int i = 10; i < 20; i++)
    {
        link2.InsertHead(i);
    }
    cout << endl;
    link2.Show();
    MergeLink(link1, link2);
    link1.Show();
    link2.Show();
}

