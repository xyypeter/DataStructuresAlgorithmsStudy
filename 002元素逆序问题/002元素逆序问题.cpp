// 002元素逆序问题
// helloworld
// 对上述字符串使用双指针进行逆序对调
//
#include <iostream>
#include <string.h>
using namespace std;

void Reverse(char arr[], int size) {
    char* p = arr;
    char* q = arr + size - 1;
    while (p < q) {
        char temp = *p;
        *p = *q;
        *q = temp;
        p++;
        q--;
    }
}

int main()
{
    char arr[] = "helloworld";
    Reverse(arr, strlen(arr));
    cout << "arr=" << arr << endl;
}
