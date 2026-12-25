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

    // 关节目标变量定义（MoveAbsJ 通过 --jointtarget_var 引用）
    std::vector<std::string> var_cmds = {
    //    "{Var --type=jointtarget --name=（变量名）
    //                  --value={ jointtarget 共 10 位，不足补 0，单位：弧度 }}"
        // 机械臂 1 关节目标变量
        "{Var --type=jointtarget --name=j0 --value={0,0,0,0,0,0,0,0,0,0}}",
        "{Var --type=jointtarget --name=j1 --value={0.1,-1.5,0,0,0,0,0,0,0,0}}",
        "{Var --type=jointtarget --name=j2 --value={0.2,0,0,0,0,0,0,0,0,0}}",
        // 机械臂 2 关节目标变量
        "{Var --type=jointtarget --name=j11 --value={0,0,0,0,0,0,0,0,0,0}}",
        "{Var --type=jointtarget --name=j21 --value={0.1,-1.5,0,0,0,0,0,0,0,0}}",
        "{Var --type=jointtarget --name=j22 --value={0.2,0,0,0,0,0,0,0,0,0}}"
    };

    // 双臂 MoveAbsJ 指令使用 || 分隔机器人1和机器人2
    std::vector<std::string> moveabsj_cmd = {
    //    "{MoveAbsJ --jointtarget_var=（机器人1关节目标变量名）
    //     ||MoveAbsJ --jointtarget_var=（机器人2关节目标变量名）}"
        "{MoveAbsJ --jointtarget_var=j1||MoveAbsJ --jointtarget_var=j21}",
        "{MoveAbsJ --jointtarget_var=j2||MoveAbsJ --jointtarget_var=j22}",
        "{MoveAbsJ --jointtarget_var=j0||MoveAbsJ --jointtarget_var=j11}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------
    // 初始化时清空变量并预定义双臂关节目标变量

    auto client_ptr = init_robot(robot_ip, false, true, true, var_cmds);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次运动到 (j1,j21) -> (j2,j22) -> (j0,j11)
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, moveabsj_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, moveabsj_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, moveabsj_cmd, 100);

    return 0;
}
