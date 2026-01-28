//题目:
// 写一个自定义类型MyInt,支持两个MyInt对象使用“+”相加，并支持cout<<操作
//

#include <iostream>
using namespace std;

class MyInt {
private:
    int value;//存储整数值
public:
    MyInt(int val) :value(val) {}            //构造函数
    //在 C++ 里，成员函数有一个隐含的 this 指针，它指向调用该成员函数的对象
    MyInt operator+(const MyInt& rhs) const {//重载加法运算符
        return MyInt(this->value + rhs.value);
    }
    //写法1
    //std::ostream& operator<<(std::ostream& os) {
    //    return os << this->value;
    //}
    //思考如何按照上述编写将会发生什么？？？
    //c <<std::cout<< std<<endl;
    //在通常情况下，我们习惯使用 std::cout << obj; 这种形式，而不是 obj << std::cout;
    //所以出现下面的方式
    //

    //写法2：友元声明允许外部函数访问私有成员
    //将 operator<< 重载为 MyInt 类的友元函数
    //友元函数并非类的成员函数，不过它能够访问类的私有成员
    //参数1：std::ostream& os 代表输出流对象
    //参数2：const MyInt& myInt 代表要输出的 MyInt 对象
    friend std::ostream& operator<<(std::ostream& os, const MyInt& myInt) {
        return os << myInt.value;
    }
};

class MyIntTest {
private:
    int value;//用于存储数值
public:
    MyIntTest(int val) :value(val) {}//构造函数
    MyIntTest operator+(const MyIntTest& rhs) const {
        return MyIntTest(this->value + rhs.value);
    }
    friend std::ostream& operator<<(std::ostream& os, const MyIntTest& myInt) {
        return os << myInt.value;
    }
};

int main() {
    MyInt a(5);
    MyInt b(10);
    MyInt c = a + b;
    cout << "C = " << c << endl;
}

//详细分析上述写法1和写法2
//
//写法1:成员函数形式
/*
std::ostream& operator<<(std::ostream& os) {
    return os << this->value;
}
特点如下:
1.成员函数形式：此函数是 MyInt 类的成员函数。
2.隐含的 this 指针：成员函数的第一个参数是隐式的 this 指针，因此实际调用时，
  operator<< 的左操作数是 MyInt 对象，右操作数是 std::ostream 对象。
3.调用方式：必须通过 MyInt 对象调用，
  例如：
      MyInt obj(42);
      obj << std::cout;  // 等价于 obj.operator<<(std::cout)
存在的问题:
   1.语法反人类:用户习惯使用 std::cout << obj，而不是 obj << std::cout
   2.无法链式调用,无法实现std::cout << obj1 << obj2 的链式操作
*/

//写法2:友元函数形式
/*
friend std::ostream& operator<<(std::ostream& os, const MyInt& myInt) {
    return os << myInt.value;
}
特点:
1.非成员函数：此函数是独立的函数，但声明为 MyInt 的友元，因此可以访问私有成员 value
2.参数顺序正确：第一个参数是 std::ostream，第二个参数是 MyInt，符合 std::cout << obj 的语法
3.调用方式
  例如：
       MyInt obj(42);
       std::cout << obj;  // 正常调用
解决上述存在的问题:
  1.符合标准输出语法
  2.支持链式调用
*/

//关键区别总结：
//特性	                  写法1（成员函数）	                          写法2（友元函数）
//参数顺序	             obj << std::cout（反直觉）	             std::cout << obj（符合直觉）
//左操作数类型	            必须是类对象	                             任意类型（如ostream）
//函数归属	                类成员函数	                            独立函数（需声明为友元）
//访问私有成员	          直接通过 this 访问	                           通过友元权限访问
//链式调用	                    不支持	                                    支持
//典型应用场景	          赋值运算符=、下标运算符[]等	                 输入输出运算符<< >>等
//