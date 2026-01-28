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

};

bool IsLinkHasCircle(Node* head, int& val) {
    Node* fast = head;
    Node* slow = head;
    while (fast != nullptr && fast->m_next != nullptr) {
        slow = slow->m_next;
        fast = fast->m_next->m_next;
        if (slow == fast) {//快慢指针再次相遇，即链表存在环
            fast = head;
            while (fast != slow) {//找到入口节点
                slow = slow->m_next;
                fast = fast->m_next;
            }
            val = slow->m_data;
            return true;
        }
    }
    return false;
}

int main()
{
    Node head;
    Node n1(25), n2(67), n3(32), n4(18);
    head.m_next = &n1;
    n1.m_next = &n2;
    n2.m_next = &n3;
    n3.m_next = &n4;
    n4.m_next = &n2;

    int val;
    if (IsLinkHasCircle(&head, val))
    {
        cout << "链表存在环，环的入口节点是：" << val << endl;
    }
}

