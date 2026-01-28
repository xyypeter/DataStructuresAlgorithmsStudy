// 013双向链表.cpp 
#include <iostream>
using namespace std;

//定义双向链表的节点类型
struct Node {
    Node(int data = 0) :m_data(data), m_next(nullptr), m_pre(nullptr) {}
    int m_data;  //数据域
    Node* m_next;//指向下一个节点
    Node* m_pre; //指向前一个节点
};

//双向链表
class DoubleLink {
public:
    DoubleLink() { m_head = new Node(); }
    ~DoubleLink() {
        Node* p = m_head;
        while (p != nullptr) {
            m_head = m_head->m_next;
            delete p;
            p = m_head;
        }
    }
    //头插法
    void InsertHead(int val){
        Node* node = new Node(val);
        node->m_next = m_head->m_next;
        node->m_pre = m_head;
        if (m_head->m_next != nullptr){  //解决只有头结点，没有有效节点的情况
            m_head->m_next->m_pre = node;
        }
        m_head->m_next = node;
    }

    //尾插法 
    void InsertTail(int val) {
        Node* p = m_head;
        while (p->m_next != nullptr) {
            p = p->m_next;
        }
        //此时指向尾节点
        Node* node = new Node(val);
        node->m_pre = p;
        p->m_next = node;
    }

    //节点删除
    void Remove(int val) {
        Node* p = m_head->m_next;
        while (p != nullptr) {
            if (p->m_data == val) {
                p->m_pre->m_next = p->m_next;
                //考虑正好是尾节点的情况,需要考虑判空，是否需要指向前驱节点
                if (p->m_next != nullptr) {
                    p->m_next->m_pre = p->m_pre;
                }
                delete p;
                return;
            }
            else {
                p = p->m_next;
            }
        }
    }

    // 节点搜索
    bool Find(int val)
    {
        Node* p = m_head->m_next;
        while (p != nullptr)
        {
            if (p->m_data == val)
            {
                return true;
            }
            else
            {
                p = p->m_next;
            }
        }
        return false;
    }

    // 链表节点输出
    void Show(){
        Node* p = m_head->m_next;
        while (p != nullptr) {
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
    DoubleLink dlink;
    dlink.InsertHead(100);
    dlink.InsertTail(20);
    dlink.InsertTail(12);
    dlink.InsertTail(78);
    dlink.InsertTail(32);
    dlink.InsertTail(7);
    dlink.InsertTail(90);
    dlink.Show();
    dlink.InsertHead(200);
    dlink.Show();
    dlink.Remove(200);
    dlink.Show();
    dlink.Remove(90);
    dlink.Show();
    dlink.Remove(78);
    dlink.Show();

    int result = dlink.Find(100);
    cout << result << endl;
}
