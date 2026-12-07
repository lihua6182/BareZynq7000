# BareZynq7000

Zynq-7000 裸机固件工程：Cortex-A9，QSPI XIP 启动，支持 DFU 升级。

## 构建

依赖：CMake ≥ 3.24、Ninja、`arm-none-eabi-gcc`（在 PATH 中，或通过 `SDK_TOOLCHAIN_PATH` 指定其 bin 目录）。

```bat
cmake --preset BareZynq7000-Release
cmake --build --preset BareZynq7000-Release
```

Debug 构建把 `Release` 换成 `Debug` 即可。请使用预设构建，直接 `cmake -B build` 会在配置阶段报错（交叉工具链必须由预设提供）。

## 目录结构

```
cmake/
  modules/            构建辅助模块（platform 选项、固件产物生成）
  toolchains/         交叉工具链文件
  linker/             链接脚本（boot 镜像 / DFU 应用布局）
source/
  soc/                芯片层：启动、时钟、中断、时基、MMU
    regs/             按外设拆分的寄存器定义
  driver/             外设驱动：只做寄存器原语，不含策略
  middleware/         第三方中间件（CherryUSB、LZMA）
  board/              板级支持：RTT 控制台、LED/MIO、USB PHY、PL 加载
  runtime/            newlib 系统调用桩与堆实现
  app/                应用层：共享代码 + 镜像目标，每个目标一个独立目录：
    common/           应用层共享模块：
      dfu/            固件升级策略与镜像布局（ZDFU 头、触发、校验、跳转）
    hello/            默认应用（target hello）
    hello_dfu/        由 DFU bootloader 引导的升级应用（target hello_dfu）
    ocm_bench_dfu/    OCM 带宽基准，DFU 应用（target ocm_bench_dfu）
    usb_cdc_speed_test/ USB CDC 测速（target usb_cdc_speed_test）
    dfu_bootloader/   DFU bootloader（target dfu_bootloader）
tools/                位流转换、烧写、校验等主机脚本
```

## 依赖方向

```
soc ← driver ← board ← app 镜像
middleware 独立（不依赖项目头文件）
runtime 只依赖工具链
dfu（app/common/dfu）位于 board 之上，供 dfu_bootloader、hello_dfu、ocm_bench_dfu 共用
```

镜像命名约定：由 DFU bootloader 引导启动的应用镜像统一加 `_dfu` 后缀（如 `hello_dfu`、`ocm_bench_dfu`）。

- 驱动层不调用板级代码，不打印、不做业务决策；
- 应用镜像可以使用 `board`、`soc`、`driver` 的公开头文件；`middleware` 仅通过其对外 API 使用（USB 类驱动暴露 `usbd_*` 头属正常用法）；
- 新增外设寄存器定义放 `source/soc/regs/`，驱动头文件按需包含，不再直接包含 `zynq_soc.h`（聚合头保留给需要多个外设的实现文件）。

## 产物与烧写

构建产物位于 `build/<Debug|Release>/`，例如：

- `source/app/hello/hello.elf|bin|hex`
- `source/app/hello_dfu/hello_dfu.elf|bin|hex`
- `source/app/ocm_bench_dfu/ocm_bench_dfu.elf|bin|hex`
- `source/app/dfu_bootloader/dfu_bootloader.elf|bin|hex`

VS Code 的 `Bitstream` / `Flash` / `Reset` / `RTT` / `DFU` 任务已按上述路径配置。`DFU` 任务通过 USB DFU 升级应用分区，需要板子先运行 `dfu_bootloader`（可通过 `RTT` 任务向 `hello_dfu` 发送 `dfu` 进入 DFU 模式）。

## 前置生成物

DFU 应用的 32 字节镜像头包含有效载荷长度和 CRC-32。构建会在导出 BIN 和 HEX 前填充 ELF 镜像头。新版 bootloader 会拒绝旧格式应用并进入 DFU，需要用新版构建产物更新应用。

启用 PL 的固件会自动从 `source/board/bitstream.bin` 生成位流源文件和头文件，输出位于对应构建目录。可在配置时通过 `-DBAREZYNQ_BITSTREAM:FILEPATH=<路径>` 或 VS Code 的 **Bitstream** 任务选择其他位流。单独构建 `dfu_bootloader` 无需位流。

