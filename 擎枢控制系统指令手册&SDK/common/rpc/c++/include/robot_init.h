// robot_init.h -- 例程公共“连接 + 初始化”封装（C++）
//
// 标准 RPC 例程统一由本文件完成控制器连接与初始化指令下发：
//   1. make_init_cmds() 生成标准初始化指令序列；
//   2. connect_robot()  连接机器人控制器（5868 端口）；
//   3. init_robot()     连接控制器并同步执行标准初始化指令。
//
// 客户使用时只需修改 main.cpp 中的 robot_ip 和业务指令。
#pragma once

#include "message/rpc_client.h"
#include <iostream>
#include <memory>
#include <string>
#include <vector>

// 普通 RPC 字符串指令通道端口
inline constexpr int ROBOT_RPC_PORT = 5868;

// ======================================================================
//  生成标准初始化指令序列
//
//  {Clear} → {Disable} → {Recover} → {Mode} → {Enable}
//      → [笛卡尔运动：{SetUsingSP --state=on}]
//      → [{Var --clear}]
//      → [extra_cmds：例程自定义初始化指令，如 {Var --type=...} 变量定义]
//      → [{Start}]
//
//  use_sp     : 笛卡尔空间运动例程传 true，开启最优求解器
//  clear_var  : 需要清空变量时传 true，追加 {Var --clear}
//  with_start : 是否在末尾追加 {Start}（Start 由独立线程发送时传 false）
//  extra_cmds : 插在 {Start} 之前的自定义初始化指令
// ======================================================================
inline std::vector<std::string> make_init_cmds(
        bool use_sp = false,
        bool clear_var = false,
        bool with_start = true,
        const std::vector<std::string>& extra_cmds = {}) {
    std::vector<std::string> cmds = {
        "{Clear}",
        "{Disable}",
        "{Recover}",
        "{Mode}",
        "{Enable}"
    };
    if (use_sp) {
        cmds.push_back("{SetUsingSP --state=on}");
    }
    if (clear_var) {
        cmds.push_back("{Var --clear}");
    }
    cmds.insert(cmds.end(), extra_cmds.begin(), extra_cmds.end());
    if (with_start) {
        cmds.push_back("{Start}");
    }
    return cmds;
}

// ======================================================================
//  连接机器人控制器（普通 RPC 通道 5868）
//  连接失败返回 nullptr
// ======================================================================
inline std::unique_ptr<cpp_rpc::CPPClient> connect_robot(const std::string& robot_ip) {
    std::cout << "Connecting: " << std::endl;
    auto client = std::make_unique<cpp_rpc::CPPClient>(robot_ip, ROBOT_RPC_PORT);
    if (!client->IsConnected()) {
        std::cerr << "Connection failed! Aborting all commands." << std::endl;
        return nullptr;
    }
    std::cout << "Connected: " << std::endl;
    return client;
}

// ======================================================================
//  连接机器人控制器并同步执行标准初始化指令（指令间隔 100ms）
//  连接失败返回 nullptr
// ======================================================================
inline std::unique_ptr<cpp_rpc::CPPClient> init_robot(
        const std::string& robot_ip,
        bool use_sp = false,
        bool clear_var = false,
        bool with_start = true,
        const std::vector<std::string>& extra_cmds = {}) {
    auto client = connect_robot(robot_ip);
    if (!client) {
        return nullptr;
    }
    send_rpcsy<RespDemo>(*client, make_init_cmds(use_sp, clear_var, with_start, extra_cmds), 100);
    return client;
}
