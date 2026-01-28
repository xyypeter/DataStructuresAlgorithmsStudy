// 046大小根堆解决TopK
// 
//原始序列为 64 45 52 80 66 68 0 2 18 75  
// 求出上面序列中值最小的前三个元素，若使用常规的排序将原始序列排序，时间复杂度为O(n^2) O(nlogn)
// 若要求能够在O(n)线性时间内找到topK的元素呢？显示常规排序不否和操作
// 
// 所以求出上面序列中值最小的前三个元素-》需要一个大根堆(堆顶元素的值是最大)，思想:把大根堆堆顶的大致不断的淘汰，放入小值
// 用前三个元素建立大根堆
//     64                                                                                        
//  45     52       显然80 66 68 都比64大(即大于大根堆的所有元素)，直接pass
// 
// 当拿到0的时候，<64------>64出堆，得到新的大根堆      
//     52
// 45       0  
//
// 接着是 2 < 堆顶-------》45出堆
//     45
//  0      2
// 接着是 18 < 堆顶------》18出堆
//     18
//  0      2
// 75直接放弃
// 
// 显然上述代码符合，在线性时间O(n)的时间内,就是对原始序列的遍历比较，大根堆的调整(O(log k))至与树的层数有关系)与原始数据规模无关系
// 总的时间复杂度 O(log k)*O(n),log k为常数值直接省略
// 
// 求出上面序列中值最大的前三个元素，需要小根堆(堆顶元素最小)，核心思想:用K个元素构建小根堆，将堆顶小元素不断淘汰，将大元素放进来
//     45
// 52      64     
// 
// 80大于45，放入二叉堆，得到新的二叉堆
//     52
// 64      80
// 66大于52，放入二叉堆，得到新的二叉堆
//     64
// 66      80
// 68大于64，放入二叉堆，得到新的二叉堆
//     66
// 68      80
// 0 2 18直接pass
// 
// 75大于66，放入二叉堆，得到新的二叉堆
//     68
// 75      80
//

#include <iostream>
#include <vector>
#include <stdlib.h>
#include <time.h>
#include <queue>         //其中包括队列和优先级队列
#include <functional>
#include <unordered_map>
using namespace std;

// 问题1：求vec中值最小的前5个元素
void test1() {
    vector<int> vec;
    srand(time(NULL));
    for (int i = 0; i < 1000; i++) {
        vec.push_back(rand() % 10000);
    }
    // 创建一个空的最大堆优先队列
    priority_queue<int> maxheap;
    int k = 5;
    for (int i = 0; i < 5; i++) {
        maxheap.push(vec[i]);//有前五个元素构建一个大根堆
    }
    //遍历剩余的元素直到最后
    for (int i = 5; i < vec.size(); i++) {
        if (maxheap.top() > vec[i]) {
            maxheap.pop();//弹出栈顶
            maxheap.push(vec[i]);//添加新的元素，重新构建大根堆
        }
    }
    //输出最终的结果
    while (!maxheap.empty()) {
        cout << maxheap.top() << " ";
        maxheap.pop();
    }
    cout << endl;
}
// 问题2：求vec中值最大的前5个元素
void test2() {
    vector<int> vec;
    srand(time(NULL));
    for (int i = 0; i < 1000; i++) {
        vec.push_back(rand() % 10000);
    }
    // 创建一个空的最大堆优先队列
    priority_queue<int,vector<int>,greater<int>> minheap;
    //vector<int> 表示 priority_queue 使用一个 vector 来存储元素
    //priority_queue 是一个最大堆
    //greater<int> 是一个标准库中的函数对象，表示小于比较，也就是说，比较器会使得 priority_queue 变成最小堆
    
    for (int i = 0; i < 5; i++) {
        minheap.push(vec[i]);//使用前五个元素构建小根堆
    }

    //遍历剩余元素
    for (int i = 5; i < vec.size(); i++) {
        if (minheap.top() < vec[i]) {
            minheap.pop();//弹出栈顶
            minheap.push(vec[i]);//添加新元素，重新构建小根堆
        }
    }
    //输出最终的结果
    while (!minheap.empty()) {
        cout << minheap.top() << " ";
        minheap.pop();
    }
    cout << endl;
}

