//题目描述
//   路人甲准备跑n圈来锻炼自己的身体，他准备分多次（>1）跑完，每次都跑正整数圈，然后休息下再继续跑。
//   为了有效地提高自己的体能，他决定每次跑的圈数都必须比上次跑的多,设第一圈数不能小于1,那么请问他可以
//   有多少中跑完这20圈的方案,输出方案总数，以及每种方案的排序。
//输入格式
//   一行一个整数，代表n
//输出格式
//   一个整数表示表示跑完这个n圈的方案数 
//
//

#include <iostream>
#include <vector>
using namespace std;

//方法1：暴力循环法
vector<vector<int>> generateSchemesIterative(int total_circles) {
    vector<vector<int>> all_schemes;
    // 最多6次拆分 (1+2+3+4+5+6=21>20)
    for (int i1 = 1; i1 <= total_circles; ++i1) {
        for (int i2 = i1 + 1; i1 + i2 <= total_circles; ++i2) {
            // 2次拆分
            if (i1 + i2 == total_circles) {
                all_schemes.push_back({ i1, i2 });
                continue;
            }
            for (int i3 = i2 + 1; i1 + i2 + i3 <= total_circles; ++i3) {
                // 3次拆分
                if (i1 + i2 + i3 == total_circles) {
                    all_schemes.push_back({ i1, i2, i3 });
                    continue;
                }
                for (int i4 = i3 + 1; i1 + i2 + i3 + i4 <= total_circles; ++i4) {
                    // 4次拆分
                    if (i1 + i2 + i3 + i4 == total_circles) {
                        all_schemes.push_back({ i1, i2, i3, i4 });
                        continue;
                    }
                    for (int i5 = i4 + 1; i1 + i2 + i3 + i4 + i5 <= total_circles; ++i5) {
                        // 5次拆分
                        if (i1 + i2 + i3 + i4 + i5 == total_circles) {
                            all_schemes.push_back({ i1, i2, i3, i4, i5 });
                            continue;
                        }
                        // 6次拆分
                        for (int i6 = i5 + 1; i1 + i2 + i3 + i4 + i5 + i6 <= total_circles; ++i6) {
                            if (i1 + i2 + i3 + i4 + i5 + i6 == total_circles) {
                                all_schemes.push_back({ i1, i2, i3, i4, i5, i6 });
                            }
                        }
                    }
                }
            }
        }
    }
    return all_schemes;
}

//方法2：递归法
//参数1:int remaining：表示当前还剩下多少圈需要分配
//参数2:int last：记录上一次分配的圈数，确保严格递增
//参数3:vector<int>& current_scheme：存储当前正在构建的分配方案
//参数4:vector<vector<int>>& all_schemes：收集所有完整方案
void findSchemesRecursive(int remaining, int last, vector<int>& current_scheme, vector<vector<int>>& all_schemes) {
    // 递归终止条件：剩余圈数为0且至少拆分两次
    if (remaining == 0 && current_scheme.size() > 1) {
        all_schemes.push_back(current_scheme);
        return;
    }
    // 尝试所有可能的下一圈数
    for (int i = last + 1; i <= remaining; ++i) {
        current_scheme.push_back(i);
        findSchemesRecursive(remaining - i, i, current_scheme, all_schemes);
        current_scheme.pop_back(); // 回溯
    }
}

vector<vector<int>> generateSchemesRecursive(int total_circles) {
    vector<vector<int>> all_schemes;
    vector<int> current_scheme;
    findSchemesRecursive(total_circles, 0, current_scheme, all_schemes);
    return all_schemes;
}
//详细模拟递归流程-----以total_circles=5为例
//all_schemes = []     // 所有有效方案
//current_scheme = []  // 当前方案
//remaining = 5        // 剩余需要分配的圈数
//last = 0             // 上一个分配的圈数（初始为0）
//第一层递归 (remaining=5, last=0)
//    findSchemesRecursive(5, 0, [], [])
//选择i=1
//┌─[i = 1]→ remaining = 5 - 1 = 4, last = 1, current = [1]
//│  findSchemesRecursive(4, 1, [1], [])
//│
//│  ┌─[i = 2]→ remaining = 4 - 2 = 2, last = 2, current = [1, 2]
//│  │  findSchemesRecursive(2, 2, [1, 2], [])
//│  │  → 无法继续（i从3开始但3 > remaining = 2）
//│  │  ← 回溯：current = [1](移除2)
//│  │
//│  ├─[i = 3]→ remaining = 4 - 3 = 1, last = 3, current = [1, 3]
//│  │  findSchemesRecursive(1, 3, [1, 3], [])
//│  │  → 无法继续（i从4开始但4 > remaining = 1）
//│  │  ← 回溯：current = [1](移除3)
//│  │
//│  └─[i = 4]→ remaining = 4 - 4 = 0, last = 4, current = [1, 4]
//│     findSchemesRecursive(0, 4, [1, 4], [])
//│     → 满足条件！记录方案[1, 4]
//│     all_schemes = [[1, 4]]
//│     ← 回溯：current = [1](移除4)
//│
//← 回溯：current = [](移除1)
// 
//上岁数调用堆栈可视化
//graph TD
//A[L1:i = 1循环开始] -- > B[push 1]
//B-- > C[L2:i = 2, 3, 4处理]
//C-- > D[处理i = 4完成]
//D-- > E[pop 4]
//E-- > F[L2函数结束]
//F-- > G[回到L1的循环末尾]
//G-- > H[pop 1]  // 这是第一层循环的pop
// 
// 
//选择 i=2
//┌─[i = 2]→ remaining = 5 - 2 = 3, last = 2, current = [2]
//│  findSchemesRecursive(3, 2, [2], [[1, 4]] )
//│
//│  ┌─[i = 3]→ remaining = 3 - 3 = 0, last = 3, current = [2, 3]
//│  │  findSchemesRecursive(0, 3, [2, 3], [[1, 4]] )
//│  │  → 满足条件！记录方案[2, 3]
//│  │  all_schemes = [[1, 4], [2, 3]]
//│  │  ← 回溯：current = [2](移除3)
//│  │
//│  → 无更多选择（i从4开始但4 > remaining = 3）
//│  ← 回溯：current = [](移除2)



// 通用输出函数
void printSchemes(const vector<vector<int>>& schemes) {
    cout << "方案总数:" << schemes.size() << endl;
    for (const auto& scheme : schemes) {
        for (size_t i = 0; i < scheme.size(); ++i) {
            if (i > 0) cout << " , ";
            cout << scheme[i];
        }
        cout << endl;
    }
}

int main() {
    int total_circles = 5;
    cout << "===== 暴力循环法 =====" << endl;
    vector<vector<int>> iterative_schemes = generateSchemesIterative(total_circles);
    printSchemes(iterative_schemes);

    cout << "\n===== 递归法 =====" << endl;
    vector<vector<int>> recursive_schemes = generateSchemesRecursive(total_circles);
    printSchemes(recursive_schemes);

    return 0;
}


