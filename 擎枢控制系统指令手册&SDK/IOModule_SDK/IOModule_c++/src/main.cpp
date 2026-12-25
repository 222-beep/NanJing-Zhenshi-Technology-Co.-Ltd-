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

    std::vector<std::string> getdi_cmd = {
    //    "{GetDI --di_name=（数字输入端口名，如 DI0、DI1 ...）}"
        "{GetDI --di_name=DI0}"
    };

    std::vector<std::string> setdo_cmd = {
    //    "{SetDO --do_name=（数字输出端口名，如 DO0、DO1 ...）
    //             --do_value=（输出值：0-低电平，1-高电平）}"
        "{SetDO --do_name=DO2 --do_value=1}"
    };

    std::vector<std::string> dopulse_cmd = {
    //    "{DOPulse --do_name=（数字输出端口名）
    //               --pulse_active=（有效电平：0-低，1-高）
    //               --high_cycles=（高电平持续周期数）
    //               --low_cycles=（低电平持续周期数）}"
        "{DOPulse --do_name=DO1 --pulse_active=1 --high_cycles=10 --low_cycles=10}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------

    auto client_ptr = init_robot(robot_ip);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  通用同步 RPC 依次执行 IO 操作
    //  GetDI 读取数字输入 -> SetDO 设置数字输出 -> DOPulse 输出脉冲
    // ==================================================================
    //  send_rpcsy<RespDemo>(client, cmds, 间隔ms)

    send_rpcsy<RespDemo>(client, getdi_cmd, 100);
    send_rpcsy<RespDemo>(client, setdo_cmd, 100);
    send_rpcsy<RespDemo>(client, dopulse_cmd, 100);

    return 0;
}
