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
        while (p!= nullptr) {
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
};

int main()
{
    Clink link;
    for (int i = 0; i < 10; i++)
    {
        int val = rand() % 100;
        link.InsertHead(val);
        cout << val << " ";
    }
    cout << endl;

    link.InsertTail(999);
    link.InsertHead(666);
    link.InsertHead(888);
    link.Show();
    link.RemoveAll(999);
    link.Show();
}


// 特点:每一个节点都是在堆内存上独立new出来的，节点内存不连续
// 优点:
//      1.内存利用率高，不需要大块的连续内存
//      2.插入和删除节点不需要移动其他节点，删除复杂度为O(1)
//      3.不需要专门的进行扩容操作
// 缺点:
//      1.内存占用量大，每一个节点多出存放地址的空间
//      2.节点内存不连续，无法进行内存随机访问
//      3.链表搜索效率不高，只能从节点开始逐节点遍历O(n) 
// 
// 
// 
//