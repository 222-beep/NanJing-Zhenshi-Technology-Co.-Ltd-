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

    // MoveSeriesToppJ 关节轨迹命令：first_insert 设置起点 -> insert 添加轨迹点 -> start 执行
    std::vector<std::string> trajectory_cmd = {
    //    "{MoveSeriesToppJ --type=first_insert}  设置轨迹起点
    //     {MoveSeriesToppJ --type=insert --jointtarget_value={ 关节目标，共 10 位，不足补 0，单位：弧度 }}
    //     {MoveSeriesToppJ --type=start --vel_coef=（速度系数 0~1） --acc_coef=（加速度系数 0~1）}"
        "{MoveSeriesToppJ --type=first_insert}",
        "{MoveSeriesToppJ --type=insert --jointtarget_value={0.1,-0.5,0.3,0,0,0,0,0,0,0}}",
        "{MoveSeriesToppJ --type=insert --jointtarget_value={0.2,0,0.5,-0.2,0,0,0,0,0,0}}",
        "{MoveSeriesToppJ --type=insert --jointtarget_value={0,0,0,0,0,0,0,0,0,0}}",
        "{MoveSeriesToppJ --type=start --vel_coef=0.95 --acc_coef=0.95}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------

    auto client_ptr = init_robot(robot_ip);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次下发 MoveSeriesToppJ 轨迹序列
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, trajectory_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, trajectory_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, trajectory_cmd, 100);

    return 0;
}
