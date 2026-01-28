#include <iostream>
using namespace std;

//跳跃表是对有序链表的扩展，通过引入多层链表来提高查询效率。切记一定是有序的链表的扩展
// 
//跳跃表（Skip List）是一种基于概率的数据结构，它允许快速的搜索、插入和删除操作，时间复杂度为O(logn)
//
//跳跃表相比红黑树,是空间换时间(level 2层开始每一层都会存储重复的数据),因此占用的内容空间比红黑树大

class SkipList {
public:
    SkipList() {
        head_ = new HeadNode(1);
    }
    //释放所有节点资源
    ~SkipList() {
        int level = head_->level_;
        for (int i = 0; i < level; i++) {
            Node* cur = head_->next_;
            while (cur != nullptr) {
                Node* tmp = cur->next_;
                delete cur;
                cur = tmp;
            }
            cur = head_;
            head_ = static_cast<HeadNode*>(head_->down_);
            delete cur;
        }
    }
    //跳跃表数据的搜索
    //        Top  
    // Level3 -1      21    37       119 
    // Level2 -1 7    21    37 71    119     
    // Level1 -1 7 14 21 32 37 71 85 119
    //
    bool find(int data) {
        Node* pre = head_;
        Node* cur = pre->next_;
        for (;;) {
            if (cur != nullptr) {
                if (cur->data_ < data) {
                    //如果当前节点的值小于目标值，说明目标值可能在当前节点的右侧,因此将pre和cur向右移动,继续查找
                    pre = cur;
                    cur = cur->next_;
                    continue;
                }
                else if (cur->data_ == data) {
                    //当前节点的值等于目标值,则说明找到了目标值,返回true表示找到了
                    return true;
                }
            }
            // 当cur==nullptr时,判断下一层是否也到末尾
            if (pre->down_ == nullptr) {
                break;//若pre->down_ == nullptr,则表示已经遍历到第一层末尾
            }
            pre = pre->down_;
            cur = pre->next_;
        }
        return false;
    }
    //思考上述跳跃表查询为什么没有cur->data_ > data 的情况？
    //隐含处理：
    //当 cur->data_ > data 时，说明目标值应该在当前节点的左侧。
    //由于 pre 是 cur 的前驱节点，且 pre->data_ < data（因为 pre 是上一个小于 data 的节点），所以目标值应该在 pre 和 cur 之间。
    //此时，代码会进入 cur == nullptr 的逻辑，向下移动到下一层继续查找。
    //跳跃表的性质：
    //跳跃表的高层链表是低层链表的子集，高层链表中的节点数量较少。
    //当 cur->data_ > data 时，说明在当前层已经无法继续向右查找，因此需要向下移动到下一层，缩小查找范围。
    //层 3: 1 -------------------------------- > 9
    //层 2: 1 ------------ > 5 ------------ > 9
    //层 1: 1 ---> 3 ---> 5 ---> 7 ---> 9
    //层 0: 1 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 9
    //查找目标值 4：
    //层3：
    //   cur->data_ = 1，1 < 4，向右移动。
    //   cur->data_ = 9，9 > 4，向下移动到层 2。
    //层2：
    //   cur->data_ = 1，1 < 4，向右移动。
    //   cur->data_ = 5，5 > 4，向下移动到层 1。
    //层1：
    //   cur->data_ = 1，1 < 4，向右移动。
    //   cur->data_ = 3，3 < 4，向右移动。
    //   cur->data_ = 5，5 > 4，向下移动到层 0。
    //层0：
    //   cur->data_ = 3，3 < 4，向右移动。
    //   cur->data_ = 4，4 == 4，找到目标值，返回 true。

