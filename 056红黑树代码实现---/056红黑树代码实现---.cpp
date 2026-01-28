// 056红黑树代码实现
#include <iostream>
using namespace std;

template<typename T>
class RBTree {
public:
    RBTree() :root_(nullptr) {}
    //插入操作接口
    void insert(const T& val) {
        if (root_ == nullptr) {
            root_ = new Node(val);
            return;
        }
        Node* parent = nullptr;
        Node* cur = root_;
        while (cur != nullptr) {
            if (cur->data_ > val) {
                parent = cur;
                cur = cur->left_;
            }
            else if (cur->data_ < val) {
                parent = cur;
                cur = cur->right_;
            }
            else {
                return;//表示不插入重复的值
            }
        }
        //叶子节点----设置当前节点的parent和颜色
        Node* node = new Node(val, parent, nullptr, nullptr, RED);
        if (parent->data_ > val) {
            parent->left_ = node;
        }
        else {
            parent->right_ = node;
        }
        // 如果新插入的红色节点，父节点也是红色，不满足红黑树性质，进行插入调整操作
        if (RED == color(parent)){
            fixAfterInsert(node);
        }
    }

    // 删除操作
    void remove(const T& val){
        //若树为空，则直接返回
        if (root_ == nullptr){
            return;
        }
        //开始寻找节点
        Node* cur = root_;
        while (cur != nullptr){
            if (cur->data_ > val){
                cur = cur->left_;
            }
            else if (cur->data_ < val){
                cur = cur->right_;
            }
            else{
                break;//找到直接跳出
            }
        }
        // 没找到val节点返回
        if (cur == nullptr){
            return;
        }
        // 删除前驱节点 情况三(删除节点有两个孩子的)
        // 举例删除前的树
        //      8
        //     /  \
        //    4    10
        //   / \   / \
        //  2   6 9   11
        // / \ / \     \
        // 1 3 5 7      12
        if (cur->left_ != nullptr && cur->right_ != nullptr){
            Node* pre = cur->left_;
            while (pre->right_ != nullptr){
                pre = pre->right_;
            }
            cur->data_ = pre->data_;
            cur = pre; // cur指向前驱节点
        }
        // 举例删除后的树
        //      8
        //     /  \
        //    4    10
        //   / \   / \
        //  2   5 9   11
        // / \   \     \
        // 1 3    7     12

        // 删除cur指向的节点  情况一和二(删除只有一个孩子的)
        Node* child = cur->left_; // 让child指向不为空的孩子
        if (child == nullptr){
            child = cur->right_;
        }
        // 判断child
        if (child != nullptr){
            child->parent_ = cur->parent_;
            if (cur->parent_ == nullptr){
                root_ = child;
            }
            else{
                if (cur->parent_->left_ == cur){
                    cur->parent_->left_ = child;
                }
                else{
                    cur->parent_->right_ = child;
                }
            }
            Color c = color(cur);
            delete cur;
            //*****************************************
            //删除的是黑色节点，要进行删除调整操作
            if (c == BLACK){
                fixAfterRemove(child);
            }
        }else{
            // child == nullptr
            if (cur->parent_ == nullptr){
                delete cur;
                root_ = nullptr;
                return;
            }else{
                //*****************************************
                // 删除叶子节点注意颜色调整
                if (color(cur) == BLACK){
                    fixAfterRemove(cur);
                }
                // 删除的cur就是叶子节点
                if (cur->parent_->left_ == cur){
                    cur->parent_->left_ = nullptr;
                }
                else {
                    cur->parent_->right_ = nullptr;
                }
                delete cur;
            }
        }
    }

private:
    //节点颜色
    enum Color {
        BLACK,
        RED
    };
    //节点类型
    struct Node {
        Node(T data = T(), Node* parent = nullptr, Node* left = nullptr, Node* right = nullptr, Color color = BLACK)
            :data_(data), left_(left), right_(right), parent_(parent), color_(color) {}
        T data_;
        Node* left_;
        Node* right_;
        Node* parent_;//指向当前节点的父节点
        Color color_; //节点的颜色
    };
    // 返回节点颜色
    Color color(Node* node) {
        return node == nullptr ? BLACK : node->color_;
    }
    //设置节点颜色
    void setColor(Node* node, Color color) {
        node->color_ = color;
    }
    //返回节点的左孩子
    Node* left(Node* node) { return node->left_; }
    //返回节点的右孩子
    Node* right(Node* node) { return node->right_; }
    //返回节点的父亲
    Node* parent(Node* node) { return node->parent_; }
    //左旋转
    void leftRotate(Node* node) {
        //获取旋转节点Node的右节点为孩子节点
        Node* child = node->right_;
        //将child的父节点指向node节点的父节点
        child->parent_ = node->parent_;
        if (node->parent_ == nullptr) {
            //如果node是根节点，更新根节点为child
            root_ = child;
        }
        else if (node == node->parent_->left_) {
            //如果node是其父节点的左孩子，更新父节点的左孩子为child
            node->parent_->left_ = child;
        }
        else {
            //如果node是其父节点的右孩子，更新父节点的右孩子为child
            node->parent_->right_ = child;
        }

        //将child的左子树挂在node的右子树
        node->right_ = child->left_;
        if (child->left_ != nullptr) {
            //将child的左节点的父亲节点修改为node
            child->left_->parent_ = node;
        }

        //将原来的node挂接到child的左子树
        child->left_ = node;
        //将原来的node的父亲节点，指向child
        node->parent_ = child;
    }
    //右旋转
    void rightRotate(Node* node) {
        //获取当前节点的左孩子
        Node* child = node->left_;
        //将child的父节点指向node的父节点
        child->parent_ = node->parent_;
        if (node->parent_ == nullptr) {
            //如果node节点是根节点，更新节点为child
            root_ = child;
        }
        else if (node == node->parent_->right_) {
            //如果node是其父节点的右孩子，更新父节点的右孩子为child
            node->parent_->right_ = child;
        }
        else {
            //如果node是其父节点的左孩子，更新父节点的左孩子为child
            node->parent_->left_ = child;
        }

        //将child的右子树挂接到node的左子树
        node->left_ = child->right_;
        if (child->right_ != nullptr) {
            child->right_->parent_ = node;
        }

        //将node挂接到child的右子树
        child->right_ = node;
        node->parent_ = child;
    }
    //红黑树的插入调整操作
    void fixAfterInsert(Node* node) {
        while (node != root_ && color(parent(node)) == RED) {
            // 父节点是祖父节点的左孩子(即父亲节点是爷爷的左孩子)
            if (parent(node) == left(parent(parent(node)))) {
                Node* uncle = right(parent(parent(node))); // 叔叔节点(爷爷的右孩子的节点)
                if (color(uncle) == RED) {
                    // 情况1：叔叔节点是红色
                    setColor(parent(node), BLACK);
                    setColor(uncle, BLACK);
                    setColor(parent(parent(node)), RED);
                    node = parent(parent(node)); // 继续向上调整
                }
                else {
                    if (node == right(parent(node))) {
                        // 情况2：节点是父节点的右孩子
                        node = parent(node);
                        leftRotate(node);
                    }
                    // 情况3：节点是父节点的左孩子
                    setColor(parent(node), BLACK);
                    setColor(parent(parent(node)), RED);
                    rightRotate(parent(parent(node)));
                }
            }
            else {
                // 父节点是祖父节点的右孩子
                Node* uncle = left(parent(parent(node))); // 叔叔节点
                if (color(uncle) == RED) {
                    // 情况1：叔叔节点是红色
                    setColor(parent(node), BLACK);
                    setColor(uncle, BLACK);
                    setColor(parent(parent(node)), RED);
                    node = parent(parent(node)); // 继续向上调整
                }
                else {
                    if (node == left(parent(node))) {
                        // 情况2：节点是父节点的左孩子
                        node = parent(node);
                        rightRotate(node);
                    }
                    // 情况3：节点是父节点的右孩子
                    setColor(parent(node), BLACK);
                    setColor(parent(parent(node)), RED);
                    leftRotate(parent(parent(node)));
                }
            }
        }
        // 根节点必须为黑色(强制根节点为黑色，保证红黑树的性质)
        setColor(root_, BLACK);
    }

