# 更新日志 (CHANGELOG)

本文件记录本仓库的所有重大变更。

---

## 2026-12-25

### 同步 Gitee 更新（指令手册&SDK）

- f2f432c 精简了main.cpp文件

## 2026-11-30

### 同步 Gitee 更新（指令手册&SDK）

- c35c208 删除旧topic文件夹common/topic

## 2026-11-25

### 同步 Gitee 更新（指令手册&SDK）

- cd3b091 完善电流环拖动指令
- 6b698b2 统一指令手册.md格式

## 2026-11-25

### Base_function_SDK_c++ 增加 PDO 读取、独立线程 Stop/Start 并对齐电流环拖动

- 新增 `robot_state/include/ethercat_read_pdo.hpp`，内置已验证的 EthercatReadPDO 线协议结构、报文校验和 `tryGetEthercatPDOData` / `getEthercatPDOData` 读取函数，支持通过 NRT Protobuf 子系统 `data` 字段获取 PDO 值；`API.md` 补充对应用法
- `Command` 新增 `StopInThread` / `StartInThread` 独立线程发送接口，复用 `send_rpc_thread`，不阻塞调用线程；`Stop` / `Start` 增加可选 `last_count` 参数，并新增 `Sleep` 指令
- 电流环拖动相关指令与 `DragInCST_SDK/DragInCST_c++` 示例 main 对齐：`SwitchToCST` / `SwitchToCSP` 默认发送 `--all --max_torque=1000`；`DragInCST` 改用 `DragInCSTParams`（`cbfSwitch`、`cutoff_freq`、`gravity_cof`、`ping_pong`、`ping_pong_amp`、`vel_limit`、`zero_check`）并同步发送一次；退出序列调整为 `Stop(10) → Sleep(20) → SwitchToCSP → Recover → Start(50)`
- 注意：`DragInCST` / `SetDragInCSTOn` 的旧 `cf_coef` / `vf_coef` 参数接口已替换为 `DragInCSTParams`
- Windows x64 Release 默认 `protoc` 与关闭 `protoc` 两种构建均通过；未连接实机运行

## 2026-11-24

### 同步高层指令封装 SDK 的公共依赖

- 根据 `Base_SDK_c++` 更新 `Base_function_SDK_c++` 的 `robot_command` RPC 客户端、`robot_state` Topic/Protobuf 头文件、协议、预生成 pb 文件及 Linux/Windows 平台库，保留单臂、双臂和多臂指令封装
- Linux 平台库目录统一为 `lib/linux/{arm,x86}/`，移除旧的 `20.04`、`22.04`、`Release` 层级；CMake 增加预生成 Protobuf 兜底、随附动态库复制和相对 RPATH，并改用相对路径调用 `protoc`，避免中文项目路径导致的生成失败
- 高层封装适配 `message/resp_dto.h` 新位置及 `send_rpcsy(interval_ms, debug, timeout_ms)` 参数顺序，并补齐异步消息 ID/序列号、发送结果检查和新版断连码处理
- 根目录 `README.md` 将 `Base_function_SDK_c++.zip` 修正为实际的 `Base_function_SDK_c++/` 文件夹

## 2026-11-16

### 同步 Gitee 更新（指令手册&SDK）

- 6715535 Merge branch 'master' of https://gitee.com/zhenshi-controller-api-data/hello_-demo_-example
- 3cfeb44 删除旧文件
- 2900e9e  SDK中添加了JogAnyJFast进入快速运动模式的使用示例（C++/Python）
- 140c3f7 add new 指令手册.md
- 17fc3d4 Merge branch 'master' of https://gitee.com/zhenshi-controller-api-data/hello_-demo_-example
- 742a505 更新文档指令手册
- 3b3ed44 更新 C++ 和 Python RPC 文件

## 2026-10-31

### 同步 Gitee 更新（指令手册&SDK）

- c24c61b update README.md
- b8043ee SDK中添加了JogAnyJFast进入快速运动模式的使用示例（C++/Python）
- 72a0a12 更新 C++ 和 Python RPC 文件
- 791ac17 更新 C++ 和 Python RPC 文件
- e86e719 [CI] 同步 get_status_C 和 get_status_py 到 Topic_SDK
- 9aa468c [CI] 同步 get_status_C 到 Topic_SDK/topic_c++
- d10fd7c 删除 Jenkinsfile
- bae373e 彻底修复 SIGPIPE: 移除 pipefail 和 find|head
- bdc70e0 添加 topic 流水线 Jenkinsfile
- f0f009e 添加 topic 流水线 Jenkinsfile

## 2026-10-17

### 同步 Gitee 更新（指令手册&SDK）

