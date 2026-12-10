```
/*
 * 1.类型模板参数 
 * template <typename T>
 */
template <typename T>
class Box {
public:
    T value;
    Box(T v) : value(v) {}
    T get() const { return value; }
};

Box<int>    bi(42);        // T = int
Box<double> bd(3.14);      // T = double
Box<std::string> bs("hi"); // T = std::string
```

```
/*
 * 2.非类型模板参数
 * template <size_t N>
 */
#include <array>
#include <cstddef>

template <size_t N>
struct FixedArray {
    int data[N];                      // N 必须是编译期常量 → 可作数组维度
    static constexpr size_t size = N;
};

FixedArray<5>  a;    // N = 5,  data 是 int[5]
FixedArray<10> b;    // N = 10, 和 a 是不同类型
```

```
/*
 * 3.模板模板参数(Template Template Parameter) 
 *   template <template<class> class C>
 */
#include <vector>
#include <list>
#include <deque>
#include <stack>

// C 是一个"接受一个类型参数"的模板
template <typename T, template <typename> class C = std::vector>
class MyStack {
    C<T> data;   // 用 C 实例化:C<T>
public:
    void push(const T& v) { data.push_back(v); }
    void pop()            { data.pop_back(); }
    T top() const         { return data.back(); }
    bool empty() const    { return data.empty(); }
};

MyStack<int>             s1;   // 底层 std::vector<int>
MyStack<int, std::list>  s2;   // 底层 std::list<int>
MyStack<double, std::deque> s3; // 底层 std::deque<double>
```