    // 红黑树的删除调整操作
    // 1.如果删除的是一个红色节点，直接就是BST树的节点删除，不用做任何删除调整操作
    // 2.如果删除的是一个黑色节点，分两种情况
    //   2.1如果补上来的孩子是红色节点，直接把这个孩子涂成黑色，调整完成 
    //   2.2如果补上来的孩子是黑色节点，那么在当前这个路径上没办法在补一个黑色节点出来，只能从兄弟哪里借调黑色节点了(四种情况如下)
    void fixAfterRemove(Node* node){
        while (node != root_ && color(node) == BLACK){
            if (left(parent(node)) == node){
                // 删除的黑色节点在左子树
                Node* brother = right(parent(node));
                if (color(brother) == RED){
                    //情况四:删除B(兄弟为红色---无法借)
                    //                    A(黑)                                                          C(黑)
                    //              B(黑)        C(红色)       ----------------------------->      A(红)        E(黑)   
                    //                        D(黑)      E(黑)                                           D(黑)
                    // 步骤总结:
                    //     A.color=RED
                    //     C.color=BLACK
                    //     leftRotate(A)
                    //     然后归结到情况一、二、三
                    setColor(parent(node), RED);
                    setColor(brother, BLACK);
                    leftRotate(parent(node));
                    brother = right(parent(node));
                }
                if (color(left(brother)) == BLACK && color(right(brother)) == BLACK) {
                    //情况三:删除B(兄弟以及兄弟孩子都是黑色的)-----最差情况向上回朔，让所有路径都少一个黑色
                    //                    A(黑/红)                                                     A(黑/红)
                    //              B(黑)          C(黑)       ----------------------------->      B            C(红)
                    //                        D(黑)      E(黑)                                               D(黑)    E(黑)  
                    //步骤总结:
                    //    node向上回朔父亲节点，发现指向的红色节点，直接把红色节点涂成黑色，调整结束
                    //    node指向的还是黑色节点，继续落在四种情况之内
                    setColor(brother, RED);
                    node = parent(node);
                }else{
                    if (color(right(brother)) != RED){
                        //情况二:删除B(不知直接按照情况一变色和左旋转，因为会导致红色的D跑到左子树,正确做法如下:)
                        //                    A(黑/红)     先变色对右子树右旋转转为情况一                A(黑或红)
                        //              B(黑)       C(黑)------------------------------->      B(黑)      D(黑)
                        //                       D(红)   E(黑)                                               C(红)
                        //                                                                                     E(黑)
                        //步骤总结:
                        //    D.color=BLACK
                        //    C.color=RED
                        //    rightRotate(C)
                        //    然后按照情况一执行
                        setColor(brother, RED);
                        setColor(left(brother), BLACK);
                        rightRotate(brother);
                        brother = right(parent(node));
                    }
                    //情况一:删除B
                    //                    A(黑或红)                                                 C(黑或红)
                    //             B(黑)       C(黑)------------------------------------>      A(黑)         D(黑)
                    //                            D(红)                                                           E(黑)
                    //                               E(黑)
                    //步骤总结:
                    //   C.color=A.color
                    //   A.color=BLACK
                    //   leftRotate(A)
                    //   C.right.color=BLACK 
                    setColor(brother, color(parent(node)));
                    setColor(parent(node), BLACK);
                    setColor(right(brother), BLACK);
                    leftRotate(parent(node));
                    break;
                }
            }else{
                // 删除的黑色节点在右子树
                Node* brother = left(parent(node));
                if (color(brother) == RED){// 情况四
                    setColor(parent(node), RED);
                    setColor(brother, BLACK);
                    rightRotate(parent(node));
                    brother = left(parent(node));
                }
                if (color(left(brother)) == BLACK && color(right(brother)) == BLACK){// 情况三
                    setColor(brother, RED);
                    node = parent(node);
                }else{
                    if (color(left(brother)) != RED){// 情况二
                        setColor(brother, RED);
                        setColor(right(brother), BLACK);
                        leftRotate(brother);
                        brother = left(parent(node));
                    }
                    // 归结到情况一
                    setColor(brother, color(parent(node)));
                    setColor(parent(node), BLACK);
                    setColor(left(brother), BLACK);
                    rightRotate(parent(node));
                    break;
                }
            }
        }
        // 如果发现node指向的节点是红色，直接涂成黑色，调整结束
        setColor(node, BLACK);
    }
    //指向红黑树根节点
    Node* root_;
};

