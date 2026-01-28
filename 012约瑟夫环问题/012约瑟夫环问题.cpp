// 012约瑟夫环问题.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。

#include <iostream>
using namespace std;

struct Node {
    Node(int data = 0) :m_data(data), m_next(nullptr) {}
    int m_data;
    Node* m_next;
};

//约瑟夫环的问题->不带头结点的单项循环链表应用
void Joseph(Node* head, int k, int m) {
    Node* p = head;
    Node* q = head;
    // 第一步：将q遍历至最后一个节点，保持q是p的前一个节点
    while (q->m_next != head) {
        q = q->m_next;
    }
    // 第二步：从第K个开始报数
    for (int i = 1; i < k; i++) {
        q = p;
        p = p->m_next;
    }
    // 第三步：p已经指向第K个人，开始报数
    for (;;) {
        for (int i = 1; i < m; i++) {
            q = p;
            p = p->m_next;
        }
        // 第四步：找到第m个人，开始删除
        cout << p->m_data << " ";
        if (p == q) {//表明已经剩下最后一个节点
            delete p;
            break;
        }
        q->m_next = p->m_next;
        delete p;
        p = q->m_next;
    }
}

int main()
{
    Node* head = new Node(1);
    Node* n2 = new Node(2);
    Node* n3 = new Node(3);
    Node* n4 = new Node(4);
    Node* n5 = new Node(5);
    Node* n6 = new Node(6);
    Node* n7 = new Node(7);
    Node* n8 = new Node(8);

    head->m_next = n2;
    n2->m_next = n3;
    n3->m_next = n4;
    n4->m_next = n5;
    n5->m_next = n6;
    n6->m_next = n7;
    n7->m_next = n8;
    n8->m_next = head;

    Joseph(head, 1, 5);
}
