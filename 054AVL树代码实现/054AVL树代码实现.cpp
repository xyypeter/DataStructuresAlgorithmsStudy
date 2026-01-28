// 054AVL树代码实现  二叉平衡搜索树
#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;

template<typename T>
class AVLTree {
public:
    AVLTree() :root_(nullptr) {}

    //AVL插入操作接口
    void inseret(const T& val) {
        root_ = insert(root_, val);
    }

    //AVL删除操作接口
    void remove(const T& val) {
        root_ = remove(root_, val);
    }

    //AVL查询操作接口(与BST树一致)
    bool query(const T& val) const {
        return query(root_, val);
    }

private:
    struct Node {
        Node(T data = T()) :data_(data), left_(nullptr), right_(nullptr), height_(1) {}
        T data_;
        Node* left_;
        Node* right_;
        int height_; //记录节点的高度
    };
    Node* root_;//指向根节点
    //返回节点的高度值
    int height(Node* node) {
        return node == nullptr ? 0 : node->height_;
    }
//右旋转(左孩子的左子树太高了)
//           40 
//        30
//      20   35
    Node* rightRotate(Node* node) {
        Node* child = node->left_;  //child=30  node->left_=40
        node->left_ = child->right_;//node->left_重新赋值为35
        child->right_ = node;
        //高度更新
        node->height_ = max(height(node->left_), height(node->right_)) + 1;
        child->height_ = max(height(child->left_), height(child->right_)) + 1;
        return child;//返回旋转子树新的根节点
    }
//           30
//        20     40
//            35
    
//左旋转(右孩子的右子树太高了)
//         40                                              50
//            50    ---------------》进行左旋转          40     60     
//          X    60                                        x
    Node* leftRotate(Node* node) {
        Node* child = node->right_;  
        node->right_ = child->left_;
        child->left_ = node;

        node->height_ = max(height(node->left_), height(node->right_)) + 1;
        child->height_ = max(height(child->left_), height(child->right_)) + 1;
        return child;
    }

//左平横，左孩子的右子树太高了
//          40                                             40                             30
//       20         ---------------》左右旋转   先进行左   30-------------》 然后进行右  20      40  
//          30                                          20   
    //左右旋
    Node* leftBalance(Node* node) {
        node->left_ = leftRotate(node->left_);//直接将30记录在40的左子树
        return rightRotate(node);             //以参数node为轴左-右旋转操作，并把新的根节点返回
    }

// 4.右孩子的左子树太高了(右平衡)
//          40                                          40                                 50
//               60 ---------------》右左旋转   先进行右     50------------》然后进行左  40       60    
//          50                                                60
// 
    //右左旋
    Node* rightBalance(Node* node) {
        node->right_ = rightRotate(node->right_);
        return leftRotate(node);
    }

    //插入操作实现
    Node* insert(Node* node,const T& val) {
        if (node == nullptr) {
            return new Node(val);//递归结束，找到插入的位置
        }
        if (node->data_ > val) {
            node->left_ = insert(node->left_, val);
            //情况1：：：在递归回朔时判断节点是否失衡-----node的左子树太高，node失衡
            if (height(node->left_) - height(node->right_) > 1) {//此处无需考虑绝对值的情况，因为向左子树插入，不会导致右比左高
                //情况1.1:左孩子的左子树太高
                if (height(node->left_->left_) >= height(node->left_->right_)) {
                    node = rightRotate(node);
                }
                else {
                //情况1.2:左孩子的右子树太高
                    node = leftBalance(node);
                }
            }
        }
        else if (node->data_ < val) {
            node->right_ = insert(node->right_, val);
            //情况2：：：在递归回朔时判断节点是否失衡----node的右子树太高，node失衡
            if (height(node->right_) - height(node->left_) > 1) {
                //情况2.1:右孩子的右子树太高
                if (height(node->right_->right_) >= height(node->right_->left_)) {
                    node = leftRotate(node);
                }
                else {
                //情况2.2:右孩子的左子树太高
                    node = rightBalance(node);
                }
            }
        }
        else {
            ;//相同节点不插入,不用向下递归，直接向上回朔
        }
        //情况3：：：因为子树中增加了新的节点，所以在递归回朔检测更新节点高度
        node->height_ = max(height(node->left_), height(node->right_)) + 1;
        return node;
    }

