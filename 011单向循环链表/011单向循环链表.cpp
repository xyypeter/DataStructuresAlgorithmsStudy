// 011单向循环链表
#include <iostream>
#include <stdlib.h>
#include <time.h>
using namespace std;
class CircleLink
{
public:
    CircleLink() {
        m_head = new Node();
        m_tail = m_head;
        m_head->m_next = m_head;
    }
    ~CircleLink() {
        Node* p = m_head->m_next;
        while (p != m_head) {
            m_head->m_next = p->m_next;
            delete p;
            p = m_head->m_next;
        }
        delete m_head;
    }

    //对比单向链表
    //Node* p = m_head;
    //while (p != nullptr) {
    //    m_head = m_head->next;
    //    delete p;
    //    p = head;
    //}

    //尾插法 时间复杂度O(1)
    void InsertTail(int val) {
        Node* node = new Node(val);
        node->m_next = m_tail->m_next;//也可以写为node->m_next=m_head;
        m_tail->m_next = node;
        m_tail = node;//更新m_tail指针指向新的尾节点
    }

    //头插法
    void InsertHead(int val) {
        Node* node = new Node(val);
        node->m_next = m_head->m_next;
        m_head->m_next = node;
        if (node->m_next == m_head) {//注意此种情况的存在
            m_tail = node;
        }
    }

    //删除节点
    void Remove(int val) {
        Node* q = m_head;
        Node* p = m_head->m_next;
        while (p != m_head) {
            if (p->m_data == val) {
                q->m_next = p->m_next;
                delete p;
                if (q->m_next == m_head) {
                    m_tail = q;//假如删除的是尾节点，需要将尾节点指针移动
                }
                return;
            }
            else {
                q = p;
                p = p->m_next;
            }
        }
    }

    //查找指定节点
    bool Find(int val) const {
        Node* p = m_head->m_next;
        while (p != m_head) {
            if (p->m_data == val) {
                return true;
            }
        }
        return false;
    }
    //打印链表
    void Show() const {
        Node* p = m_head->m_next;
        while (p != m_head) {
            cout << p->m_data << " ";
            p = p->m_next;
        }
        cout << endl;
    }

private:
    struct Node {
        Node(int data = 0) :m_data(data), m_next(nullptr) {}
        int m_data;
        Node* m_next;
    };
    Node* m_head;
    Node* m_tail;
};


int main()
{
    CircleLink clink;
    clink.InsertHead(100);
    clink.Show();
    clink.InsertHead(999);
    clink.Show();
    for (int i = 0; i < 10; i++){
        clink.InsertTail(rand() % 100);
    }
    clink.Show();

    clink.InsertTail(200);
    clink.Show();

    clink.Remove(200);
    clink.Show();

    clink.InsertTail(300);
    clink.Show();
}

