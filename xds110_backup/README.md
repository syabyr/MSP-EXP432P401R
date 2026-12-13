# XDS110 备份与恢复说明

本目录保存本次 XDS110 调试器修复过程中产生的完整 Flash 镜像、固件和 bootloader。所有文件都对应 **MSP-EXP432P401R LaunchPad 上的 XDS110-ET 调试器 MCU（TM4C129ENCPDT）**，不是目标 MSP432 的固件。

最后更新：2026-12-13

---

## 1. 涉及设备

| 设备 | 说明 | XDS110 序列号 | 原固件 | 当前固件 |
|---|---|---|---|---|
| 恢复板（原坏板） | MSP-EXP432P401R，板载 XDS110-ET | `00001234`（从正常板克隆） | 2.2.4.0 | 2.3.0.17 |
| 正常板 | MSP-EXP432P401R，板载 XDS110-ET，golden image 来源 | `00001234` | 2.3.0.17 | 2.3.0.17 |
| 新调试器 | 本次插入的另一台 XDS110 | `00000000` | 2.2.4.0 | 2.3.0.17 |

注意：恢复板和正常板当前序列号都是 `00001234`。两块同时连接时，`xdsdfu` 可能无法区分，建议一次只接一块，或把其中一块改成唯一序列号。

调试器 MCU 为 **TM4C129ENCPDT**（128 引脚，1 MB Flash）。目标 MSP432P401R 是 pre-production silicon，OpenOCD 会提示 `MSP432P401x pre-production device`，但烧写和运行正常。

---

## 2. 文件清单

| 文件 | 大小 | SHA-256 | 用途 |
|---|---:|---|---|
| `good_board_XDS110_2.3.0.17_flash_1MB.bin` | 1,048,576 | `79c1aba6bbcff70566d21ad0989a1af45c75f879ccc56b58e212ee3ce8ea7c5f` | 正常板 XDS110 完整 1 MB 镜像，包含旧 bootloader、2.3.0.17 应用、配置扇区（序列号 `00001234`）。**恢复板的首选恢复镜像** |
| `new_debugger_2.2.4.0_flash_1MB.bin` | 1,048,576 | `223f205ae00cb7354f5d0d46065f0f81d47739b58cd72fe91b8f8e0a57bfc554` | 新调试器升级前的完整 1 MB 镜像，包含旧 bootloader 和 2.2.4.0 应用，配置扇区为空。**回退到 2.2.4.0 用这个** |
| `bad_board_3.0.0.43_state_flash_344KB.bin` | 344,064 | `21c3263c8a020d4e8eb8864f18bbcef54ca39923c68b7f9a84f9b8dc949e0c44` | 坏板在 3.0.0.43 失败状态下的 0x0-0x53FFF 转储：旧 bootloader + 3.0.0.43 应用，不含 0xFC000 配置扇区。**仅作诊断/历史记录，不是完整镜像** |
| `firmware_2.3.0.17.bin` | 141,668 | `1c0f6ba33637fedddb696eb19ba87a998421d1a75af80bd3cc6a8fd549323d74` | 2.3.0.17 应用镜像（来自 UniFlash 4.6.0）。可用 `xdsdfu -f` 单独刷写 |
| `firmware_3.0.0.13.bin` | 253,532 | `751dbb5d8cdbc3b06f885d58923a4f9ec460e5d22e8a8e413831d400188f2484` | 3.0.0.13 应用镜像 |
| `firmware_3.0.0.25.bin` | 315,357 | `d4ddd545681f18ca2564b698eb618c64064d48638bb126359e3b8da7c3233dda` | 3.0.0.25 应用镜像（从 CCS 12.3 的 emupack 9.x 中提取） |
| `firmware_3.0.0.43.bin` | 323,450 | `f00b865f0f179f5b0499e4a05894eca6c5dc71a0a8c4d741b9f731df47a65658` | 3.0.0.43 应用镜像（TI 云端 2026-11 版本） |
| `boot_loader.bin` | 6,202 | `857b82c33b43eef94cfea9e3531915c133bb8d5e0117752c74aa1fe455bf5baa` | 2026 版 bootloader（与 `boot_loader_ccs123.bin` 相同） |
| `boot_loader_ccs123.bin` | 6,202 | `857b82c33b43eef94cfea9e3531915c133bb8d5e0117752c74aa1fe455bf5baa` | CCS 12.3 / 2026 版 bootloader，与上一个文件完全相同 |
| `boot_loader_3.0.0.13_2020.bin` | 6,182 | `fc8b2c30209b4ff15ebb1f910c14e9e23d40f38c4dbb5afe966ee242fd5079fd` | 与 3.0.0.13 同期的 2020 版 bootloader |

