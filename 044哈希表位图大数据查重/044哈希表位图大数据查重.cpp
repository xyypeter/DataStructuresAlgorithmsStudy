// 044哈希表位图大数据查重

#include <iostream>
#include <vector>
#include <stdlib.h>
#include <time.h>
#include <memory>
using namespace std;

//位图
//位图法就是用一个位(0或者1)来表示存储数据的状态，比较适合状态简单，数据量比较大，要求内从使用率低的问题场景
// 
//原始数据序列为 7 8 12 15 16 19   char bitmap[19/8+1];=======>char bitmap[3] 
// 
// bitmap    [ 0 0 0 0 0 0 0 0 ] [ 0 0 0 0 0 0 0 0 ] [ 0 0 0 0 0 0 0 0 ]
//                   0                    1                   2
//           已7为例子，int index=7/8=> 7这个数据对应的位在0号元素上  
//                     int offset=7%8=>7 ,即第一个0
// bitmap    [ 1 0 0 0 0 0 0 0 ] [ 0 0 0 0 0 0 0 0 ] [ 0 0 0 0 0 0 0 0 ] 
//             7 6 5 4 3 2 1 0
// 总结步骤如下：
//             1.需要知道元素序列的最大值，根据最大值来定义bitmap位图数组
//             2.根据 / 和 % 的两个操作，映射元素对应的位
//             3.读取该位的值0或者1 
// 如何获取该位的值？？？？bitmap[index]  
//     按位与（&）：常用于清除特定位、检查特定位的值、权限控制等场景=============>求值
//     ===》bitmap[index] &（1<<offset）,即&一个此位为1，其余位为0的一个值，原始位置=0结果=0.原始位置=1结果大于0    
// 如何将此位置置为1？？？？
//     按位或（|）：常用于设置特定位、合并标志、启用特定功能、状态更新等场景======>赋值 
//     ===》bitmap[index] = bitmap[index] |（1<<offset）       
//  
// 

/*
问题描述如下：有1亿个整数，最大值不超过1亿，问都有哪些元素重复了？
             谁是第一个重复的？
             谁是第一个不重复的(1个位保存数据的状态，2个位保存数据的状态)？   内存限制100M

1亿 = 100M
100M * 4 = 400M * 2 = 800M(链式哈希表还有一个地址域)

位图算法
int bitmap[100000000/32+1]   3.2M

//位图法有一个很大的缺点，就是数据没有多少，但是最大值却很大，比如10个整数，最大值是10亿，
//那就得按照10亿这个数字计算开辟,位图数组的代销，太浪费内存空间

位图使用场景，推荐的数据序列：数据的个数 >= 序列里面数字的最大值相当
*/


int main()
{
    vector<int> vec{ 12,78,90,78,123,8,9,90 };
    //定义数组位图
    int max = vec[0];
    for (int i = 1; i < vec.size(); i++) {
        if (vec[i] > max)
            max = vec[i];
    }
    //int* bitmap = new int[max / 32 + 1]();
    //int 类型在大多数平台上通常是 32 位，最大值为 2^31 - 1（大约 21 亿）
    //如果 max 的值非常大（比如几百亿），在执行 max / 32 + 1 时，结果会超出 int 类型的最大值，从而引发溢出，导致程序错误或未定义行为
    //std::size_t 是无符号整数类型，通常用于表示对象的大小或容器的元素个数，它的范围足够大，可以容纳非常大的数字。
    //或者采用long long 类型防止溢出
    //int* bitmap = new int[static_cast<long long>(max) / 32 + 1]();
    int* bitmap = new int[static_cast<std::size_t>(max) / 32 + 1]();
    unique_ptr<int> ptr(bitmap);
    //找到重复出现的第一个数字
    for (auto key : vec) {
        int index = key / 32;
        int offset = key % 32;
        //取出key对应的位的值
        if (0 == (bitmap[index] & (1 << offset))) {
            bitmap[index] = bitmap[index] | (1 << offset);
        }
        else {
            cout << key << " 重复出现过！" << endl;
        }
    }
    return 0;
}
