# 16 条指令模型机微程序设计

计算机组成与系统结构课程设计，收的是设计表格，不是 C++ 程序。

- `docs/microinstruction_table.csv`：46 行 × 30 列微指令表，UTF-8 BOM，可以直接用 Excel 打开
- `docs/isa_encoding.txt`：16 条指令的助记符、指令码和长度对照

指令集包括 ADD、SUB、AND、DEC、OUT、RL、RRC、MOV、LDI、CLR、LDA、STA、JMP、JC、JZ、HALT。指令码高 4 位是操作码，Rs、Rd 各占 2 位对应 R0~R3。执行阶段微地址由取指微指令 UPC 的第 10、9 位拼接 IR7~IR4 与低位 00000 得到，例如 RL Rd 的操作码是 0101，入口微地址 11 0101 00000，即 6A0H。

用实验指导书的 check_1.asm（13 条非转移指令）和 check_2.asm（3 条转移指令）验证，正确结果 R0~R3 显示 00112233、IOL 显示 33。调试中处理过 JZ / JC 状态位读取与微地址切换的时序问题，以及 LDA / STA / JMP 读取 16 位地址时 BL、BH 顺序颠倒的问题。检测程序截图和运行截图在配套报告里。