> 完整镜像（1 MB）是恢复的首选；单独的应用镜像只能用于 `xdsdfu -f` 的 app-only 更新，不会恢复 bootloader 或配置扇区。

---

## 3. 镜像内部布局

### 3.1 正常板 2.3.0.17（golden image）

| 地址 | 内容 | 向量 |
|---|---|---|
| `0x00000000` | 旧 bootloader | `SP=0x20001760`，`reset=0x000005DD` |
| `0x00004000` | 2.3.0.17 应用 | `SP=0x2000F0C8`，`reset=0x00005801` |
| `0x000FC000` | 配置扇区（4 KB） | 含序列号 `00001234`；Standard 配置 |
| 其余 | `0xFF` | |

### 3.2 新调试器原始 2.2.4.0

| 地址 | 内容 | 向量 |
|---|---|---|
| `0x00000000` | 旧 bootloader | `SP=0x20001760`，`reset=0x000005DD` |
| `0x00004000` | 2.2.4.0 应用，结束于 `0x00012A1F` | `SP=0x2000FE80`，`reset=0x00005109` |
| `0x000FC000` | 空（`0xFF`） | 2.2.4.0 还没有配置机制 |
| 其余 | `0xFF` | |

该镜像与 `~/Downloads/develop/xds110/dump/msp432-old-dfu-old-firmware.bin` 的 SHA-256 完全一致。

### 3.3 坏板 3.0.0.43 失败状态（344 KB 诊断转储）

| 地址 | 内容 | 向量 |
|---|---|---|
| `0x00000000` | 旧 bootloader | `SP=0x20001760`，`reset=0x000005DD` |
| `0x00004000` | 3.0.0.43 应用，结束于 `0x00052F7B` | `SP=0x20040000`，`reset=0x00006561` |
| `0x000FC000` | 不在转储范围内 | — |

注意：这个镜像只覆盖 0x0-0x53FFF，**不能**用于完整恢复；恢复坏板请使用 `good_board_XDS110_2.3.0.17_flash_1MB.bin`。

---

## 4. 恢复方法

### 4.1 完整恢复（推荐，使用 J-Link）

适用：恢复板、新调试器、任何需要完整恢复 bootloader/app/config 的情况。

接线（J-Link → 板上 TP101-TP106/TP107）：

| J-Link | 板载测试点 | 信号 |
|---|---|---|
| GND | TP101 | GND |
| TMS | TP102 | ITMS |
| TCK | TP103 | ITCK |
| TDO | TP104 | ITDO |
| TDI | TP105 | ITDI |
| nRST | TP106 | IRSTN |
| VTref | TP107 | 3.3V（仅电压参考） |

J-Link 命令（以新调试器恢复 2.2.4.0 为例）：

```text
JLinkExe -device TM4C129ENCPDT -if SWD -speed 4000 -autoconnect 1
```

然后在 J-Link Commander 中：

```text
erase
loadbin /Users/mybays/develop/ti/msp432/xds110_backup/new_debugger_2.2.4.0_flash_1MB.bin, 0x0
verifybin /Users/mybays/develop/ti/msp432/xds110_backup/new_debugger_2.2.4.0_flash_1MB.bin, 0x0
r
g
q
```

恢复坏板到 2.3.0.17：

```text
erase
loadbin /Users/mybays/develop/ti/msp432/xds110_backup/good_board_XDS110_2.3.0.17_flash_1MB.bin, 0x0
verifybin /Users/mybays/develop/ti/msp432/xds110_backup/good_board_XDS110_2.3.0.17_flash_1MB.bin, 0x0
r
g
q
```

说明：

