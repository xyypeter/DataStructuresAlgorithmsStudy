//105贪心算法理论
// 当一个问题具有最优子结构性质时，可以使用动态规划法求解，但有时候使用贪心算法更加简单，更直接的求解问题
// 加入使用动态规划算法中的硬闭选择问题，使用贪心算法来解决，贪心算法总是做出在当前看来最好的选择，也就是说贪心算法并不从整体最优考虑
// 它所做出的选择知识在某种意义上的局部最优解，当然最终希望贪心算法得到的最终结果也是最优的。
//
//柜台问题: 
// m个柜台提供服务，每个柜台给一个客户提供服务的时间时t(用数组表示每一个柜台提供服务的时间)，
// 问如何排列，使得柜台给所有用户提供服务的时间最少？？？？？
// 
//
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

//描述柜台
struct Counter {
    bool operator < (const Counter& counter) const {
        return time < counter.time;
    }
    int id;  //柜台id
    int time;//柜台提供服务所花费的时间
};

int main() {
    //定义需要的变量
    int arr[] = { 3,2,4 };                     //每一台柜台提供服务的时间
    const int m = sizeof(arr) / sizeof(arr[0]);//柜台的数量
    int n = 15;                                //办理业务的人数
    //定义柜台信息数组，初始化柜台id和time
    Counter cons[m];
    for (int i = 0; i < m; ++i) {
        cons[i].id = i;
        cons[i].time = arr[i];
    }
    //按照柜台提供服务的时间升序排列3,2,4 变为 2->3->4
    sort(cons, cons + m);
    
    //记录最少时间和用户数量
    int mintime = 0;  // 当前所有人服务完的最小总时间
    int x[m] = { 0 }; //  x[i] 记录第 i 个 cons 柜台已经分配了多少人

	for (int i = 0; i < n; ++i) {
		//假设按排至0号柜台的时间
		int time = cons[0].time * (x[0] + 1);   
		//假设我们先考虑把人分配给当前最快的柜台（即 cons[0]，也就是服务时间最短的柜台）
		//计算“如果再加一个人，总耗时是多少”，并保存为 time。
		//总结:
		// x[0] + 1 是预估未来的服务数量，不是实际的数量，只是临时试探一下「如果当前再分配一人过去，会怎么样」
		// 然后算法会比较各柜台加上这一个人的总时间，选择最小的那个柜台进行分配，
		// 这就是贪心策略：每次都找当前服务完得最快的柜台分配下一个人。
		
		// 再遍历其它的柜台，看是否可以得到更少的花费时间
		int j = 1;
		for (; j < m; ++j) {
			int t = cons[j].time * (x[j] + 1);
			if (t <= time) {      //如果某个柜台 j 再加一个人后的时间更小（或者相同），那我们就分配给它
				x[j]++;           //更新它的分配数量 x[j]++
				if (t > mintime) {//如果该柜台当前服务所需时间大于之前记录的 mintime，就更新这个值
					mintime = t;
				}
				break;
			}
		}
		//如果所有柜台加人都不如 cons[0]，就分给 cons[0]
		if (j == m) {
			x[0]++;
			mintime = cons[0].time * x[0];// 新添加了一个人，整体花费的时间变得更长了，更新mintime
			//思考此处为什么 mintime = cons[0].time * x[0] 而不是 cons[0].time * (x[0] + 1)？
			//因为:
			// 我们最终确定：把这个人分配给 cons[0] 柜台（服务时间最短那个）
			// 所以执行了x[0]++ ——此时 x[0] 已经是新值了，再计算当前这个柜台的总耗时就应该是 cons[0].time * x[0]
			// （也就是新的人已经加上了）
			//
			//
		}
	}
	cout << mintime << endl;
	for (int i = 0; i < m; ++i) {
		cout << arr[cons[i].id] << " : " << x[i] << endl;
	}
    return 0;
}