//问题3：统计重复次数最小的前3个数字,遇到统计问题，优先想到#include <unordered_map>
void test3() {
    vector<int> vec;
    srand(time(NULL));
    for (int i = 0; i < 10000; i++) {
        vec.push_back(rand() % 1000);
    }
    int k = 3;
    unordered_map<int, int> map;
    for (auto key : vec) {
        map[key]++;
    }
    //放入大根堆的时候，需要放key-value键值对
    //struct pair { // store a pair of values
    // using first_type = _Ty1;
    // using second_type = _Ty2;
    // .....
    using Type = pair<int, int>;
    //定义为pair<int,int>,表示一个整数对,建议源码如上，
    //first表示键值
    //second表示重复次数
    using Comp = function<bool(Type&, Type&)>;
    //Comp是一个函数类型，接收两个Type类型并返回一个bool值，此函数用于在堆中比较元素，决定堆的顺序
    priority_queue<Type, vector<Type>, Comp> maxheap([](Type& a, Type& b)->bool {return a.second < b.second; });
    //priority_queue 是 C++ STL 中提供的一个容器适配器，用于实现优先队列(通常是堆),它会根据指定的比较函数自动调整堆中的元素顺序。
    //Type 是堆中的元素类型，这里是 pair<int, int>。
    //vector<Type> 是底层容器，堆会使用 vector 来存储数据。
    //Comp 是自定义的比较函数类型，用于定义堆的排序规则。
    //[](Type& a, Type& b) -> bool是lambda 表达式，接收两个 Type& 类型的引用参数（即两个 pair<int, int>），并返回一个 bool 类型的值

    //lambda表达式语法：[捕获列表](参数列表)->返回类型 {函数体}
    //捕获列表（[]）：    指定如何捕获外部变量，允许 lambda 访问外部作用域中的变量。
    //参数列表（()）：    指定 lambda 函数的输入参数，就像普通函数一样。
    //返回类型（->类型）： 指定 lambda 的返回值类型（通常 C++ 可以推导类型，也可以省略）。
    //函数体（{}）：      定义 lambda 执行的具体代码。

    auto it = map.begin();
    for (int i = 0; i < k; i++, ++it) {
        maxheap.push(*it);
    }

    for (; it != map.end(); ++it) {
        if (maxheap.top().second > it->second) {
            maxheap.pop();
            maxheap.push(*it);
        }
    }

    while (!maxheap.empty())
    {
        cout << "key:" << maxheap.top().first
            << " cnt:" << maxheap.top().second << endl;
        maxheap.pop();
    }
}

//问题4：统计重复次数最大的前3个数字,遇到统计问题，优先想到#include <unordered_map>
void test4() {
    vector<int> vec;
    srand(time(NULL));
    for (int i = 0; i < 10000; i++) {
        vec.push_back(rand() % 1000);
    }
    int k = 3;
    unordered_map<int, int> map;
    for (auto key : vec) {
        map[key]++;
    }
    using Type = pair<int, int>;
    using Comp = function<bool(Type&, Type&)>;
    priority_queue<Type, vector<Type>, Comp> minheap([](Type& a, Type& b)->bool {return a.second > b.second; });

    auto it = map.begin();
    for (int i = 0; i < k; i++, ++it) {
        minheap.push(*it);
    }

    for (; it != map.end(); ++it) {
        if (minheap.top().second < it->second) {
            minheap.pop();
            minheap.push(*it);
        }
    }

    while (!minheap.empty()){
        cout << "key:" << minheap.top().first
            << " cnt:" << minheap.top().second << endl;
        minheap.pop();
    }

}

int main()
{
    //test1();
    //test2();
    //test3();
    test4();
    return 0;
}

