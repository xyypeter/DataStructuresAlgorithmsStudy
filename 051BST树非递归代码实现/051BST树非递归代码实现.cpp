// 051BST树非递归代码实现
#include <iostream>
#include <queue>
#include <functional>
#include <stack>
#include <queue>
using namespace std;

//BST树代码实现
template<typename T,typename Compare=less<T>>//typename Compare=less<T>表示比较函数的类型
class BSTree {
public:
    BSTree() :root_(nullptr) {}
    ~BSTree() {
        clear(root_);  // 析构时释放所有节点
    }
    //非递归插入操作，理论如下
    //BST如果为空，root生成新的节点
    //BST不为空，从根节点开始比较，找到合适的位置，生成新的节点，并把节点的地址写入父节点相应的地址域当中
    void n_insert(const T& val) {
        if (root_ == nullptr) {    //当树为空，生成根节点
            root_ = new Node(val);//堆上分配内存，root_指向堆上的Node对象
            return;
        }
        Node* parent = nullptr;//用于记录节点的父节点(parent是栈上的指针变量，初始化为nullptr)
        Node* cur = root_;     //从根节点开始查找插入位置(cur是栈上的指针变量，初始化为root_)
        while (cur != nullptr) {
            if (!comp_(cur->data_, val)) {//表示小于状态下的节点插入关系
                parent = cur;
                cur = cur->left_;
            }
            else if (comp_(cur->data_, val)) {
                parent = cur;
                cur = cur->right_;
            }
            else {
                return;//如果val等于当前节点的值，直接返回，不需要插入重复的值
            }
        }
        if (val < parent->data_) {
            parent->left_ = new Node(val);
        }
        else {
            parent->right_ = new Node(val);
        }
    }
    //非递归删除节点操作
    //1.如果没有孩子节点，父节点地址域置为nullptr
    //2.有一个孩子节点，孩子写入父节点地址域
    //3.删除的节点有两个孩子，找待删除节点的前驱节点(或者后继节点)，用前驱或后继节点的值把待删除的节点值覆盖掉
    //  然后直接删除前驱或者后继节点就可以了（前驱和后继节点的解释如下）
    //前驱节点:当前节点左子树中值最大的节点
    //后继节点:当前节点右子树中值最小的节点 
    // 
    //操作顺序为：先判断3->接着2->接着1(或者同一处理1和2)
    void n_remove(const T& val) {
        if (root_ == nullptr) {
            return;
        }
        Node* parent = nullptr; //用于记录节点的父节点
        Node* cur = root_;      //遍历节点指向根节点

        while (cur != nullptr) {//查找待删除的节点
            if (!comp_(cur->data_, val) && !comp_(val, cur->data_)){
                break;//找到待删除节点
            }
            parent = cur;//更新父节点
            if (comp_(val, cur->data_)) {
                cur = cur->left_;//小于向左子树查找
            }
            else {
                cur = cur->right_;//大于向右子树查找
            }
        }
        //上述操作完成后，找到待删除节点时，cur 指向待删除节点，而 parent 指向待删除节点的父节点
        if (cur == nullptr) {
            return; // 未找到待删除节点，直接返回
        }
        //假设待删除节点为5，经过上述操作为cur->5   parent->nullptr
        //        5
        //   3         7    
        //2     4          8
        
        // 情况3：待删除节点有两个孩子节点
        if (cur->left_ != nullptr && cur->right_ != nullptr) {
            Node* predecessorParent = cur;    //更新父节点，用于保存前驱节点的父节点   predecessorParent->5
            Node* predecessor = cur->left_;   //前驱节点predecessor，它指向当前节点 cur 的左子树  predecessor->3
            while (predecessor->right_ != nullptr) {
                predecessorParent = predecessor;  //predecessorParent->3
                predecessor = predecessor->right_;//predecessor->4
            }
            // 用前驱节点的值覆盖待删除节点的值
            cur->data_ = predecessor->data_;//将cur->data_(5)赋值为predecessor->data_(4)
            //        4
            //   3         7    
            //2     4           8
            // 删除前驱节点
            if (predecessorParent->left_ == predecessor) {//判断前驱节点 predecessor(4)是否是其父节点predecessorParent(3)的左子节点2
                predecessorParent->left_ = predecessor->left_; //predecessor(4)左子树为空
            }
            else {
                predecessorParent->right_ = predecessor->left_;//predecessor(4)左子树为空
            }
            delete predecessor; // 释放前驱节点内存
            //        4
            //   3         7    
            //2                8
        }
        // 情况2：待删除节点有一个孩子
        //        5
        //   3         7    
        //2     4          8
        //假设删除的为7，cur->7   parent->5
        else if (cur->left_ == nullptr || cur->right_ == nullptr) {
            Node* child = (cur->left_ != nullptr) ? cur->left_ : cur->right_;  // 找到唯一的子节点
            //child->8
            if (parent == nullptr) {
                root_ = child;  // 如果待删除节点是根节点，直接更新根节点
                //情况可能为
                //    4     或者   4
                //3                     7
            }
            else if (parent->left_ == cur) {
                parent->left_ = child;  // 如果待删除节点是左子节点，更新父节点的左指针
            }
            else {
                parent->right_ = child;  // 如果待删除节点是右子节点，更新父节点的右指针
            }
            delete cur;  // 释放待删除节点的内存
        }
        // 情况3：待删除节点没有孩子
        //        5
        //   3         7    
        //2     4          8
        //假设删除的为8，cur->8   parent->7
        else if (cur->left_ == nullptr && cur->right_ == nullptr) {
            if (parent == nullptr) {
                root_ = nullptr;  // 如果待删除节点是根节点，直接将根节点置为 nullptr
            }
            else if (parent->left_ == cur) {
                parent->left_ = nullptr;  // 如果待删除节点是左子节点，更新父节点的左指针为 nullptr
            }
            else {
                parent->right_ = nullptr;  // 如果待删除节点是右子节点，更新父节点的右指针为 nullptr
            }
            delete cur;  // 释放待删除节点的内存
        }
    }
    //非递归查询操作
    bool non_query(const T& val) {
        Node* cur = root_;
        while (cur != nullptr) {
            if (cur->data_ == val) {
                return true;
            }
            else if (comp_(cur->data_, val)) {
                cur = cur->right_;
            }
            else {
                cur = cur->left_;
            }
        }
        return false;
    }
    //非递归的前序遍历(VLR)需要依赖栈结构(先进后出)
    void preOrder() {
        cout << "[非递归]前序遍历:";
        if (root_ == nullptr)
            return;
        stack<Node*> s;
        s.push(root_);
        while (!s.empty()) {
            Node* top = s.top();
            s.pop();
            cout << top->data_ << " "; //V
            if (top->right_ != nullptr){
                s.push(top->right_);   //R(由于栈的特性(先进后厨)，先压右边，否则左子树遍历完成后，无法回朔到右子树)
            }
            if (top->left_ != nullptr){//L
                s.push(top->left_);
            }
        }
        cout << endl;
    }

