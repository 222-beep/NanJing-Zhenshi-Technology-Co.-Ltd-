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

    // MoveBlend 轨迹命令：first_insert 设置起点 -> insert_line/insert_circle 添加轨迹点 -> start 执行
    std::vector<std::string> moveblend_cmd = {
    //    "{MoveBlend --type=first_insert}  设置轨迹起点
    //     {MoveBlend --type=insert_line   --robottarget_value={ x,y,z,q1,q2,q3,q4 } --zone={ 过渡区 } --speed=v50}  设置轨迹直线点
    //     {MoveBlend --type=insert_circle --robottarget_value={...} --zone={...} --speed=v50}  设置轨迹圆弧点
    //     {MoveBlend --type=start}  启动轨迹执行"
        "{MoveBlend --type=first_insert}",
        "{MoveBlend --type=insert_line --robottarget_value={0.036,0,0.9,0,0,0,1} --zone={0.1,0.1} --speed=v50}",
        "{MoveBlend --type=insert_line --robottarget_value={0.036,-0.068,0.9,0,0,0,1} --zone={0.1,0.1} --speed=v50}",
        "{MoveBlend --type=start}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------
    // MoveBlend 属笛卡尔空间运动，初始化自动追加 {SetUsingSP --state=on}

    auto client_ptr = init_robot(robot_ip, true);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次下发 MoveBlend 轨迹序列
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, moveblend_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, moveblend_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, moveblend_cmd, 100);

    return 0;
}
