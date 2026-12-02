# Makefile 构建与下载

目标为 STM32F407VET6（Cortex-M4F，Flash 512 KB，SRAM 128 KB，另有 64 KB CCM 未使用）。链接脚本为 `STM32F407VE.ld`，USER 目录中的 Keil 工程及调试配置已移除。
需要将 GNU Arm Embedded 工具链和 GNU make 加入 PATH；本机已检测到 STM32CubeCLT 的 arm-none-eabi-gcc 和 D:/Mingw/mingw64/bin/make.exe。

在项目根目录打开 PowerShell：

```powershell
make -j8             # 编译，输出 build/WHEELTEC.elf、.hex、.bin 和 .map
make flash           # 编译、下载、校验并复位运行
make reset           # 复位运行
make clean           # 删除 build 目录
```

OpenOCD 默认目录为 `D:/ProgramFiles/OpenOCD-20230103-0.12.0`，默认下载器为 **ST-Link，SWD 接口**。连接 SWDIO、SWCLK、GND 和目标板参考电压，并给目标板供电。配置使用软件复位，不要求接 NRST。

可覆盖 OpenOCD 路径：

```powershell
make flash OPENOCD_ROOT=D:/your/openocd
```

`INTERFACE` 可覆盖默认的 `interface/stlink.cfg`；使用其他下载器时，还需要同步调整 `openocd.cfg` 中的 `transport select hla_swd`（例如 CMSIS-DAP 使用 `swd`）。

调试时先运行 `make debug`，在另一个终端执行：

```text
arm-none-eabi-gdb build/WHEELTEC.elf
target extended-remote localhost:3333
monitor reset halt
load
continue
```

`sources.mk` 显式列出源文件，新增业务源文件时将路径加入 `C_SOURCES`。GCC 适配文件 `gcc_syscalls.c`、`gcc_compat.h` 位于 `SYSTEM/gcc/`。FreeRTOS 使用基于项目内 V9.0.0 RVDS 代码转换的 GCC 移植层；保留原 SysTick 入口与 SVC/PendSV 映射，支持浮点上下文切换。启动文件完成 .data/.bss 初始化；printf 通过 newlib `_write` 转发到原 USART2 `fputc`，启用浮点格式输出。

GCC 构建采用 `-fcommon` 兼容原代码的重复暂定定义，采用 `-fno-strict-aliasing` 兼容原代码中的类型转换。newlib 的 C 堆为 512 字节，主栈预留 1024 字节，与原启动文件一致；FreeRTOS 的 heap_4 独立使用 configTOTAL_HEAP_SIZE。

构建通过不代表上板验证通过。原业务代码仍有格式参数、未初始化变量等编译警告；首次上板应架空车轮，检查串口、任务调度、USB 手柄与电机控制。
