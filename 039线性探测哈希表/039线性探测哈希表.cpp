#include <iostream>
using namespace std;

//
// 增加：
//     通过哈希函数计算数据存放位置
//         该位置空闲，直接存储元素，完成
//         该位置被占用，从当前位置向后找空闲的位置，存放该元素
// 查询
//     通过哈希函数计算数据存放的位置，从该位置取值(判断状态STATE_USEING)
//         该值==要查询的元素值，找到了
//         该值!=要查询测元素值(之前网这个位置放元素时，发生哈希冲突)，继续遍历往后查找该元素
// 
// 位置上元素空的两种情况，
//     1.位置一直是空的，没有放过元素,此种情况不需要继续向后搜索
//       21  45       24       12    33
//       0    1   2    3   4   5      6
//      假设如下情况，查询3号位，未查询到，是否继续向后遍历，4号位举例，若此处一直为空，说明哈希冲突并未向此位置插入，没有必要向后查询
// 
//     2.位置之前存放过元素，后来被删除了
//      但是在情况下，需要向后遍历，比如4号位之前存在元素，但是不是查询的目标元素，查询3号位对应元素时，对4号位进行删除了操作，
//      目标元素在4号位之后，所以需要继续向后遍历 
//     综上所述，得到如下结构体
//     struct Node{
//         int val;
//         State state;//当前位置的状态
//     } 
//     enum State{
//         STATE_USEING,//正在使用
//         STATE_UNUSE, //从来没用过
//         STATE_DEL,   //当前位置的元素被删除
//     }
//  删除操作：通过哈希函数计算数据存放位置，从该位置取值，判断状态STATE_USEING
//     该值==要删除的值，直接修改当前位置的状态就可以 STATE_DEL
//     该值!=要删除的值(之前发生过哈希冲突)，从当前位置向后遍历，找到该元素，修改状态，如果遇到STATE_UNUSE,表示结束
//

//// 桶的状态
//enum State {
//    STATE_UNUSE, //从未使用过的桶
//    STATE_USING, //正在使用的桶
//    STATE_DEL,   //元素被删除了的桶
//};
//
//// 桶的类型
//struct Bucket {
//    Bucket(int key = 0, State state = STATE_UNUSE)
//        :key_(key)
//        , state_(state)
//    {}
//    int key_;    //存储的数据
//    State state_;//桶的当前状态
//};

//上述枚举类型编写存在安全隐患
//1.未限定作用域：你当前使用的是传统的 enum，它的枚举常量是全局可见的。
//  如果有多个不同的枚举类型包含相同的名字（如 STATE_USING），可能会导致命名冲突
//2.enum class 的优势：使用 enum class 可以限定枚举常量的作用域，从而避免命名冲突，且还可以提高类型安全性。
//  enum class 会强制要求使用完整的作用域来访问枚举值，比如 State::STATE_USING
// 
//

// 桶的状态，使用 enum class 来限定作用域
enum class State {
    STATE_UNUSE, //从未使用过的桶
    STATE_USING, //正在使用的桶
    STATE_DEL,   //元素被删除了的桶
};

// 桶的类型
struct Bucket {
    Bucket(int key = 0, State state = State::STATE_UNUSE)  // 修改默认值为 State::STATE_UNUSE
        : key_(key), state_(state)
    {}
    int key_;    //存储的数据
    State state_; //桶的当前状态
};

