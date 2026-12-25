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

    std::vector<std::string> joganyc_cmd = {
    //    "{JogAnyC --robottarget_value={ 笛卡尔位姿 x,y,z,q1,q2,q3,q4，x/y/z 单位：米 }
    //               --cartesian_vel={ 笛卡尔速度 }
    //               --cartesian_acc={ 笛卡尔加速度 }
    //               --cartesian_dec={ 笛卡尔减速度 }}"
        "{JogAnyC --robottarget_value={0.6,0.1,0.64,-0.5,0.5,-0.5,0.5} --cartesian_vel={1.0} --cartesian_acc={1.0} --cartesian_dec={1.0}}",
        "{JogAnyC --robottarget_value={0.5,0.2,0.74,-0.5,0.5,-0.5,0.5} --cartesian_vel={1.0} --cartesian_acc={1.0} --cartesian_dec={1.0}}",
        "{JogAnyC --robottarget_value={0.4,0.3,0.64,-0.5,0.5,-0.5,0.5} --cartesian_vel={1.0} --cartesian_acc={1.0} --cartesian_dec={1.0}}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------
    // JogAnyC 属笛卡尔空间运动，初始化自动追加 {SetUsingSP --state=on}

    auto client_ptr = init_robot(robot_ip, true);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次发送 JogAnyC 笛卡尔位姿指令
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, joganyc_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, joganyc_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, joganyc_cmd, 100);

    return 0;
}
