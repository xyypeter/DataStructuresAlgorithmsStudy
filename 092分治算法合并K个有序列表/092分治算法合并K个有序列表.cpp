//合并k个有序链表 
//

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//创建链表结构体
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) :val(x), next(nullptr) {}
};

ListNode* init_link(initializer_list<int> list) {
    //std::initializer_list<T> 是一个标准库模板类，用于封装由大括号 {} 包围的同类型元素列表
    //底层实现原理:编译器会将{a,b,c}这样的链表初始化
    //1.自动构造一个临时数组存储元素
    //2.生成 initializer_list 对象（包含数组指针和长度）
    //3.传递给目标函数或构造函数
    ListNode* head = nullptr;
    ListNode* p = nullptr;
    for (int v : list) {
        if (head == nullptr) {
            head = new ListNode(v);
            p = head;
        }else {
            p->next = new ListNode(v);
            p = p->next;
        }
    }
    return head;
}

void deleteListNode(ListNode* head) {
    while (head != nullptr) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

ListNode* mergeTwoLink(ListNode* p1, ListNode* p2) {
    ListNode* head = nullptr;
    if (p1 == nullptr) {
        return p2;
    }
    if (p2 == nullptr) {
        return p1;
    }
    if (p1->val) {
        head = p2;
        p2 = p2->next;
    }else {
        head = p1;
        p1 = p1->next;
    }
    ListNode* p = head;
    while (p1 != nullptr && p2 != nullptr) {
        if (p1->val > p2->val) {
            p->next = p2;
            p = p2;
            p2 = p2->next;
        }else {
            p->next = p1;
            p = p1;
            p1 = p1->next;
        }
    }
    if (p1 != nullptr) {
        p->next = p1;
    }
    if (p2 != nullptr) {
        p->next = p2;
    }
    return head;
}

ListNode* mergeLink(vector<ListNode*>& vlink, int i, int j) {
    if (i >= j) {
        return vlink[i];
    }
    int mid = (i + j) / 2;
    ListNode* left = mergeLink(vlink, i, mid);
    ListNode* right = mergeLink(vlink, mid + 1, j);
    return mergeTwoLink(left, right);
}

int main(){
    ListNode* p1 = init_link({ 3, 6, 8 });
    ListNode* p2 = init_link({ 2, 4 });
    ListNode* p3 = init_link({ 1, 5, 9 });
    ListNode* p4 = init_link({ 0, 7 });
    ListNode* p5 = init_link({ 10 });
    vector<ListNode*> vlink;
    vlink.push_back(p1);
    vlink.push_back(p2);
    vlink.push_back(p3);
    vlink.push_back(p4);
    vlink.push_back(p5);
    ListNode* p = mergeLink(vlink, 0, vlink.size() - 1);
    for (ListNode* c = p; c != nullptr; c = c->next) {
        cout << c->val << " ";
    }
    cout << endl;
    return 0;
}


