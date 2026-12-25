#include "rpc_client.h"
#include "robot_init.h"
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
#include <future>

// ==================================================================
//  main  ——  使用示例
// ==================================================================

int main() {
    const std::string robot_ip = "192.168.11.11";

    // ---- 用户指令定义 -----------------------------------------------

    std::vector<std::string> readpdo_cmd = {
    //    "{ReadPdo --slave_id=（从站编号）
    //               --index=（PDO 对象索引，十六进制）
    //               --sub_index=（PDO 对象子索引，十六进制）
    //               --size=（读取数据位宽 bit）
    //               --interval=（读取间隔 s）
    //               --loop=（循环读取次数）}"
        "{ReadPdo --slave_id=6 --index=0x6041 --sub_index=0x00 --size=16 --interval=1 --loop=1}"
    };

    // ---- 连接控制器并执行初始化指令（见 robot_init.h）----------------

    auto client_ptr = init_robot(robot_ip);
    if (!client_ptr) {
        return -1;
    }
    auto& client = *client_ptr;

    // ==================================================================
    //  扩展返回值同步 RPC
    //  ReadPdo 使用专用响应类型 RespPdo，额外返回 pdo_value 字段
    //  send_rpcsy 返回 std::vector<RespPdo>，直接从返回值读取 pdo_value
    // ==================================================================
    //  send_rpcsy<RespPdo>(client, readpdo_cmd, 间隔ms)

    auto pdo_results = send_rpcsy<RespPdo>(client, readpdo_cmd, 100);
    for (const auto& r : pdo_results) {
        std::cout << "subcmd_index:" << r.subcmd_index << std::endl;
        std::cout << "return_code:" << r.return_code << std::endl;
        std::cout << "return_message:" << r.return_message << std::endl;
        if (r.has_pdo_value) {
            std::cout << "pdo_value:" << r.pdo_value
                      << " (0x" << std::hex << r.pdo_value << std::dec << ")" << std::endl;
        }
    }

    return 0;
}
