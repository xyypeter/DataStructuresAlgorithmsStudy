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

//判断两个链表是否相交，如果相交，返回相交节点的值
bool IsLinkHasMerage(Node* head1, Node* head2, int& val) {
    int cnt1 = 0, cnt2 = 0;
    Node* p = head1->m_next;
    Node* q = head2->m_next;
    while (p != nullptr) {
        cnt1++;
        p = p->m_next;
    }
    while (q != nullptr) {
        cnt2++;
        q = q->m_next;
    }
    p = head1;
    q = head2;
    if (cnt1 > cnt2) {
        int offset = cnt1 - cnt2;
        while (offset-- > 0) {
            p = p->m_next;
        }
    }
    else {
        int offset = cnt2 - cnt1;
        while (offset-- > 0) {
            q = q->m_next;
        }
    }
    while (p != nullptr && q != nullptr) {
        if (p == q) {
            val = p->m_data;
            return true;
        }
        p = p->m_next;
        q = q->m_next;
    }
    return false;
}



int main()
{
    Node head1;
    Node n1(25), n2(67), n3(32), n4(18);
    head1.m_next = &n1;
    n1.m_next = &n2;
    n2.m_next = &n3;
    n3.m_next = &n4;

    Node head2;
    Node n5(31);
    head2.m_next = &n5;
    n5.m_next = &n1;

    int val;
    if (IsLinkHasMerage(&head1, &head2, val))
    {
        cout << "链表相交，相交节点是：" << val << endl;
    }
}