- fc4ce31 更新 C++ 和 Python RPC 文件
- 96ee249 新增发送接口参数说明示例 `main_send_params`，C++/Python 双版本
- 7b53276 新增发送接口参数说明示例 `MoveAbsJ_c++/src/main_send_params.cpp`
- 5c81f82 超时时间和debug互换位置
- 18c0304 更新 C++ 和 Python RPC 文件

## 2026-10-10

### 同步 Gitee 更新（指令手册&SDK）

- 5319e3f SDK中添加了JogAnyJFast进入快速运动模式的使用示例（C++/Python）
- 3f0dca2 Merge branch 'master' of https://gitee.com/zhenshi-controller-api-data/hello_demo_example
- e46334d SDK中添加了JogAnyJFast快速关节点动使用示例（C++/Python） - 新增 JogAnyJFast_SDK/JogAnyJFast_c++：5868 初始化并异步进入快速运动模式，   5900 实时通道以 1ms 周期持续下发关节目标帧，帧内 count 随发送递增；   CMakeLists 与现有示例保持一致 - 新增 JogAnyJFast_SDK/JogAnyJFast_py：同流程 Python 版，   经 RealtimeRpcClient 下发 5900 目标帧，目标以度数填写自动转弧度
- edd231a 异步同步发送隐藏了超时时间
- a4ad510 更新 C++ 和 Python RPC 文件

## 2026-09-29

### 同步 Gitee 更新（指令手册&SDK）

- 44b2764 Merge branch 'master' of https://gitee.com/zhenshi-controller-api-data/hello_-demo_-example
- 1ee5ed0 update 指令手册
- 4cd85ef 更新 C++ 和 Python RPC 文件

## 2026-09-24

### 同步 Gitee 更新（指令手册&SDK）

- 1b98353 Add sleep command to exit CST mode.
- b097169 SDK中添加了MoveAbsJ配合发送独立线程Start和Stop指令的使用示例（Python）
- e101de9 SDK中添加了MoveAbsJ配合发送独立线程Start和Stop指令的使用示例

## 2026-09-12

### 同步 Gitee 更新（指令手册&SDK）

- b327a4a 更新 C++ 和 Python RPC 文件
- bcbd003 更新 C++ 和 Python RPC 文件
- a1b768b 更新 C++ 和 Python RPC 文件

## 2026-09-03

### 同步 Gitee 更新（指令手册&SDK）

- 同步 擎枢控制系统指令手册&SDK 目录至 Gitee 最新（变更文件 38 个）

## 2026-08-28

### 同步 Gitee 更新（指令手册&SDK）

- 同步 擎枢控制系统指令手册&SDK 目录至 Gitee 最新（变更文件 5 个）

## 2026-08-28

### 更新擎枢控制系统最小上位机例程（基础 SDK 改为文件夹形式并更新）

- **删除** `Base_SDK_c++.zip`、`Base_SDK_py.zip`，改以 `Base_SDK_c++/`、`Base_SDK_py/` 文件夹形式直接提供基础 SDK 源码
- **更新** 基础 SDK 至 Gitee 最新版（更新随附 RPC 与 Topic SDK 依赖）：
  - `robot_state` Topic 依赖库按架构/CPython ABI 重新分类（`linux/{arm,x86}/`、Python 扩展归入 `cp310/`），移除 `20.04/22.04` 版本化目录，`libprotobuf.so.32`/`libzmq.so.5` 等同步更新，新增平台说明 `README.md`
  - `overall_system_nrtstate.proto` 新增 `matrix_variables`、`drag_in_cst_coef`、`inf_rngs` 字段并重新生成 pb 文件；C++ 新增 `proto_generated/` 预生成兜底文件，`main.cpp` 小幅适配（`76763b3`）
  - Python：`platform_loader.py` 更新平台检测与动态库加载，`system_state_reader.py` 增强系统状态读取，`main.py`、`readme.txt` 更新（`4f18a3c`）
- **更新** 根目录 `README.md`，同步资源形式（压缩包 → 文件夹），并在开头补充 Gitee SDK 源码组织地址及说明

---

## 2026-08-26

### 同步 Gitee 更新（指令手册&SDK）

- 同步 擎枢控制系统指令手册&SDK 目录至 Gitee 最新（变更文件 1 个）

## 2026-08-21

### 同步 Gitee 更新（指令手册&SDK）

- **新增** `RealSenseCamera_SDK`（SD-18 两路 RealSense HTTP MJPEG 图像获取，Python），SDK 示例模块由 17 个增至 **18 个**；Topic 编号相应调整为 SD-17
- **新增** 仓库根目录 `.gitignore`（忽略 `__pycache__`、`build/`、`*.obj` 等缓存与编译产物）
- **同步** `擎枢控制系统指令手册&SDK` 目录及模块 `README.md` 至 Gitee 最新版；根目录 `README.md` 同步模块数量与分类