int main()
{
    RBTree<int> rbTree;
    // 插入数据
    for (int i = 1; i <= 10; ++i) {
        rbTree.insert(i);
    }
    //插入完成后树的样子
    //                    4 
    //                  /   \
    //                 2     6 
    //               /  \   /  \ 
    //              1    3  5   8(红)
    //                         / \
    //                        7   9
    //                             \
    //                              10(红)
    // 
    // 删除节点 9(如果补上来的孩子是红色节点，直接把这个孩子涂成黑色，调整完成)---属于情况2.1
    rbTree.remove(9);
    // 删除完成后树的样子
    //                    4 
    //                  /   \
    //                 2     6 
    //               /  \   /  \ 
    //              1    3  5   8(红)
    //                         / \
    //                        7   10(黑)
    rbTree.remove(10);
    // 删除节点10(将兄弟节点变为红色，最后指向父亲节点，发现指向的红色节点，直接把红色节点涂成黑色，调整结束)----属于情况2.2中的情况三
    //                    4 
    //                  /   \
    //                 2     6 
    //               /  \   /  \ 
    //              1    3  5   8(红->黑)
    //                         / 
    //                        7(红)   
    //
    rbTree.remove(5);
    //删除节点5(节点5无法补充黑色找兄弟借,但是兄弟的红色节点在左子树，需要将7变为黑，8变为红，右旋转，最后情况一)------属于情况2
    //                    4                              4                         4        
    //                  /   \                          /  \                       /  \
    //                 2     6                        2    6                     2    7
    //               /  \   /  \          ------》   / \    \     ---------》   /  \  / \ 
    //              1    3  5   8(红->黑)           1   3    7                 1    3 6  8(黑)
    //                         /                             \ 
    //                        7(红)                           8(红)
    //
    rbTree.remove(3);
    return 0;

}
