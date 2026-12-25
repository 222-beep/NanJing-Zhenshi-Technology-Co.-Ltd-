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

    std::vector<std::string> jogc_cmd = {
    //    "{JogC --motion_type=（运动方式：0-x平动、1-y平动、2-z平动、3-x旋转、4-y旋转、5-z旋转）
    //            --direction=（方向：1-正方向，-1-负方向）
    //            --step=（步长）
    //            --coordinate=（坐标系：0-绝对世界坐标系，1-工具坐标系）
    //            --speed=（速度档位：v1、v5、v10、v25、v50、v100 ...）}"
        "{JogC --motion_type=0 --direction=1 --step=0.1 --coordinate=0 --speed=v100}",
        "{JogC --motion_type=0 --direction=-1 --step=0.1 --coordinate=0 --speed=v100}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------
    // JogC 属笛卡尔空间运动，初始化自动追加 {SetUsingSP --state=on} 并清空变量

    auto client_ptr = init_robot(robot_ip, true, true);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC（逐条等待返回）
    //  依次发送 JogC 点动指令
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, jogc_cmd, 间隔ms)

    send_rpcsy<RespDemo>(client, jogc_cmd, 100);

    // ==================================================================
    //  异步发送（与同步发送相同的指令和间隔，不等返回；按需取消注释）
    // ==================================================================
    // send_rpcAsy(client, jogc_cmd, 100);

    return 0;
}