- `erase` 会全片擦除 TM4C129 的 1 MB Flash；`loadbin` 会自动按需编程/校验。
- 如果普通 SWD 连接失败，先断电重上电并重新插紧 6 根线；仍有问题可用 connect-under-reset：
  ```text
  RSetType 2
  connect
  halt
  ...
  ```
  并使用 `-if SWD -speed 100 -autoconnect 0`。
- 写入完整镜像会恢复 bootloader、应用、配置扇区和序列号；如果不想改变序列号，请在写入后单独用 `xdsdfu -s` 设置。

### 4.2 仅更新应用（xdsdfu）

适用：只需要把 app 从 2.2.4.0/2.3.0.17 更新到 2.3.0.17，且设备能正常枚举。

```sh
X=/Applications/ti/ccs1280/ccs/ccs_base/common/uscif/xds110/xdsdfu
$X -e
$X -m
$X -f /Users/mybays/develop/ti/msp432/xds110_backup/firmware_2.3.0.17.bin -r
$X -e
```

预期结果：

```text
Version:       2.3.0.17
Mode:          Runtime
Configuration: Standard
```

**重要限制**：这块早期 XDS110-ET **只能稳定运行 2.x 固件**。3.0.0.13、3.0.0.25、3.0.0.43 均实测无法枚举 USB（旧/新/配套 bootloader、config 1/2/4 都试过）。不要在这块板上尝试 3.0.0.x，除非你已准备好用 J-Link 完整恢复。

### 4.3 改变序列号

一次只连接一块 XDS110：

```sh
$X -m
$X -s 00000000 -r
$X -e
```

`-s` 参数是 8 个字符。恢复板/正常板当前都是 `00001234`，如果同时使用，请把其中一块改成唯一值。

### 4.4 改变配置

```sh
$X -m
$X -c 01 -r     # 1 = Standard（含 EnergyTrace）
$X -e
```

配置含义：

| 配置号 | 名称 | 说明 |
|---|---|---|
| 1 | Standard | XDS Debug + App/Aux COM + CMSIS-DAP 1.0 + EnergyTrace |
| 2 | Drag-n-Drop Flash | 用 Drag-n-Drop 替换 EnergyTrace；MSP432 的 Drag-n-Drop 需要 3.0.0.5+，这块板不可用 |
| 4 | CMSIS-DAP 2.0 | 需要固件 3.0.0.8+，这块板不可用 |
| 5 | EVM Test Automation | EVM 专用 |

---

## 5. 校验与验证

查看探针信息：

```sh
/Applications/ti/ccs1280/ccs/ccs_base/common/uscif/xds110/xdsdfu -e
```

用 OpenOCD 验证探针和目标：

```sh
openocd -f board/ti/msp432-launchpad.cfg -c "init; targets; shutdown"
```

预期：

```text
XDS110: firmware version = 2.3.0.17
[msp432.cpu] Cortex-M4 r0p1 processor detected
Examination succeed
```

用 J-Link 读取向量（只读）：

```text
connect
halt
mem 0x0, 8
mem 0x4000, 8
g
q
```

正常值：

- `0x0`：`SP=0x20001760`，`reset=0x000005DD`
- `0x4000`：2.3.0.17 为 `SP=0x2000F0C8 / reset=0x00005801`；2.2.4.0 为 `SP=0x2000FE80 / reset=0x00005109`

校验文件哈希：

```sh
cd /Users/mybays/develop/ti/msp432/xds110_backup
shasum -a 256 *
```

---

## 6. 注意事项

1. 这些镜像只针对 **XDS110 调试器 MCU**，不要刷到目标 MSP432 上。
2. 3.0.0.x 在这块早期 XDS110-ET 上不适配；最高稳定版本是 **2.3.0.17**，OpenOCD 下 SWCLK 上限 **2500 kHz**。
3. 需要 14 MHz 高频时，使用 J-Link 调试 MSP432，或换较新的 XDS110；不要继续在这块板上刷 3.0.0.x。
4. OpenOCD 对目标会提示 `MSP432P401x pre-production device`，这是芯片本身的情况，不影响本次修复。
5. 多块 XDS110 同时连接时，`xdsdfu` 可能选错设备；务必一次只接一块，或使用 `-I <serial>`。
6. 建议把本目录整体复制到另一台机器/外部存储，避免单点丢失。
