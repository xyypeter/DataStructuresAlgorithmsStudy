// 045布隆过滤器BloomFilter

//哈希表缺点:查询效率高但是占用内存空间较大
//位图缺点：数据没有多少但是值很大，比如10个整数，最大值10亿，那么最大值就得按照10亿这个数字进行开辟位图数组，很浪费内存空间
//布隆过滤器：在内存有限的情况下，快速判断一个元素是否在一个集合(容器)当中，还可以使用布隆过滤器
// 通俗来讲，在使用和哈希表比较占用内存的情况下，布隆过滤器是一种更高级的位图法解决方案
//注意事项：
//   1.Bloom Filter是通过一个位数组和K个哈希函数构成的
//   2.Bloom Filter的空间利用率很高，但是有一定错误率，虽然错误率很低，Bloom Filter判断某个元素不在一个集合中，
//     那么该元素肯定不在集合里面，Bloom Filter判断某个元素在一个集合中，那该元素有可能在，有可能不在集合当中。
//   3.Bloom Filter的查找错误率，与位数组大小和哈希函数个数有关，具体错误率计算有相应公式  
//   4.Bloom Filter默认支持add和query查询操作，不支持delete删除操作，原因是存储的状态位有可能也是其他数据的状态位，删除后导致其他
//     元素查找判断出错。
// 
// 假设位数组为     [ ] [ ] [ ] [ ] [ ] [ ] [ ] 
//                  0   1   2   3   4   5   6    上述数组表示一个位数组
// 假设两组哈希函数
// hash1(key)=pos0->   0
// hash2(key)=pos1->   4
// hash3(key)=pos2->   6   位数组变化如下
//                 [ 1 ] [ ] [  ] [ ] [ 1 ] [  ] [ 1 ]
//                   0    1    2   3    4     5    6    
// 
// hash1(key)=pos0->   2
// hash2(key)=pos1->   4
// hash3(key)=pos2->   5
//                 [ 1 ] [   ] [ 1 ] [  ] [ 1-1 ]           [ 1 ] [ 1 ]
//                   0     1     2     3    4(此处有两个1)     5     6  
// 哈希表增加一个元素
//     1.经过K个哈希函数计算，得到bitmap位数组里面的一组位的序号
//     2.把相应的位置置为1 
// 搜索一个元素
//     1.经过K个哈希函数计算，得到bitmap位数组里面的一组位的序号
//     2.判断上面几个位置的值，如果全是1，证明相应的key存在，如果有一个是0，则证明key不在Bloom Filter中
// 无法提供删除操作：比如4号位的存在(不同的key,经过k个哈希函数计算后，可能共用一些位)
// 
// 问题1：Bloom Filter查询一个key值是否存在，如果查出来Key经过K个哈希函数处理后，对应的位都是1，能说明这个key存在吗？
//     Bloom Filter说数据在，其实数据不一定在，比如多个位共用的问题，不能100%确认
//     Bloom Filter判断某个元素不在一个集合中，那么该元素肯定不在集合里面(所以主要应用是判断不存在的情况)
// 
// Bloom Filter应用场景如下：
// 场景一：提示过滤一些非法的网站或者钓鱼网站等等    
//     Bloom Filter将所有可能存在问题网站的URL添加至布隆过滤器当中，当查询当前访问的URL是否在黑名单当中
//         若网址URL不存在，那肯定是白名单上的合法网站，直接访问即可
//         若存在(存在误判)，则会进行提示，当前网站存在风险，进制访问
// 场景二：redis的缓存应用
// 
// 
//

#include <iostream>
#include <vector>
#include "stringhash.h"
#include <string>
using namespace std;

//布隆过滤器类
class BloomFilter {
public:
    BloomFilter(int bitsize = 1471)
        :bitSize_(bitsize) {
        bitMap_.resize(static_cast<size_t>(bitSize_) / 32 + 1);
    }
    void setBit(const char* str) {//添加元素O(1)
        int idx1 = BKDRHash(str) % bitSize_;//计算k组哈希函数的值
        int idx2 = RSHash(str) % bitSize_;
        int idx3 = APHash(str) % bitSize_;
        //将相应的idx1、idx2、idx3这几个位全部置为1
        int index = 0;
        int offset = 0;
        index = idx1 / 32;
        offset = idx1 % 32;
        bitMap_[index] |= (1 << offset);

        index = idx2 / 32;
        offset = idx2 % 32;
        bitMap_[index] |= (1 << offset);

        index = idx3 / 32;
        offset = idx3 % 32;
        bitMap_[index] |= (1 << offset);
    }

    bool getBit(const char* str) {//查询元素O(1)
        int idx1 = BKDRHash(str) % bitSize_;// 计算k组哈希函数的值
        int idx2 = RSHash(str) % bitSize_;
        int idx3 = APHash(str) % bitSize_;
        int index = 0;
        int offset = 0;
        index = idx1 / 32;
        offset = idx1 % 32;
        if (0 == (bitMap_[index] & (1 << offset))) {
            return false;
        }
        index = idx2 / 32;
        offset = idx2 % 32;
        if (0 == (bitMap_[index] & (1 << offset))) {
            return false;
        }
        index = idx3 / 32;
        offset = idx3 % 32;
        if (0 == (bitMap_[index] & (1 << offset))) {
            return false;
        }
        return true;
    }

private:
    int bitSize_;//位图的长度
    vector<int> bitMap_;//位图数组
};

//场景工具函数类
class BlackList {
public:
    void add(string url) {
        blockList_.setBit(url.c_str());
    }
    bool query(string url) {
        return blockList_.getBit(url.c_str());
    }

private:
    BloomFilter blockList_;
};

int main()
{
    BlackList list;
    list.add("http://www.baidu.com");
    list.add("http://www.360buy.com");
    list.add("http://www.tmall.com");
    list.add("http://www.tencent.com");

    string url = "http://www.alibaba.com";
    cout << list.query(url) << endl;
}

