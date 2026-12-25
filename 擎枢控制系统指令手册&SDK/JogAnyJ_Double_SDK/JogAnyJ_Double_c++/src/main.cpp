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

    // 双臂 JogAnyJ 指令使用 || 分隔左右臂
    std::vector<std::string> joganyj_cmd = {
    //    "{JogAnyJ --jointtarget_value={ 关节目标，共 10 位，不足补 0，单位：弧度 }
    //               --joint_vel=（关节速度） --joint_acc=（关节加速度） --joint_dec=（关节减速度）
    //               --last_count=（末尾保持周期数）
    //     ||JogAnyJ --...  （右臂指令，参数格式与左臂一致）}"
        "{JogAnyJ --jointtarget_value={0.1,-0.5,0.3,0,0,0,0,0,0,0} --joint_vel=0.1 --joint_acc=0.5 --joint_dec=0.5 --last_count=100"
        "||JogAnyJ --jointtarget_value={-0.1,0.5,-0.3,0,0,0,0,0,0,0} --joint_vel=0.1 --joint_acc=0.5 --joint_dec=0.5 --last_count=100}",
        "{JogAnyJ --jointtarget_value={0.2,-0.4,0.2,0,0,0,0,0,0,0} --joint_vel=0.1 --joint_acc=0.5 --joint_dec=0.5 --last_count=100"
        "||JogAnyJ --jointtarget_value={-0.2,0.4,-0.2,0,0,0,0,0,0,0} --joint_vel=0.1 --joint_acc=0.5 --joint_dec=0.5 --last_count=100}",
        "{JogAnyJ --jointtarget_value={0.3,-0.3,0.1,0,0,0,0,0,0,0} --joint_vel=0.1 --joint_acc=0.5 --joint_dec=0.5 --last_count=100"
        "||JogAnyJ --jointtarget_value={-0.3,0.3,-0.1,0,0,0,0,0,0,0} --joint_vel=0.1 --joint_acc=0.5 --joint_dec=0.5 --last_count=100}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------

    auto client_ptr = init_robot(robot_ip);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次发送双臂 JogAnyJ 关节目标指令
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, joganyj_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, joganyj_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, joganyj_cmd, 100);

    return 0;
}
