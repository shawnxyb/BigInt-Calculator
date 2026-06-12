# BigInt Expression Calculator

这是一个 C++ 大整数四则运算器，代码结构基本沿用原工程思路：

- `BigInt`：负责大整数存储和四则运算
- `DoubleStackEvaluator`：双栈表达式求值
- `RPNEvaluator`：调度场算法，中缀表达式转后缀表达式再求值
- `FFT`：为大整数乘法增加 FFT 优化

## 一、支持功能

- 大整数加法
- 大整数减法
- 大整数乘法
- 大整数除法
- 括号
- 运算符优先级
- 负数，例如 `-5 * 6`、`1--2`
- 除零错误提示

## 二、大整数存储方式

每个 `int` 存 3 位十进制数：

```cpp
static const int BASE = 1000;
static const int WIDTH = 3;
```

例如：

```txt
123456789
```

内部存储为：

```txt
[789, 456, 123]
```

低位在前，高位在后。

## 三、乘法设计

本工程保留普通竖式乘法，同时加入 FFT 乘法。

```txt
小规模数据：普通乘法
大规模数据：FFT 乘法
```

这样做的原因：

- 普通乘法代码简单，适合小数据
- FFT 乘法适合大数据，可以体现算法优化
- 两种方法自动切换，使用者不需要手动选择

## 四、表达式求值

工程保留两种表达式求值方法：

1. 双栈法：`DoubleStackEvaluator`
2. 后缀表达式法：`RPNEvaluator`

主程序默认使用双栈法，输入 `test` 可以同时测试两种方法。

## 五、编译运行

Linux / macOS / MinGW：

```bash
make
./calculator
```

如果不用 Makefile，也可以直接编译：

```bash
g++ -std=c++11 -O2 main.cpp BigInt.cpp FFT.cpp DoubleStackEvaluator.cpp RPNEvaluator.cpp ExpressionUtils.cpp -o calculator
```

## 六、运行示例

```txt
BigInt Expression Calculator
Input expression to calculate.
Input test to run tests, q to quit.
>>> 12345678901234567890 * 98765432109876543210
1219326311370217952237463801111263526900
>>> (12345 + 67890) * 99999
8023419765
>>> 100 / -3
-33
>>> q
```

## 七、项目亮点

- 使用分块存储实现任意长度整数
- 支持正负数和括号表达式
- 同时实现双栈法和调度场算法
- 乘法加入 FFT 优化
- 工程结构清晰，适合课程大项目展示

## 八、当前不足

- FFT 使用 `double`，极大规模数据下可能存在精度风险
- 除法仍然是试商法，不是最高效的除法算法
- 只支持整数运算，不支持小数
- 错误提示还可以进一步细化