// 线性探测哈希表类型
class HashTable
{
public:
    HashTable(int size = primes_[0], double loadFactor = 0.75)
        :useBucketNum_(0)        //桶个数初始化为0
        , loadFactor_(loadFactor)//哈希表的装载因子
        , primeIdx_(0)           //当前使用的素数下标初始化为0
    {
        // 将用户传入的size调整至最近比较大的素数上
        if (size != primes_[0]) {
            for (; primeIdx_ < PRIME_SIZE; primeIdx_++) {
                if (primes_[primeIdx_] >= size)
                    break;
            }
            //用于传入的size值过大(考虑用户未按照当初设计指定策略使用)，超出最后一个素数，默认调整为最后一个素数
            if (primeIdx_ == PRIME_SIZE) {
                primeIdx_--;
            }
        }
        tableSize_ = primes_[primeIdx_];//设置哈希表的大小
        table_ = new Bucket[tableSize_];
    }
    ~HashTable() {
        delete[] table_;
        table_ = new Bucket[tableSize_];
    }

public:
    //插入元素
    bool insert(int key) {
        //考虑扩容
        double factor = useBucketNum_ * 1.0 / tableSize_;//使用桶个数(整数转为小数)/哈希表当前长度，用于计算装载因子
        cout << "factor: " << factor << endl;
        if (factor > loadFactor_) {//若当前装载因子大于哈希表设置装载因子，进行扩容
            expand();
        }
        //计算插入下标
        int idx = key % tableSize_;//插入值%当前哈希表的长度
        //对插入位置开始判断，决定是否插入
        int i = idx;
        do {
            if (table_[i].state_ != State::STATE_USING) {//判断插入位置状态
                table_[i].state_ = State::STATE_USING;   //若为空闲状态，修改插入位置状态，然后直接插入
                table_[i].key_ = key;
                useBucketNum_++;
                return true;//O(1)
            }
            i = (i + 1) % tableSize_;//倘若插入位置不是空闲状态，寻找空闲状态
        } while (i != idx); //O(n)
        return false;//遍历完成未找到空闲状态，表示插入失败，但是此情况不会出现，因为扩容因子的存在，肯定会有空闲状态
    }

    //删除元素
    bool erase(int key) {
        int idx = key % tableSize_;
        int i = idx;
        do {
            if (table_[i].state_ == State::STATE_USING && table_[i].key_ == key) {//判定位置是不是有效的数字
                table_[i].state_ = State::STATE_DEL;//状态标记为被删除(后续可以直接覆盖，不需要置为0)
                useBucketNum_--;
            }
            i = (i + 1) % tableSize_;//若不满足上述条件，向后遍历
        } while (table_[i].state_ != State::STATE_UNUSE && i != idx);
        //向后遍历过程中不允许，状态为STATE_UNUSE，因为元素的插入不会跳过空闲位置
        return true;
    }

    //查询 count(key)
    bool find(int key) {
        int idx = key % tableSize_;
        int i = idx;
        do {
            if (table_[i].state_ == State::STATE_USING && table_[i].key_ == key) {
                return true;
            }
        } while (table_[i].state_ != State::STATE_UNUSE && i != idx);
        return false;
    }

private:
    void expand() {
        ++primeIdx_;
        if (primeIdx_ == PRIME_SIZE) {
            throw "HashTable is too large,can not expand anymore!";
        }
        Bucket* newTable = new Bucket[primes_[primeIdx_]];
        for (int i = 0; i < tableSize_; i++) {
            if (table_[i].state_ == State::STATE_USING) {
                //旧表有效数据，重新哈希放到扩容后的新表
                int idx = table_[i].key_ % primes_[primeIdx_];//旧表数据 %(模) 新表长度
                int k = idx;
                do {
                    if (newTable[k].state_ != State::STATE_USING) {
                        newTable[k].state_ = State::STATE_USING;
                        newTable[k].key_ = table_[i].key_;
                        break;
                    }
                    k = (k + 1) % primes_[primeIdx_];
                } while (k != idx);
            }
        }
        delete[] table_;
        table_ = newTable;
        tableSize_ = primes_[primeIdx_];
    }

private:
    Bucket* table_;    // 指向动态开辟的哈希表
    int tableSize_;    // 哈希表当前的长度
    int useBucketNum_; // 已经使用的桶个数
    double loadFactor_;// 哈希表的装载因子
    static const int PRIME_SIZE = 10; //素数表的大小
    static int primes_[PRIME_SIZE];   //素数表(使用素数表中的内容进行扩容)
    int primeIdx_;                    //当前使用的素数下标
};

int HashTable::primes_[PRIME_SIZE] = { 3, 7, 23, 47, 97, 251, 443, 911, 1471, 42773 };

int main()
{
    HashTable htable;
    htable.insert(21);
    htable.insert(32);
    htable.insert(14);
    htable.insert(15);

    htable.insert(22);

    cout << htable.find(21) << endl;
    htable.erase(21);
    cout << htable.find(21) << endl;
}

