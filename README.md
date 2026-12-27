References:
- [raylib](https://www.raylib.com/examples.html)
- [youtube](https://www.youtube.com/watch?v=AniAoJC6QAc&t=340s)
- [Intro to Raylib](https://github.com/vimichael/intro-to-raylib)

Notes:
* Makefile:
    其中缩进必须是 tab！
    -I导入头文件目录
    -L导入lib目录
    -lraylib 等价于 libraylib.[a/so/o]
    -g 添加调试信息，可以进行 gdb ./main
* gdb
  r: run
  b: b 行号、方法名、地址
  n: next 单步执行：不进入函数
  s: step 单步执行：进入函数
  fin: finish 执行玩当前函数并返回
  c: continue 跑到下个断点
  q: quit
  p: print <expr>
  disp: display <expr> 每次停止自动打印
  bt: backtrace 显示调用堆栈

Usage:
    $ cd d:/code-repository/test/
    $ make

进度
    1. [bili](https://www.bilibili.com/video/BV1mP9YBTEgJ)
    2. [24]

C Learning notes:
    1. static
       - 在 struct 或 class 外：只对当前 translation unit 可见
       - 在 struct 或 class 内：多个实例共享一个变量
       - 局部变量的 static: 
           static int i = 0; 后续重新运行这个代码块（比如方法）时，i 的值不会变为 0 ！
               作用域：只在局部可见
               生命域：可以继承上次的值
    2. etern 
       去外部 translation unit 寻找这个变量
    3. 流程
       a. 预处理(处理所有#开头代码)
       b. 编译，输出为汇编代码
       c. 汇编，输出为机器码
       d. 链接，给申明找定义
    4. struct & class
       - struct: 默认所有内部属性和方法都是 public，想要 private 需申明；
       - class: 和struct相反；其他没有任何区别！
    5. reference
       引用申明时必须初始化；它本质不是变量，就是个别名！
       同个引用一旦申明，不能再指向别的变量！
       int a = 12;
       int& b = a;
       int c = 13;
       b = c; // 此时就等价于写 a = c，而不是让 b 这个引用指向 c；