    //删除操作实现
    //核心实现逻辑如下：
    //1.如果当前节点为空，返回 nullptr
    //2.如果要删除的值小于当前节点的值，递归删除左子树
    //3.如果要删除的值大于当前节点的值，递归删除右子树
    //4.如果找到要删除的节点:
    //  4.1 如果节点是叶子节点，直接删除
    //  4.2 如果节点只有一个子节点，用子节点替换当前节点
    //  4.3 如果节点有两个子节点，找到前驱节点（左子树的最大值）或后继节点（右子树的最小值），
    //      用其值替换当前节点的值，然后递归删除前驱或后继节点
    //5.删除后检查平衡因子，如果失衡，通过旋转操作恢复平衡
    //6.更新节点的高度
    //
    Node* remove(Node* node, const T& val) {
        if (node == nullptr) {
            return nullptr;//表示未找到要删除的节点
        }
        // 递归查找要删除的节点
        if (val < node->data_) {
            node->left_ = remove(node->left_, val);
        }
        else if (val > node->data_) {
            node->right_ = remove(node->right_, val);
        }
        else { //找到要删除的节点
            if (node->left_ == nullptr && node->right_ == nullptr) {// 情况1：节点是叶子节点
                delete node;
                return nullptr;
            }
            else if (node->left_ == nullptr) { // 情况2：节点只有右子节点
                Node* rightChild = node->right_;
                delete node;
                return rightChild;
            }
            else if (node->right_ == nullptr) {// 情况2：节点只有左子节点
                Node* leftChild = node->left_;
                delete node;
                return leftChild;
            }
            else {                             // 情况3：节点有两个子节点
                Node* predecessor = node->left_;
                while (predecessor->right_ != nullptr) {
                    predecessor = predecessor->right_;
                }
                // 用前驱节点的值替换当前节点的值
                node->data_ = predecessor->data_;
                // 递归删除前驱节点
                node->left_ = remove(node->left_, predecessor->data_);
            }
        }
        //更新节点高度
        node->height_ = max(height(node->left_), height(node->right_)) + 1;
        //检查平衡因子，回复平衡
        int balanceFactor = height(node->left_) - height(node->right_);
        if (balanceFactor > 1) {
            //左子树比右子树高
            if (height(node->left_->left_) >= height(node->left_->right_)) {
               //情况1：左孩子的左子树高-----右旋
                node = rightRotate(node);
            }
            else {
               //情况2：左孩子的右子树高-----先左旋后右旋
                node = leftBalance(node);
            }
        }
        else if (balanceFactor < -1) {
            // 右子树比左子树高
            if (height(node->right_->right_) >= height(node->right_->left_)) {
                //情况1：右孩子的右子树高-----左旋
                node = leftRotate(node);
            }
            else {
                //情况2：右孩子的左子树高-----先右旋再左旋
                node = rightBalance(node);
            }
        }
        return node;
    }

    //递归查询操作实现
    bool query(Node* node, const T& val) const {
        if (node == nullptr) {
            return false;
        }
        if (node->data_ == val) {
            return true;
        }else if (val < node->data_) {
            return query(node->left_, val);//递归查询左子树
        }else {
            return query(node->right_, val);//递归查询右子树
        }
    }
};

int main()
{
    //AVL是绝对的平衡树 增、删、查都是 O(log n)
    int arr[] = { 1,2,3,4,5,6,7,8,9,10,11,12};
    AVLTree<int> avl;
    for (int v : arr) {
        avl.inseret(v);
    }
    cout << "result=" << avl.query(12) << endl;
    avl.remove(12);
    cout << "result=" << avl.query(12) << endl;
    avl.remove(10);
    
    return 0;
}
