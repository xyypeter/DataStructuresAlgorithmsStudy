//问题:
//    给定两个非负整数，它们以链表的形式表示，节点按照逆序的方式存储，其中每个节点包含一个数字，
//    编写一个函数，接收两个表示非负整数的链表和作为输入参数，返回一个新的链表，表示它们的和，除了0以外，不会以0开头
// 
//示例:
//    输入:l1=[2,4,3]
//         l2=[5,6,4]
//    输出:[7,0,8],因为[3,4,2]+[4,6,5]=807 
//

#include <iostream>
using namespace std;

//链表结构体
struct ListNode {
    int val;
    ListNode* next;
    ListNode() :val(0), next(nullptr) {}
    ListNode(int x) :val(x), next(nullptr) {}
    ListNode(int x, ListNode* next) :val(x), next(next) {}
};

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* resultHead = new ListNode;
        ListNode* tempPtr = resultHead;//移动指针
        bool carry = false;
        while (l1 || l2) {
            int nodeSum = 0;
            if (l1) {
                nodeSum += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                nodeSum += l2->val;
                l2 = l2->next;
            }
            if (carry)
                ++nodeSum;
            tempPtr->next = new ListNode(nodeSum % 10);
            tempPtr = tempPtr->next;
            carry = nodeSum >= 10 ? true : false;
        }
        //if (carry) {
        //    tempPtr->val = 1;
        //}
        //修改上述错误：上述情况没有考虑到进位情况，假设有如下情况
        //l1: 9 -> 9 -> 9  
        //l2 : 1         
        //直接修改 tempPtr->val = 1 会导致最后一个节点的值被覆盖(例如 0 -> 0 -> 1),而非正确添加新节点 0 -> 0 -> 0 -> 1
        if (carry) {
            tempPtr->next = new ListNode(1);
        }
        return resultHead->next;
    }
};

class SolutionTest {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* resultHead = new ListNode;
        ListNode* tempPtr = resultHead;//表示移动指针
        bool carry = false;
        while (l1 || l2) {
            int nodeSum = 0;
            if (l1) {
                nodeSum += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                nodeSum += l2->val;
                l2 = l2->next;
            }
            if (carry)
                ++nodeSum;
            tempPtr->next = new ListNode(nodeSum % 10);
            tempPtr = tempPtr->next;
            carry = nodeSum >= 10 ? true : false;
        }
        if (carry) {
            tempPtr->next = new ListNode(1);
        }
        return resultHead->next;
    }
};

//链表内容的打印
void printList(ListNode* node) {
    while (node != nullptr) {
        cout << node->val;
        if (node->next != nullptr) {
            cout << "->";
        }
        node = node->next;
    }
    cout << endl;
}

int main() {
    ListNode* l1 = new ListNode(2, new ListNode(4, new ListNode(3)));
    ListNode* l2 = new ListNode(5, new ListNode(6, new ListNode(4)));
    //ListNode* l1 = new ListNode(9, new ListNode(9, new ListNode(9)));
    //ListNode* l2 = new ListNode(1);
    Solution solution;
    ListNode* result = solution.addTwoNumbers(l1, l2);
    printList(l1);
    printList(l2);
    printList(result);
    while (result != nullptr) {//释放链表内存
        ListNode* tmp = result;
        result = result->next;
        delete tmp;
    }
    return 0;
}