## 2026-08-20

### 更新擎枢控制系统指令手册&SDK（新增 ReadPdo / ReadSdo EtherCAT 数据读取）

- **新增** `ReadPdo_SDK`（SD-15）与 `ReadSdo_SDK`（SD-16）EtherCAT 数据读取示例（C++ / Python 双语言），SDK 示例模块由 15 个增至 **17 个**
- **更新** `common/rpc/c++/include/message/resp_dto.h`：恢复/新增 `RespPdo` / `RespSdo` 响应类型
- **修复** `MoveSeriesToppJ_SDK` C2280 编译错误
- **新增** Topic 套接字状态订阅示例（`topic_sub_socket_state.cpp` / `topic_sub_socket_state.py`）
- **更新** `擎枢控制系统指令手册&SDK/README.md`（模块列表更新至 17 个）与根目录 `README.md`

---

## 2026-08-14

### 更新擎枢控制系统指令手册&SDK（Topic 库结构精简 + 状态读取层）

- **更新** `common/topic/` 公共库结构：
  - Linux 库按架构平铺：`c++/lib/linux/{arm,x86}/` 与 `python/lib/linux/{arm,x86}/`，移除 `20.04/22.04` 版本化目录及 `common/topic/shared/`
  - Python 扩展按 CPython ABI 分目录：`lib/linux/{arm,x86}/cp310/topic.so`、`lib/win/cp310/topic.pyd`
  - Windows 补充 `libzmq-v142-mt-4_3_6.dll`
- **新增** 系统状态只读访问层：C++ `system_state_reader.hpp` 与 Python `system_state_reader.py`（Direct / Snapshot 双模式）
- **新增** `Topic_SDK/topic_py/platform_loader.py` 平台检测与动态库自动加载
- **更新** protobuf 消息：`overall_system_nrtstate.proto` 增加 `matrix_variables`、`drag_in_cst_coef`、`inf_rngs` 字段，并同步重新生成 pb 文件；新增 `proto_generated/` 预生成兜底与 `message_struct/` 解析结构体示例
- **更新** `Topic_SDK/README.md`、`topic_c++/API.md`、`topic_py/API.md` 及根目录 `README.md`
- **删除** `common/rpc/python/__init__.py` 与仓库中的 `__pycache__` 缓存文件

---

## 2026-08-11

### 更新擎枢控制系统指令手册&SDK（新增 JogAnyC，RPC 库结构精简）

- **新增** `JogAnyC_SDK`（SD-09 笛卡尔空间任意位姿控制，C++ / Python 双语言），SDK 示例模块由 14 个增至 **15 个**
- **更新** `common/rpc/` 公共库结构：
  - `resp_dto.h` 移至 `c++/include/message/`（与 `rpc_client.h` 同层）
  - Linux 平台库精简：移除 `2004/2204` 版本化目录，C++ 库直挂 `lib/linux/{arm,x86}/libcpp_rpc.so`，Python 库为 `linux/{arm,x86}/cp310/rpc.so`
  - `rpc_client.py` 更新
- **新增** `JogAnyJ_SDK` 正弦点动示例（`main-sine.cpp` / `main-sine.py`）
- **更新** `擎枢控制系统指令手册&SDK/README.md`、`Topic_SDK/README.md` 与 `指令手册-合-v1.7.5.pdf`
- **更新** 根目录 `README.md`，同步模块数量（15 个）与分类

---

## 2026-07-22

### 更新擎枢控制系统最小上位机例程（基础 SDK 拆分与更新）

- **更新** 资源包为 Gitee 最新版本（`sdk_send_recevice_demo_c`、`sdk_send_recevice_demo_py`、`ros1_sdk`）：
  - **新增** `Base_SDK_c++.zip` — 基础 SDK（C++）：底层 RPC 客户端（`robot_command`）+ 状态订阅（`robot_state`，ZMQ + Protobuf）
  - **新增** `Base_SDK_py.zip` — 基础 SDK（Python）：RPC 客户端（`robot_command`）+ 状态订阅（`robot_state`）+ 运行时封装（`robot_runtime.py`）及示例 `main.py`
  - **更新** `Ros.zip` — ROS1 集成包更新至最新（示例统一置于 `ros/` 目录下）
- **删除** `Base_SDk.zip`（原 C++ & Python 合并基础 SDK，已由 `Base_SDK_c++.zip` 与 `Base_SDK_py.zip` 拆分替代）
- **更新** 根目录 `README.md`，同步最小上位机例程资源包列表

---

## 2026-07-21

### 更新擎枢控制系统指令手册&SDK（RPC 公共库重构）

