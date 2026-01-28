#include <iostream>
using namespace std;

//定义双向链表的节点类型
struct Node {
    Node(int data = 0) :m_data(data), m_next(nullptr), m_pre(nullptr) {}
    int m_data;  //数据域
    Node* m_next;//指向下一个节点
    Node* m_pre; //指向前一个节点
};

class DoubleCircleLink {
public:
    DoubleCircleLink() {
        m_head = new Node();
        m_head->m_next = m_head;
        m_head->m_pre = m_head;
    }
    ~DoubleCircleLink() {
        Node* p = m_head->m_next;
        while (p != m_head) {
            m_head->m_next = p->m_next;
            p->m_next->m_pre = m_head;
            delete p;
            p=m_head->m_next;//让p重新指向第一个节点，进行删除
        }
        delete m_head;
        m_head = nullptr;
    }
    //头插法 O(1)
    void InsertHead(int val) {
        Node* node = new Node(val);
        node->m_next = m_head->m_next;
        node->m_pre = m_head;
        m_head->m_next->m_pre = node;
        m_head->m_next = node;
    }
    //尾插法 O(1)
    void InsertTail(int val) {
        Node* p = m_head->m_pre;//此时P指向尾节点
        Node* node = new Node(val);
        node->m_pre = p;
        p->m_next = node;
        node->m_next = m_head;
        m_head->m_pre = node;
    }
    //节点删除
    void Remove(int val) {
        Node* p = m_head->m_next;
        while (p != m_head) {
            if (p->m_data == val) {
                //删除p指向的节点
                p->m_pre->m_next = p->m_next;
                p->m_next->m_pre = p->m_pre;
                delete p;
                return;
            }
            else {
                p = p->m_next;
            }
        }
    }
    //节点搜索
    bool Find(int val) {
        Node* p = m_head->m_next;
        while (p != m_head) {
            if (p->m_data == val) {
                return true;
            }
            else {
                p = p->m_next;
            }
        }
        return false;
    }
    //链表节点输出
    void Show() {
        Node* p = m_head->m_next;
        while (p != m_head) {
            cout << p->m_data << " ";
            p = p->m_next;
        }
        cout << endl;
    }

private:
    Node* m_head;
};


int main()
{
    DoubleCircleLink dlink;
    dlink.InsertHead(100);//头插100
    dlink.InsertTail(20);
    dlink.InsertTail(12);
    dlink.InsertTail(78);
    dlink.InsertTail(32);
    dlink.InsertTail(7);
    dlink.InsertTail(90);
    dlink.Show();
    dlink.InsertHead(200);//头插200
    dlink.Show();
    dlink.Remove(200);
    dlink.Show();
    dlink.Remove(90);
    dlink.Show();
    dlink.Remove(78);
    dlink.Show();
}

