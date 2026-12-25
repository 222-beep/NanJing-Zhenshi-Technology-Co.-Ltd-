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

    // MoveS 轨迹命令：first_insert 设置起点 -> insert 添加轨迹点 -> start 执行
    std::vector<std::string> moves_cmd = {
    //    "{MoveS --type=first_insert}  设置轨迹起点
    //     {MoveS --type=insert --robottarget_value={ 笛卡尔位姿 x,y,z,q1,q2,q3,q4，x/y/z 单位：米 }}  添加轨迹点
    //     {MoveS --type=start}  启动轨迹执行"
    "{MoveS --type=first_insert}",
    "{MoveS --type=insert --robottarget_value={0.491,0,0.687,0,0,0,1}}",
    "{MoveS --type=insert --robottarget_value={0.471,0.02,0.587,0,0,0,1}}",
    "{MoveS --type=start --dist_threshold=0.001 --ratio=8.0}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------
    // MoveS 属笛卡尔空间运动，初始化自动追加 {SetUsingSP --state=on}

    auto client_ptr = init_robot(robot_ip, true);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次下发 MoveS 轨迹序列
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, moves_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, moves_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, moves_cmd, 100);

    return 0;
}