- **RPC 库重构**：`common/rpc/` 全面重构，影响全部 14 个 SDK 示例
  - **C++ API 入口变更**：由 `#include "robot.hpp"` 改为 `#include "rpc_client.h"`
  - **C++ include**：移除内置 `google/protobuf/` 头文件树、`zmq.h/hpp`、`tdsocket_global.h`、`robot.hpp`；新增 `task_pool.hpp`、`message/rpc_client.h`；JSON 工具（`easy_json.h`、`json.hpp`）移至 `util/reflection/`
  - **C++ lib**：移除 `robot_sdk`（dll/lib/so），仅保留 `cpp_rpc`；平台目录命名调整（`20.04→2004`、`22.04→2204`）
  - **Python lib**：移除 `robot_ext`（so/pyd），仅保留 `rpc`；平台目录命名同步调整
- **全部 14 个 SDK 示例更新**：各模块 `main.cpp`、`main.py`、`CMakeLists.txt` 均改用新版 RPC 客户端 API 与库引用路径
- **文档修正**：SDK README 模块计数由 15 个更正为 14 个（Topic 为独立通信库，不与 13 个标准 RPC SDK 重复计入）；同步更新根目录 `README.md`

---

## 2026-06-29

### SDK 使用手册格式更换

- **替换** `SDK使用手册.docx` 为 `SDK使用手册.pdf`（PDF 格式更便于分发和查看）

### 更新擎枢控制系统最小上位机例程

- **删除** `topic+rpc_c++` 目录（原 Topic + RPC 通信示例）
- **新增** 以下资源压缩包：
  - `Base_function_SDK_c++.zip` — 高层指令封装 SDK（C++），在 Base_SDK 基础上将函数封装为指令接口，支持单臂/双臂/多臂指令发送，同时含 `robot_state` 状态订阅模块
  - `Base_SDk.zip` — 基础 SDK（C++ & Python 双语言），包含底层 RPC 客户端（`robot_command`）和状态订阅（`robot_state`，基于 ZMQ + Protobuf），提供基础通信能力
  - `Ros.zip` — ROS1 集成包，含 `robot_demo_system`、`user_receiver` 示例及 MuJoCo 仿真工作空间（`mujoco_ros1`、`topic_to_mujoco`）
  - `SDK使用手册.pdf` — SDK 使用手册（PDF 文档）
- **更新** 根目录 `README.md`，补充各压缩包详细说明

---

## 2026-06-18

### 更新 SDK 至最新版本

- **更新** `擎枢控制系统指令手册&SDK` 文件夹为最新 SDK 文件
- **新增** `common/topic/` 目录（Topic 通信相关 C++ / Python 库及 ARM、x86 平台动态库）
- **更新** 指令手册 PDF 至 `v1.7.5` 版本

---

## 2026-06-15 ~ 2026-06-16

### 仓库重构（重大变更）

**将原有 4 个分支合并为 main 分支下的 3 个子目录：**

- **新增** `工智AI工艺包使用文档/` 目录 — 工智 AI 工艺包使用说明文档
- **新增** `擎枢控制系统指令手册&SDK/` 目录 — 包含 15 个 SDK 示例模块（C++ / Python）及指令手册
  - 涵盖：关节运动、笛卡尔运动、轨迹运动、点动控制、力控、IO 控制、通信模式、数据订阅
- **新增** `擎枢控制系统最小上位机例程/` 目录 — 最小化上位机通信示例
- **删除** 原有 3 个分支：`工智AI工艺包使用文档`、`擎枢控制系统指令手册&SDK`、`擎枢控制系统最小上位机例程`
- **新增** 根目录 `README.md` — 项目总体介绍、仓库结构、三大模块简介、参考文档索引
- **新增** 备份分支 `backup-before-reorg-20260615`（重构前完整备份）

---

## 2026-05-20

### SDK 整理与清理

- **删除** 旧版 `指令手册-合-v1.7.4.pdf` 和 `Web使用手册v1.7.2.pdf`
- **删除** 多余的 `MoveBlend_SDK.zip`、`MoveAbsJ_SDK.zip`
- **更新** `Web使用手册` 至 `v1.7.3` 版本

---

## 2026-03-18 ~ 2026-04-16

### 仓库初始建立

- **初始化** 仓库，上传各 SDK 模块（DragInCST、ForcePositionHybridControl、IOModule、JogAnyJ、JogC、MoveAbsJ、MoveBlend、MoveS、MoveSeriesToppJ、SubLoop、SyncAsync、Topic 等）
- **上传** `指令手册-合-v1.7.4.pdf`、`Web使用手册v1.7.2.pdf`
- **创建** 3 个独立分支分别存放文档、SDK 和上位机例程