    //跳跃表插入数据
    void add(int data) {
        //首先查找数据是否存在,数据存在直接返回
        if (find(data))
            return;
        //抛硬币,data数据添加几层
        int level = getLevel();
        if (level > head_->level_) {
            //level过大时,SKipList只增加一层
            level = head_->level_ + 1;
            //生成新链表的头结点
            HeadNode* hnode = new HeadNode(level);
            //将其 down_ 指针指向原来的头节点 head_
            hnode->down_ = head_;
            //更新新的头节点
            head_ = hnode;
        }
        //指针数组,用于存储每一层的新节点
        //如果当前层不是最底层（i < level - 1），则将当前层节点的 down_ 指针指向下一层的节点。
        //例子:假设 level = 3，则：
        //    创建 nodeList[2]（第 3 层节点）。
        //    创建 nodeList[1]（第 2 层节点），并将其 down_ 指针指向 nodeList[2]。
        //    创建 nodeList[0]（第 1 层节点），并将其 down_ 指针指向 nodeList[1]。
        Node** nodeList = new Node * [level];
        //从最高层开始,逐层创建新节点
        for (int i = level - 1; i >= 0; i--) {
            nodeList[i] = new Node(data);
            if (i < level - 1) {
                //上面节点的down指针域,存储下面节点的地址
                nodeList[i]->down_ = nodeList[i + 1];
            }
        }
        //假设 level = 3，data = 5，则代码的执行过程如下：
        //    创建 nodeList 数组：
        //    nodeList 是一个包含 3 个元素的数组，每个元素是一个 Node * 指针。
        //    创建第 3 层节点：
        //    nodeList[2] = new Node(5); 。
        //    第 3 层节点没有 down_ 指针。
        //    创建第 2 层节点：
        //    nodeList[1] = new Node(5); 。
        //    将 nodeList[1]->down_ 指向 nodeList[2]（第 3 层节点）。
        //    创建第 1 层节点：
        //    nodeList[0] = new Node(5); 。
        //    将 nodeList[0]->down_ 指向 nodeList[1]（第 2 层节点）。

        //将head指针移动到与新节点层数相同的层
        Node* head = head_;
        //如果跳跃表的层数大于新节点的层数，需要将 head 指针向下移动到与新节点层数相同的层
        //例子:假设跳跃表的最大层数为3,新节点的层数为2，则将head从第3层移动到第2层
        for (int i = head_->level_; i > level; i--) {
            head = head->down_;
        }

        //head指向要插入节点的链表
        Node* pre = head;
        Node* cur = pre->next_;
        for (int i = 0; i < level; i++) {
            while (cur != nullptr && cur->data_ < data) {
                pre = cur;
                cur = cur->next_;
            }
            //新节点插入到pre和cur的中间
            nodeList[i]->next_ = cur;
            pre->next_ = nodeList[i];
            pre = pre->down_;
            if (pre != nullptr)
                cur = pre->next_;
        }
        delete[]nodeList;
        nodeList = nullptr;
    }
    //删除操作
    void remove(int data) {
        Node* pre = head_;
        Node* cur = pre->next_;
        for (;;) {
            if (cur != nullptr) {
                if (cur->data_ < data) {
                    pre = cur;
                    cur = cur->next_;
                    continue;
                }
                else if (cur->data_ == data) {
                    // 删除cur指向的节点
                    pre->next_ = cur->next_;
                    delete cur;
                }
            }
            if (pre->down_ == nullptr) {
                break;
            }
            pre = pre->down_;
            // cur == nullptr 当前层没有data节点
            if (head_->next_ == nullptr) {
                delete head_;
                head_ = static_cast<HeadNode*>(pre);
            }
            cur = pre->next_;
        }
    }

    // 数据打印操作
    void show() const {
        Node* head = head_;
        while (head != nullptr) {
            Node* cur = head->next_;
            while (cur != nullptr) {
                cout << cur->data_ << " ";
                cur = cur->next_;
            }
            cout << endl;
            head = head->down_;
        }
        cout << endl;
    }

private:
    //通过抛硬币的方式随机生成一个层数，层数的范围是 1 到 MAX_LEVEL
    //假设 getLevel() 返回 3，则新节点将在第 1、2、3 层插入
    int getLevel() const {
        int level = 1;
        while (rand() % 2 == 1)
            level++;
        return level;
    }
private:
    //普通节点类型
    struct Node {
        Node(int data = int()) :data_(data), next_(nullptr), down_(nullptr) {}
        int data_;  //数据域
        Node* next_;//指向同一层后一个节点的指针域
        Node* down_;//指向下一层相同节点的指针域
    };
    //跳跃表的头结点类型
    struct HeadNode :public Node {
        HeadNode(int level) :level_(level) {}
        int level_;//跳跃表层数
    };
private:
    HeadNode* head_;//指向调表最上面一层链表的头节点
};

int main()
{
    SkipList list;
    srand(time(nullptr));
    for (int i = 0; i < 20; i++) {
        list.add(rand() % 100);
    }
    list.add(50);
    list.show();
    list.remove(50);
    list.show();
    return 0;
}
