// 051BST树非递归代码实现
#include <iostream>
#include <functional>
using namespace std;

//BST树代码实现
template<typename T, typename Compare = less<T>>//typename Compare=less<T>表示比较函数的类型
class BSTree {
public:
    BSTree() :root_(nullptr) {}
    ~BSTree() {
        clear(root_);  //析构时释放所有节点
    }
    // 递归插入操作
    void inseret(const T& val) {
        root_ = insert(root_, val);
    }
    // 递归查询操作
    bool query(const T& val) {
        return nullptr != query(root_, val);
    }
    // 递归删除操作(将删除节点的孩子节点返回,剩余思路和非递归一致)
    void remove(const T& val) {
        root_ = remove(root_, val);
    }
    // 递归前序遍历操作接口
    void preOrder() {
        cout << "[递归]前序遍历:";
        preOrder(root_);
        cout << endl;
    }
    // 递归中序遍历操作接口
    void inOrder() {
        cout << "[递归]中序遍历:" ;
        inOrder(root_);
        cout << endl;
    }
    // 递归后序遍历操作接口
    void postOrder() {
        cout << "[递归]后序遍历:" ;
        postOrder(root_);
        cout << endl;
    }
    // 递归层序遍历
    void levelOrder() {
        cout << "[递归]层序遍历:";
        int h = high();//树的层数
        for (int i = 0; i < h; ++i) {
            levelOrder(root_, i);
        }
        cout << endl;
    }
    // 递归求二叉树层数
    int high() {
        return high(root_);
    }
    // 递归求二叉树节点个数的实现
    int number() {
        return number(root_);
    }
private:
    struct Node {    //节点定义
        Node(T data = T()) :data_(data), left_(nullptr), right_(nullptr) {}
        //T()是对类型T的默认构造函数的调用,当调用T()时,就会创建一个T类型的临时对象，这个对象会使用默认构造函数进行初始化
        T data_;     //数据域
        Node* left_; //左孩子域
        Node* right_;//右孩子域
    };
    // 递归操作插入实现
    //                     58
    //        24                       67
    //   0          34          62              69
    //      5           41          64                78
    //
    Node* insert(Node* node, const T& val) {
        if (node == nullptr) {
            return new Node(val);//递归结束，找到插入val的位置，生成新节点并返回其节点地址
        }
        if (node->data_ == val) {
            return node;
        }
        else if (comp_(node->data_, val)) {//例如插入12，5<12
            node->right_ = insert(node->right_, val);//插入右子树的位置
        }
        else {
            node->left_ = insert(node->left_, val);
        }
        return node;
    }

    // 递归查询操作的实现
    Node* query(Node* node, const T& val) {
        if (node == nullptr)
            return nullptr;
        if (node->data_ == val) {
            return node;
        }
        else if (comp_(node->data_, val)) {
            return query(node->right_, val);
        }
        else {
            return query(node->left_, val);
        }
        return node;
    }
    // 递归删除操作
    Node* remove(Node* node, const T& val) {
        if (node == nullptr) {
            return nullptr; // 如果节点为空，直接返回 nullptr
        }
        // 查找待删除节点
        if (comp_(val, node->data_)) {
            // 如果 val 小于当前节点的值，递归到左子树
            node->left_ = remove(node->left_, val);
        }
        else if (comp_(node->data_, val)) {
            // 如果 val 大于当前节点的值，递归到右子树
            node->right_ = remove(node->right_, val);
        }
        else {
            // 找到待删除节点
            if (node->left_ == nullptr && node->right_ == nullptr) {
                // 情况1：待删除节点没有子节点
                delete node;
                return nullptr;//回朔时更新其父节点地址域为nullptr
            }
            else if (node->left_ == nullptr) {
                // 情况2：待删除节点只有右子节点，删除节点以后，把非空的左孩子返回，回朔时更新其父节点地址域
                Node* rightChild = node->right_;
                delete node;
                return rightChild;
            }
            else if (node->right_ == nullptr) {
                // 情况2：待删除节点只有左子节点，删除节点以后，把非空的右孩子返回，回朔时更新其父节点地址域
                Node* leftChild = node->left_;
                delete node;
                return leftChild;
            }
            else {
                // 情况3：待删除节点有两个子节点
                // 找到前驱节点（左子树中的最大值）
                Node* predecessor = node->left_;
                while (predecessor->right_ != nullptr) {
                    predecessor = predecessor->right_;
                }
                // 用前驱节点的值覆盖待删除节点的值
                node->data_ = predecessor->data_;
                // 递归删除前驱节点
                node->left_ = remove(node->left_, predecessor->data_);
            }
        }
        return node; // 返回当前节点，更新父节点相应的地址域
    }

    // 递归删除所有节点
    void clear(Node* node) {
        if (node != nullptr) {
            clear(node->left_);
            clear(node->right_);
            delete node;
        }
    }
    // 递归前序遍历的实现 VLR
    void preOrder(Node* node) {
        if (node != nullptr) {
            cout << node->data_ << " ";//操作V
            preOrder(node->left_);     //操作L
            preOrder(node->right_);    //操作R
        }
    }
    // 递归中序遍历的实现 LVR
    void inOrder(Node* node) {
        if (node != nullptr) {
            inOrder(node->left_);      
            cout << node->data_ << " ";
            inOrder(node->right_);     
        }
    }
    // 递归后序遍历的实现 VLR
    void postOrder(Node* node) {
        if (node != nullptr) {
            postOrder(node->left_);     
            postOrder(node->right_);    
            cout << node->data_ << " "; 
        }
    }
    // 递归的层序遍历
    void levelOrder(Node* node,int i) {
        if (node == nullptr) {
            return;
        }
        if (i == 0) {
            cout << node->data_ << " ";
            return;
        }
        levelOrder(node->left_, i - 1);
        levelOrder(node->right_, i - 1);
    }
    // 递归实现求二叉树层数,求以node为根节点的子树的高度并返回高度值
    int high(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        int left = high(node->left_);   //L
        int right = high(node->right_); //R
        return left > right ? left + 1 : right + 1;//V 与后续遍历相同的方式
    }
    // 递归求二叉树节点个数的实现,求以node为根节点子树的节点总数，并返回
    int number(Node* node) {
        if (node == nullptr) {
            return 0;
        }
        int left = number(node->left_);   
        int right = number(node->right_);
        return left + right + 1;
    }
    Node* root_;     //指向BST树的根节点
    Compare comp_;   //定义一个函数对象
};

int main()
{
    int arr[] = { 58,24,67,0,34,62,69,5,41,64,78 };
    BSTree<int> bst;
    for (int v : arr) {
        bst.inseret(v);
    }
    cout << "查询12的结果：" << bst.query(12) << endl;
    bst.inseret(12);
    cout << "查询12的结果：" << bst.query(12) << endl;
    bst.preOrder();
    bst.inOrder();
    bst.postOrder();
    bst.levelOrder();
    cout << bst.high() << endl;
    cout << bst.number() << endl;
    bst.remove(12);
    bst.preOrder();
    bst.inOrder();
    bst.postOrder();
    bst.levelOrder();
    cout << bst.high() << endl;
    cout << bst.number() << endl;

    return 0;
}





