# RP_BASE_CMAKE — STM32L431VCTx CMake 工程

由 `RP_Base`（CubeMX + MDK-ARM）按 `stm32h743-cmake-template` 结构改造而来，
改用 **CMake + Ninja + arm-none-eabi-gcc** 构建，VS Code + clangd 开发。

## 硬件与配置

| 项目 | 值 |
| --- | --- |
| MCU | STM32L431VCTx（Cortex-M4F，LQFP100） |
| Flash | 256 KB @ 0x08000000 |
| SRAM1 | 48 KB @ 0x20000000（主 RAM / 栈 / 堆） |
| SRAM2 | 16 KB @ 0x10000000 |
| 时钟 | MSI 4 MHz → PLL → SYSCLK 80 MHz |
| 外设 | GPIO（PA0 输入，PA2/PB2 输出）、USART1（PA9 TX / PA10 RX，115200） |
| 编译选项 | Debug: `-O0 -g3`；Release: `-Os -g0`；`-mcpu=cortex-m4 -mfpu=fpv4-sp-d16 -mfloat-abi=hard` |

## 目录结构

```
RP_BASE_CMAKE/
├── CMakeLists.txt              # 顶层构建脚本（工程名自动取目录名）
├── CMakePresets.json           # Debug / Release 预设
├── STM32L431VCTX_FLASH.ld      # GNU ld 链接脚本
├── startup_stm32l431xx.s       # GCC 启动文件（ST 官方模板）
├── Core/                       # CubeMX 生成：main / gpio / usart / it / msp / system
├── Drivers/                    # CMSIS + STM32L4xx HAL（完整）
├── BSP/                        # 板级支持代码（BSP_KEY.c/h）
├── APP/                        # 应用层代码（可建子目录）
├── cmake/
│   ├── gcc-arm-none-eabi.cmake # 工具链文件（MCU 编译/链接参数）
│   └── stm32cubemx/CMakeLists.txt  # CubeMX 源文件清单 + STM32_Drivers 库
├── .vscode/                    # clangd / cortex-debug / 任务配置
├── run.sh                      # 一键编译，./run.sh flash 编译并烧录
├── flash / flash-reset         # OpenOCD 烧录配置
└── tools/new_project.sh        # 复制本工程后初始化脚本
```

## 快速开始

```bash
./run.sh            # 全新配置并编译，生成 build/RP_BASE_CMAKE.{elf,bin,hex,map}
./run.sh flash      # 编译后用 OpenOCD 烧录
```

手工 CMake 方式：

```bash
cmake -G Ninja -B build -DCMAKE_TOOLCHAIN_FILE=cmake/gcc-arm-none-eabi.cmake -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

## 新增代码

- **BSP**：把 `.c` / `.h` 放进 `BSP/`，`CMakeLists.txt` 用 `GLOB_RECURSE` 自动收集，新增文件无需改脚本，重新编译即可。
- **APP**：把 `.c` 放进 `APP/`（支持子目录），头文件可放 `APP/` 或 `APP/Inc/`，同样自动收集。
- **新增外设**：在 CubeMX 中启用后重新生成 `Core/` 与 `cmake/stm32cubemx/`；旧的 CubeMX 工程未启用的 HAL 驱动由 `HAL_AUTO_ALL_SOURCES`（默认 ON）自动补齐，不会漏 `.c`。手动模式可 `-DHAL_AUTO_ALL_SOURCES=OFF`。

## 与模板的差异

- 工具链参数由 H7（`cortex-m7 / fpv5-d16`）改为 L431（`cortex-m4 / fpv4-sp-d16`）。
- 链接脚本按 L431VC 重写：Flash 256K、RAM 48K、SRAM2 16K。
- 启动文件换成 ST 官方 GCC 版 `startup_stm32l431xx.s`。
- 增加 `Core/Src/sysmem.c`、`Core/Src/syscalls.c`（GCC/newlib 所需，Keil 工程原先没有）。
- 用户目录沿用原工程结构：`BSP/`、`APP/`，而非模板的 `User/Inc`、`User/Src`。
- OpenOCD 目标由 `stm32h7x.cfg` 改为 `stm32l4x.cfg`，调试设备改为 `STM32L431VCTx`。

## 注意

- `RP_Base.ioc` 中 Toolchain 仍是 MDK-ARM；若用 CubeMX 重新生成，请将 Toolchain 选为 CMake 并先备份 `cmake/stm32cubemx/CMakeLists.txt`（CubeMX 会覆盖该目录）。
- `run.sh` 每次都会删除 `build/` 全量重编（沿用模板行为）。
- `flash` 默认使用 CMSIS-DAP 接口；若使用 ST-Link，按注释切换 `interface/stlink.cfg`。
