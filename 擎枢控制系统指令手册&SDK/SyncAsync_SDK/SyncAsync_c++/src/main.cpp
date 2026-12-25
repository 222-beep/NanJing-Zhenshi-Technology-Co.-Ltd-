#include "rpc_client.h"
#include "robot_init.h"
#include <cstdio>
#include <iostream>
#include <vector>
#include <string>
#include <future>

// ==================================================================
//  main  ——  使用示例
// ==================================================================

int main() {
    const std::string robot_ip = "192.168.11.11";

    // ---- 用户指令定义 -----------------------------------------------

    // 同步示例指令：MoveAbsJ 依次到 3 个关节目标点
    std::vector<std::string> sync_cmd = {
    //    "{MoveAbsJ --jointtarget_value={ 关节目标，共 10 位，不足补 0，单位：弧度 }}"
        "{MoveAbsJ --jointtarget_value={0,0,0,0,0,0,0,0,0,0}}",
        "{MoveAbsJ --jointtarget_value={0.1,-1.5,0,0,0,0,0,0,0,0}}",
        "{MoveAbsJ --jointtarget_value={0.2,0,0,0,0,0,0,0,0,0}}"
    };

    // 异步示例指令：SpeedL 在线规划往返
    std::vector<std::string> async_cmd = {
    //    "{SpeedL --vel={ 笛卡尔速度 vx,vy,vz,wx,wy,wz }
    //              --last_count=（末尾保持周期数）}"
        "{SpeedL --vel={0.01,0,0,0,0,0} --last_count=100}",
        "{SpeedL --vel={-0.01,0,0,0,0,0} --last_count=100}",
        "{SpeedL --vel={0.01,0,0,0,0,0} --last_count=100}",
        "{SpeedL --vel={-0.01,0,0,0,0,0} --last_count=100}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------
    // SyncAsync 同时演示 SpeedL，初始化自动追加 {SetUsingSP --state=on}

    auto client_ptr = init_robot(robot_ip, true);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  示例 1：通用同步 RPC（最常见用法）
    //  返回值只有 return_code / subcmd_index / return_message
    //  MoveAbsJ 同步运动序列
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, cmds, 间隔ms)

    send_rpcsy<RespDemo>(client, sync_cmd, 100);

    // ==================================================================
    //  示例 2：通用异步 RPC（不等返回，通过回调处理结果）
    //  SpeedL 在线规划往返
    // ==================================================================
    //  send_rpcAsy(client, cmds, 间隔ms)

    send_rpcAsy(client, async_cmd, 0);

    return 0;
}