    //非递归的中序遍历(LVR)需要依赖栈结构
    void inOrder() {
        cout << "[非递归]中序遍历:";
        if (root_ == nullptr)
            return;
        stack<Node*> s;
        Node* cur = root_;
        //while (cur != nullptr) {
        //    s.push(cur);
        //    cur = cur->left_;
        //}
        //while (!s.empty()) {
        //    Node* top = s.top();
        //    s.pop();
        //    cout << top->data_ << " ";
        //    cur = top->right_;
        //    while (cur != nullptr) {
        //        s.push(cur);
        //        cur = cur->left_;
        //    }
        //}
        //优化如下
        while (cur != nullptr || !s.empty()) {
            //将当前节点的所有左子节点入栈
            while (cur != nullptr) {
                s.push(cur);
                cur = cur->left_;
            }
            //访问栈顶节点
            cur = s.top();
            s.pop();
            cout << cur->data_ << " ";
            cur = cur->right_;        //转向右子树
        }
        cout << endl;
    }

    //非递归的后序遍历(LRV)需要依赖栈结构（比较特殊）
    //从根节点开始，将左侧不为空的节点弹出便是V,但是却不能访问，因为V是最后访问的
    //所以采用将LRV变换为VRL,最终逆序输出(双栈操作)
    void postOrder() {
        cout << "[非递归]后序遍历";
        if (root_ == nullptr)
            return;
        stack<Node*> s1;
        stack<Node*> s2;
        s1.push(root_);  //易错操作
        while (!s1.empty()) {
            Node* top = s1.top();
            s1.pop();
            s2.push(top);//V
            if (top->left_ != nullptr) {
                s1.push(top->left_);//L
            }
            if (top->right_ != nullptr) {
                s1.push(top->right_);//R
            }
        }
        while (!s2.empty()) {
            cout << s2.top()->data_ << " ";
            s2.pop();
        }
        cout << endl;
    }

    //非递归层序遍历
    void levelOrder() {
        cout << "[非递归]层序遍历:";
        if (root_ == nullptr) {
            return;
        }
        queue<Node*> que;
        que.push(root_);
        while (!que.empty()) {
            Node* front = que.front();
            que.pop();
            cout << front->data_ << " ";
            if (front->left_ != nullptr) {
                que.push(front->left_);
            }
            if (front->right_ != nullptr) {
                que.push(front->right_);
            }
        }
        cout << endl;
    }

private:
    struct Node {    //节点定义
        Node(T data = T()) :data_(data), left_(nullptr), right_(nullptr) {}
        //T()是对类型T的默认构造函数的调用,当调用T()时,就会创建一个T类型的临时对象，这个对象会使用默认构造函数进行初始化
        T data_;     //数据域
        Node* left_; //左孩子域
        Node* right_;//右孩子域
    };
    // 非递归删除所有节点
    void clear(Node* node) {
        if (node == nullptr) {
            return;
        }
        queue<Node*> queue;
        queue.push(node);  // 将根节点加入队列
        while (!queue.empty()) {
            Node* current = queue.front();
            queue.pop();
            // 将左右子节点加入队列
            if (current->left_ != nullptr) {
                queue.push(current->left_);
            }
            if (current->right_ != nullptr) {
                queue.push(current->right_);
            }
            // 删除当前节点
            delete current;
        }
    }


    Node* root_;     //指向BST树的根节点
    Compare comp_;   //定义一个函数对象
};

int main()
{
    int arr[] = {58,24,67,0,34,62,69,5,41,64,78};
    BSTree<int> bst;
    for (int v : arr) {
        bst.n_insert(v);
    }
    bst.n_insert(12);
    bool result1 = bst.non_query(12);
    cout << "result1=" << result1 << endl;
    bst.n_remove(12);
    bool result2 = bst.non_query(12);
    cout << "result2=" << result2 << endl;

    bst.preOrder();
    bst.inOrder();
    bst.postOrder();
    bst.levelOrder();
    return 0;
}





